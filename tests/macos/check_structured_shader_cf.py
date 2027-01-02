#!/usr/bin/env python3
"""CPU-only semantic trace tests for the Metal acyclic shader CFG planner."""
from pathlib import Path
import struct
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
planner = root / "out/sdk-source/rexglue-sdk/src/gpu/xenos/pipeline/shader"
test = r'''
#include "structured_control_flow.h"
#include <cassert>
#include <iostream>
#include <random>
#include <string>
using namespace rex::gpu;
using K = StructuredCFKind;
using E = StructuredCFEventKind;
using Graph = std::vector<StructuredCFNode>;

static std::vector<uint32_t> guest(const Graph& g,
                                   const std::vector<bool>& taken) {
  std::vector<uint32_t> out;
  uint32_t n = 0;
  for (size_t i = 0; i <= g.size(); ++i) {
    assert(n < g.size());
    out.push_back(n);
    const auto& op = g[n];
    if (op.kind == K::kEnd) return out;
    if (op.kind == K::kJump || (op.kind == K::kBranch && taken[n])) n = op.target;
    else ++n;
  }
  assert(false);
  return {};
}
static std::vector<uint32_t> structured(const std::vector<StructuredCFEvent>& p,
                                        const std::vector<bool>& taken) {
  std::vector<std::pair<bool, bool>> parents;
  std::vector<uint32_t> out;
  bool active = true;
  for (auto e : p) {
    switch (e.kind) {
      case E::kEmit:
      case E::kJump:
        if (active) out.push_back(e.node);
        break;
      case E::kIf:
        if (active) out.push_back(e.node);
        parents.push_back({active,taken[e.node]});
        active = active && taken[e.node];
        break;
      case E::kElse:
        assert(!parents.empty());
        active = parents.back().first && !parents.back().second;
        break;
      case E::kEndIf:
        assert(!parents.empty());
        active = parents.back().first;
        parents.pop_back();
        break;
    }
  }
  assert(parents.empty());
  return out;
}
static bool check(const Graph& g, unsigned trials, std::mt19937& rng) {
  std::vector<StructuredCFEvent> plan;
  if (!BuildStructuredCF(g, plan)) return false;
  std::vector<bool> taken(g.size());
  for (unsigned i = 0; i < trials; ++i) {
    for (size_t j = 0; j < taken.size(); ++j) taken[j] = bool(rng() & 1);
    assert(guest(g, taken) == structured(plan, taken));
  }
  return true;
}
int main() {
  std::mt19937 rng(0xD0A4);
  assert(check({{K::kNext},{K::kNext},{K::kEnd}},64,rng));
  assert(check({{K::kJump,3},{K::kEnd},{K::kNext},{K::kJump,1}},64,rng));
  assert(check({{K::kBranch,3},{K::kNext},{K::kJump,4},{K::kNext},{K::kEnd}},128,rng));
  assert(check({{K::kBranch,1},{K::kEnd}},64,rng));
  assert(check({{K::kBranch,2},{K::kEnd},{K::kEnd}},64,rng));
  assert(!check({{K::kJump,0}},1,rng));
  assert(!check({{K::kNext}},1,rng));
  assert(!check({{K::kJump,40}},1,rng));
  assert(!check({{K::kBranch,2},{K::kBranch,3},{K::kNext},{K::kEnd}},1,rng));

  unsigned shaders = 0, taken_shaders = 0, count = 0, type = 0;
  std::string hash;
  unsigned vs=0, ps=0, branch_vs=0, branch_ps=0;
  while (std::cin >> type >> hash >> count) {
    Graph g(count);
    bool branch=false;
    for (auto& n : g) {
      unsigned kind = 0;
      std::cin >> kind >> n.target;
      n.kind = static_cast<K>(kind);
      branch |= (n.kind == K::kJump || n.kind == K::kBranch);
    }
    ++shaders;
    if (!check(g,128,rng)) {
      std::cout << "fallback " << hash << "\n";
      continue;
    }
    ++taken_shaders;
    if (type) { ++ps; if (branch) ++branch_ps; }
    else { ++vs; if (branch) ++branch_vs; }
  }
  std::cout << "Synthetic cases passed. Cached CFGs: " << taken_shaders
            << "/" << shaders << " (VS=" << vs << ", PS=" << ps
            << ", branching VS=" << branch_vs << ", branching PS=" << branch_ps << ")\n";
}
'''

# Optional local cache corpus. Parse control-flow opcodes only; no cached guest
# shader data is copied into the test or committed.
def cached_graphs(path):
    b = path.read_bytes()
    if b[:4] != b"XESH":
        return
    off = 8
    while off + 12 <= len(b):
        hash_, packed = struct.unpack_from("<QI", b, off)
        count, type_ = packed & 0x7fffffff, packed >> 31
        off += 12
        if off + count * 4 > len(b):
            break
        words = struct.unpack_from(f">{count}I", b, off)
        off += count * 4
        bound, pair, cf = len(words) // 3, 0, []
        while pair < bound:
            a, x, z = words[pair * 3:pair * 3 + 3]
            for lo, hi in ((a, x & 65535),
                           (((x >> 16) | (z << 16)) & 0xffffffff, z >> 16)):
                op = (hi >> 12) & 15
                cf.append((op, lo, hi))
                if op in (1, 2, 3, 4, 5, 6, 13, 14):
                    bound = min(bound, lo & 4095)
            pair += 1
        if not cf or len(cf) > 512:
            continue
        graph, jump, full, eligible = [], False, False, True
        for op, lo, hi in cf:
            if op == 11:
                jump = True
                unconditional = bool(lo & (1 << 13))
                if type_ and not unconditional and lo & (1 << 14):
                    eligible = False
                    break
                graph.append((1 if unconditional else 2, lo & 8191))
            elif op in (0, 1, 2, 3, 5, 12, 13, 15):
                graph.append((3 if op == 2 else 0, 0))
                if op not in (1, 2, 3, 5, 13):
                    continue
                address, length, seq = lo & 4095, (lo >> 12) & 7, lo >> 16
                if (address + length) * 3 > len(words):
                    eligible = False
                    break
                for i in range(length):
                    w0, w1, _ = words[(address+i)*3:(address+i)*3+3]
                    if (seq >> (i*2)) & 1 and (w0 & 31) == 0:
                        mini = bool(w1 & (1 << 30))
                        if jump or (mini and not full):
                            eligible = False
                            break
                        if not mini:
                            full = True
                if not eligible:
                    break
            else:
                eligible = False
                break
        if eligible:
            yield f"{type_} {hash_:016X} {len(graph)}\n" + "\n".join(
                f"{kind} {target}" for kind, target in graph
            )

cache = root / "out/macos-user-data/cache/shaders/shareable/544307D1.xsh"
corpus = "\n".join(cached_graphs(cache)) if cache.exists() else ""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "structured_cf"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-I", str(planner),
                    "-x", "c++", "-", "-o", str(exe)], input=test, text=True, check=True)
    subprocess.run([str(exe)], input=corpus, text=True, check=True)
