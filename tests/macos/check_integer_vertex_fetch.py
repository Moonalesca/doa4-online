#!/usr/bin/env python3
"""CPU-only proof of untouched uint24 r0.x fetch address substitution."""
from pathlib import Path
import struct
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
dxbc = root / "out/sdk-source/rexglue-sdk/src/gpu/xenos/pipeline/shader"
source = (dxbc / "dxbc_translator.cpp").read_text()
start = source.index("bool DXBCShaderTranslator::IsOriginalIntegerVertexFetch(")
end = source.index("\nbool DXBCShaderTranslator::CanPreserveMetalVertexIndex()", start)
predicate = source[start:end].replace("DXBCShaderTranslator::", "")
code = r'''
#include <cassert>
#include <cmath>
#include <cstdint>
#include <random>
enum class InstructionStorageSource { kRegister, kOther };
enum class InstructionStorageAddressingMode { kAbsolute, kOther };
enum class SwizzleSource { kX, kOther };
struct ParsedVertexFetchInstruction {
  bool is_mini_fetch, is_predicated;
  struct { unsigned stride; bool is_index_rounded; } attributes;
  struct {
    InstructionStorageSource storage_source;
    InstructionStorageAddressingMode storage_addressing_mode;
    unsigned storage_index;
    SwizzleSource components[1];
    bool is_negated, is_absolute_value;
  } operands[1];
};
''' + predicate + r'''
int main() {
  for(unsigned bits=0;bits<1024;++bits) {
    ParsedVertexFetchInstruction i{
      bool(bits&1),bool(bits&2),{(bits&4)?0u:17u,bool(bits&8)},
      {{InstructionStorageSource(bool(bits&16)),
        InstructionStorageAddressingMode(bool(bits&32)),
        (bits&64)?1u:0u,{SwizzleSource(bool(bits&128))},bool(bits&256),bool(bits&512)}}};
    assert(IsOriginalIntegerVertexFetch(i)==(bits==0));
  }
  // The actual UToF -> RoundNI -> FToI sequence is exact for all uint24
  // values. Rounded vfetch is intentionally rejected instead: index+.5
  // can round upward at the high end of the 24-bit domain.
  for(uint32_t n=0;n<0x1000000u;++n) {
    float f = float(n);
    uint32_t old_index = uint32_t(int32_t(std::floor(f)));
    assert(old_index==n);
  }
  std::mt19937 rng(0xd0a4);
  for(unsigned i=0;i<1000000;++i) {
    uint32_t raw=rng(),offset=rng(),lo=rng()&0xffffffu,hi=rng()&0xffffffu;
    uint32_t idx=std::min(hi,std::max(lo,(raw+offset)&0xffffffu));
    uint32_t base=rng()&~3u,stride=rng()&255u;
    uint32_t old=base+uint32_t(int32_t(std::floor(float(idx))))*stride*4u;
    uint32_t direct=base+idx*stride*4u;
    assert(old==direct);
  }
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "integer_vfetch"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("All 2^24 integer indices, 1024 eligibility combinations and 1m address remaps passed")

# Optional existing local shader cache: count lexical prefix candidates
# using the same r0.x writes, control labels, predication and fetch formats.
# Global per-shader dynamic addressing/memexport and host pipeline flags
# are checked in the translator itself, not assumed from this raw corpus.
cache = root / "out/macos-user-data/cache/shaders/shareable/544307D1.xsh"
if cache.exists():
    b = cache.read_bytes()
    assert b[:4] == b"XESH"
    off, shaders, total, selected, eligible_shaders = 8, 0, 0, 0, 0
    while off + 12 <= len(b):
        _, packed = struct.unpack_from("<QI", b, off)
        count, typ = packed & 0x7fffffff, packed >> 31
        off += 12
        if off + count*4 > len(b):
            break
        words = struct.unpack_from(f">{count}I", b, off)
        off += count*4
        if typ:
            continue
        shaders += 1
        pair, bound, cf, labels = 0, len(words)//3, [], set()
        while pair < bound:
            a,x,z = words[pair*3:pair*3+3]
            for lo,hi in ((a,x&65535),(((x>>16)|(z<<16))&0xffffffff,z>>16)):
                op = (hi>>12)&15
                cf.append((op,lo,hi))
                if op in (1,2,3,4,5,6,13,14):
                    bound = min(bound,lo&4095)
                if op in (9,11):
                    labels.add(lo&8191)
                elif op in (7,8):
                    # Loop-bearing shaders conservatively disallow this corpus check.
                    labels.add(0)
            pair += 1
        current, hit = True, False
        for cf_index,(op,lo,hi) in enumerate(cf):
            if cf_index in labels or op not in (0,1,2,12,15):
                current = False
            if op not in (1,2,3,4,5,6,13,14):
                continue
            address,length,seq = lo&4095,(lo>>12)&7,lo>>16
            if (address+length)*3 > len(words):
                current = False
                break
            for j in range(length):
                a,x,z = words[(address+j)*3:(address+j)*3+3]
                if (seq>>(j*2))&1:
                    if a&31:
                        current = False
                        continue
                    mini,pred = bool(x&(1<<30)),bool(x&(1<<31))
                    if pred:
                        current = False
                    if not mini:
                        total += 1
                        src=(a>>5)&63
                        src_relative=bool(a&(1<<11))
                        swizzle=(a>>30)&3
                        rounded=bool(x&(1<<15))
                        stride=z&255
                        if current and src==0 and not src_relative and swizzle==0 and not rounded and stride:
                            selected += 1
                            hit = True
                    dst,dst_relative,dst_x=(a>>12)&63,bool(a&(1<<18)),x&7
                    if dst_x != 7 and (dst==0 or dst_relative):
                        current = False
                else:
                    if x&(1<<28):
                        current = False
                    if not a&(1<<15):
                        vdst,sdst=a&63,(a>>8)&63
                        vrel,srel=bool(a&(1<<6)),bool(a&(1<<14))
                        vm,sm=(a>>16)&15,(a>>20)&15
                        if (vm&1 and (vdst==0 or vrel)) or (sm&1 and (sdst==0 or srel)):
                            current = False
            if op==2:
                current = False
        eligible_shaders += hit
    assert selected <= total and eligible_shaders <= shaders
    print(f"Cached lexical prefix: {selected}/{total} full fetches "
          f"in {eligible_shaders}/{shaders} vertex shaders qualify before global guards")
