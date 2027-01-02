#!/usr/bin/env python3
"""Decide whether a failed macos-attach.yml run should be auto-retried.

Auto-retry is permitted ONLY when build-macos / build failed to acquire a
GitHub-hosted Apple Silicon runner (cancelled with zero executed steps,
unassigned runner_id, and GitHub's 'not acquired by Runner' annotation),
within the attempt cap, and the target release does not already have both
macOS release assets attached.

Real compile/staging errors, unsupported runner labels, resolve/attach
failures, and manual cancellations are NEVER retried.

Exit codes (CLI):
  0  retry permitted ('retry: yes ...')
  2  do not retry ('retry: no ...')
  1  unexpected CLI/API error
"""
import argparse
import json
import re
import subprocess
import sys

TAG_RE = re.compile(r"^alpha-v[0-9]+\.[0-9]+\.[0-9]+$")
NOT_ACQUIRED_NEEDLE = "not acquired by runner"


def should_retry(jobs, annotations_by_job_id, release_assets, tag, attempt, max_attempts=24):
    """Pure decision function; returns (retry_bool, human_reason)."""
    if not isinstance(tag, str) or not TAG_RE.fullmatch(tag):
        return False, f"invalid release tag {tag!r}"
    if not isinstance(attempt, int) or attempt < 1:
        return False, f"invalid attempt number {attempt!r}"
    if not isinstance(max_attempts, int) or max_attempts < 1:
        return False, f"invalid max_attempts {max_attempts!r}"
    if attempt >= max_attempts:
        return False, f"reached max attempts ({attempt}/{max_attempts})"

    expected_archive = f"DOA4-{tag}-macOS-arm64.tar.gz"
    expected_sums = "SHA256SUMS-macos.txt"
    asset_set = set(release_assets or ())
    if expected_archive in asset_set and expected_sums in asset_set:
        return False, f"release {tag} already has {expected_archive} and {expected_sums}"

    by_name = {j.get("name"): j for j in (jobs or []) if isinstance(j, dict)}

    resolve_job = by_name.get("resolve")
    if not resolve_job or resolve_job.get("conclusion") != "success":
        conc = resolve_job.get("conclusion") if resolve_job else "missing"
        return False, f"resolve job did not succeed (conclusion={conc!r})"

    attach_job = by_name.get("attach")
    if attach_job and attach_job.get("conclusion") not in ("skipped", None):
        return False, f"attach job was not skipped (conclusion={attach_job.get('conclusion')!r})"

    build_job = by_name.get("build-macos / build")
    if not build_job:
        return False, "build-macos / build job not found"

    if build_job.get("conclusion") != "cancelled":
        return False, f"build-macos / build conclusion is {build_job.get('conclusion')!r}, not 'cancelled'"

    runner_id = build_job.get("runner_id")
    if runner_id not in (0, None):
        return False, f"build-macos / build already acquired runner_id={runner_id}"

    steps = build_job.get("steps") or []
    if len(steps) != 0:
        return False, f"build-macos / build executed {len(steps)} step(s)"

    job_id = build_job.get("id")
    anns = (annotations_by_job_id or {}).get(job_id, [])
    if not any(isinstance(msg, str) and NOT_ACQUIRED_NEEDLE in msg.lower() for msg in anns):
        return False, f"missing runner-acquisition failure annotation (got {anns!r})"

    return True, f"hosted macOS runner was not acquired on attempt {attempt}/{max_attempts}"


def _gh_json(*args):
    out = subprocess.check_output(["gh", *args], text=True, encoding="utf-8")
    return json.loads(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo", required=True, help="GitHub owner/repo")
    ap.add_argument("--run-id", required=True, type=int, help="Workflow run ID")
    ap.add_argument("--run-attempt", required=True, type=int, help="Workflow run attempt number")
    ap.add_argument("--tag", required=True, help="Release tag (alpha-vX.Y.Z)")
    ap.add_argument("--attempt", required=True, type=int, help="Current dispatch retry attempt (>= 1)")
    ap.add_argument("--max-attempts", type=int, default=24, help="Maximum attempts before stopping")
    ap.add_argument("--ignore-existing-assets", action="store_true",
                    help="Skip checking existing release assets (for dry-run testing against past releases)")
    a = ap.parse_args(argv)

    effective_attempt = max(a.attempt, a.run_attempt)
    jobs_resp = _gh_json("api", f"repos/{a.repo}/actions/runs/{a.run_id}/attempts/{a.run_attempt}/jobs")
    jobs = jobs_resp.get("jobs", [])

    annotations = {}
    for j in jobs:
        if j.get("name") == "build-macos / build" and j.get("id") is not None:
            ann_resp = _gh_json("api", f"repos/{a.repo}/check-runs/{j['id']}/annotations")
            annotations[j["id"]] = [entry.get("message", "") for entry in ann_resp if isinstance(entry, dict)]

    release_assets = []
    if not a.ignore_existing_assets:
        rel_resp = _gh_json("release", "view", a.tag, "--repo", a.repo, "--json", "assets")
        release_assets = [asset.get("name", "") for asset in rel_resp.get("assets", []) if isinstance(asset, dict)]

    ok, reason = should_retry(jobs, annotations, release_assets, a.tag, effective_attempt, a.max_attempts)
    if ok:
        print(f"retry: yes ({reason})")
        return 0
    print(f"retry: no ({reason})")
    return 2


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print(f"macos_retry_check error: {exc}", file=sys.stderr)
        sys.exit(1)
