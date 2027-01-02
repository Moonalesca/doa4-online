"""Compare the fixed Metal presentation mapping with the generic swizzle."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
shader = (sdk / "include/rex/graphics/metal/metal_present_swizzle_shader.h").read_text()
generic = shader[shader.index("inline float xe_swz_pick"):shader.index("// Resolve snapshots")]
generic = generic.replace("return float4(", "return float4{").replace("7u));", "7u)};")
fixed = shader.split("fragment float4 xe_swz_fs_a0a", 1)[1].split("}", 1)[0]
assert "return float4(src.read(uint2(in.pos.xy), 0, 0).bgr, 1.0f);" in fixed
code = """
#include <cassert>
using uint = unsigned;
using float4 = float __attribute__((ext_vector_type(4)));
""" + generic + """
int main() {
  for (uint i=0; i<0x1000000; ++i) {
    float4 c={float(i&255),float((i>>8)&255),float(i>>16),float(i&127)};
    c/=255.f;
    float4 ref=xe_swz_apply(c,0xA0A);
    float4 actual=1.0f; actual.rgb=c.bgr;
    for (int j=0;j<4;++j) assert(actual[j]==ref[j]);
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "test"
    subprocess.run(["clang++", "-O2", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("All RGB8 values matched the generic A0A mapping")
