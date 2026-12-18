# Self-Hosted Release Build Runners

`.github/workflows/netplay-release.yml` runs on standard GitHub-hosted runners (`windows-2025-vs2026` and `ubuntu-22.04`) by default. To cut even fresh-PGO release builds down to **~3–5 minutes**, you can optionally route the heavy `build` and `build-linux` jobs to your own PC (e.g., an 8-core/16-thread desktop) with local persistent `ccache` and `lto_cache`.

## Security Rule

`netplay-release.yml` triggers **only** on pushes to `main` and `netplay-publish-*` tags (never on external pull requests), which is required before attaching any self-hosted runner to a public repository.

## 1. Windows Build Runner (`self-hosted, windows, x64, doa4`)

1. Ensure Visual Studio Build Tools, Python 3, Git, and LLVM `23.1.4` (unpacked at `C:\LLVM`) are installed.
2. In GitHub: **Settings → Actions → Runners → New self-hosted runner → Windows (x64)**.
3. Configure with the extra label `doa4`:
   ```powershell
   .\config.cmd --url https://github.com/Dwreckgg/doa4-online --token <TOKEN> --labels doa4
   .\run.cmd
   ```
   (Optionally install as a Windows service during `config.cmd` so it runs in the background.)
4. The workflow stores its persistent local compiler cache in `C:\doa4-ci-cache\ccache-win`.

## 2. Linux Build Runner (`self-hosted, linux, x64, doa4`)

> [!IMPORTANT]
> Official Linux releases enforce the **Ubuntu 22.04 ABI floor (`GLIBC <= 2.35`, `GLIBCXX <= 3.4.30`)** verified by `readelf --version-info` in `build-linux`. If your host or WSL2 distro is Ubuntu 24.04 (GLIBC 2.39), run the Linux self-hosted runner inside an **Ubuntu 22.04 Docker container** so compiled binaries always target GLIBC 2.35.

Example Ubuntu 22.04 container setup (Docker Desktop / WSL2):
```bash
docker run -d --restart unless-stopped --name doa4-linux-runner \
  -v /var/cache/doa4-ci:/var/cache/doa4-ci \
  ubuntu:22.04 bash -lc '
    apt-get update && apt-get install -y sudo curl git ca-certificates
    useradd -m runner && echo "runner ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers
    mkdir -p /var/cache/doa4-ci && chown -R runner:runner /var/cache/doa4-ci
    su - runner -c "
      mkdir -p ~/actions-runner && cd ~/actions-runner
      # Follow GitHub Settings -> Actions -> Runners -> Linux x64 download + ./config.sh --labels doa4
      ./run.sh
    "
  '
```

## 3. Enabling / Disabling the Switch

In GitHub: **Settings → Secrets and variables → Actions → Variables**:
- Set **`USE_SELF_HOSTED_BUILD`** = `true` to route `build` and `build-linux` to your PC.
- Set **`USE_SELF_HOSTED_BUILD`** = `false` (or delete the variable) at any time to fall back immediately to GitHub's cloud `windows-2025-vs2026` and `ubuntu-22.04` runners.
