"""Run the Metal lighting decision and signed correction as CPU arithmetic."""
from pathlib import Path
import tempfile
import subprocess

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
src = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
meter = src.split("kernel void doa4_meter(", 1)[1].split("fragment float4 doa4_light", 1)[0]
decision = meter.split("if (lane==0) {", 1)[1].split("\n  }", 1)[0]
local = src.split("if (gain[4]>0.0f) {", 1)[1].split("} else if (gain[0]", 1)[0]
for tex in ("scene", "oldScene", "prev"):
    local = local.replace(tex + ".read(p,0).rgb", tex)
local = local.replace("clamp(", "limit3(")
local = local.replace("float3(0.25f,0.5f,0.25f)", "float3{0.25f,0.5f,0.25f}")
code = """
#include <algorithm>
#include <cmath>
#include <cassert>
using namespace std;
using float3 = float __attribute__((ext_vector_type(3)));
using float4 = float __attribute__((ext_vector_type(4)));
float3 abs(float3 a) {return a>0?a:-a;}
float3 limit3(float3 a,float3 b,float3 c) {return a<b?b:(a>c?c:a);}
float dot(float3 a,float3 b) {return a.r*b.r+a.g*b.g+a.b*b.b;}
float smoothstep(float a,float b,float v) {
  float t=clamp((v-a)/(b-a),0.f,1.f); return t*t*(3-2*t);
}
float gain[7];
bool detect(float4 v, float4 f) {
  float4 totals[1]={}, movingTotals[]={f}, signedTotals[]={v};
""" + decision + """
  return gain[4]>0;
}
float adjust(float raw,float baseNow,float prior,float baseThen){
  float4 c=raw;
  float3 scene=baseNow, oldScene=baseThen, prev=prior;
""" + local + """
  return c.r;
}
int main(){
  float4 positive={7000,600,500,350};
  float4 neutral={600,600,500,0};
  assert(detect((float4){800,400,180,7000},neutral));
  assert(detect((float4){800,0,610,8000},neutral));
  assert(detect((float4){800,510,0,6000},positive));
  assert(!detect((float4){800,35,30,1000},positive));
  assert(!detect((float4){50,30,15,600},positive));
  assert(!detect((float4){800,700,0,24000},positive));
  assert(!detect((float4){800,0,0,0},neutral));
  assert(!detect((float4){1500,1300,0,14000},(float4){30000,15000,1500,1300}));
  assert(gain[0]==.5f);
  // Stable darkening and brightening, then moving geometry and high contrast UI.
  assert(abs(adjust(48.1f/255,69.f/255,64.8f/255,69.f/255)*255-64.8f)<.001f);
  assert(abs(adjust(95.2f/255,87.6f/255,85.3f/255,89.3f/255)*255-83.6f)<.001f);
  assert(adjust(.52f,.5f,.7f,.8f)==.52f);
  assert(adjust(1.f,.2f,.3f,.2f)==1.f);
}
"""
with tempfile.TemporaryDirectory() as t:
    binary = Path(t) / "light"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-x", "c++", "-", "-o", binary],
                   input=code, text=True, check=True)
    subprocess.run([binary], check=True)
print("12 lighting checks passed")
