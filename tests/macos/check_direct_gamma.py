"""Compare the two Metal gamma shader bodies on the CPU using Clang vectors."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
headers = sdk / "include/rex/graphics/metal"
reference = (headers / "metal_gamma_ramp_shader.h").read_text()
command = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
baseline = reference.split("float4 c = src.read(uint2(in.pos.xy));", 1)[1].split("}", 1)[0]
# Metal floating point literals use single precision.
baseline = baseline.replace("1023.0", "1023.0f").replace("255.0", "255.0f").replace("0.5", "0.5f")
direct = command.split("fragment float4 doa4_direct_gamma(", 1)[1]
assert "xe_swz_apply(src.read(uint2(in.pos.xy), 0, 0), 0xA0Au)" in direct
direct = direct.split("0xA0Au);", 1)[1].split("}", 1)[0]
# Clang uses a builtin for element-wise float-to-uint vector conversion.
direct = direct.replace("uint3(c.rgb * 255.0f + 0.5f)",
                        "__builtin_convertvector(c.rgb * 255.0f + 0.5f, uint3)")
source = """
#include <cmath>
#include <cassert>
using uint = unsigned;
using uint3 = uint __attribute__((ext_vector_type(3)));
using float4 = float __attribute__((ext_vector_type(4)));
uint ramp[256];
float4 old_gamma(float4 c) {
""" + baseline + """
}
float4 new_gamma(float4 c) {
""" + direct + """
}
int main() {
  for (uint i=0; i<256; ++i) ramp[i]=(i*2654435761u) & 0x3fffffffu;
  for (uint i=0; i<16777216; ++i) {
    float4 src={float(i&255), float((i>>8)&255), float(i>>16), 255.f};
    src/=255.f;
    float4 permuted=src.bgra;
    float4 stored;
    for (int k=0; k<4; ++k) stored[k]=roundf(permuted[k]*255.f)/255.f;
    float4 a=old_gamma(stored), b=new_gamma(permuted);
    for (int k=0; k<4; ++k) assert(a[k]==b[k]);
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / "gamma"
    subprocess.run(["clang++", "-O2", "-std=c++17", "-x", "c++", "-", "-o", binary],
                   input=source.replace("return float4(", "return (float4){").replace(
                       "1.0);", "1.0};").replace("1.0f);", "1.0f};"), text=True, check=True)
    subprocess.run([binary], check=True)
print("All 16,777,216 RGB8 inputs passed")
