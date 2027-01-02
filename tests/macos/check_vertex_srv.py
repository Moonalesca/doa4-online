"""Check the 4K vertex translation guard and the generated resource branches."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk/src/gpu/xenos"
command = (root / "metal/metal_command_processor.mm").read_text()
fetch = (root / "pipeline/shader/dxbc_translator_fetch.cpp").read_text()
guard = command.split("if (specialize_srv && ", 1)[1].split(") {", 1)[0]
binding = command.split("const bool memexport_uav_bound = ", 1)[1].split(";", 1)[0]
branches = fetch.split("constexpr bool srv_only = false;\n#endif", 1)[1].split(
    "    dxbc::Src shared_memory_src(", 1)[0]
end = fetch.split("  if (!srv_only) a_.OpEndIf();", 1)
assert len(end) == 2
code = """
#include <cassert>
using u32 = unsigned;
struct Shader {
  bool exporting, no_bindings;
  bool GetMemExportEMWritten() const { return exporting; }
  Shader GetVertexBindings() const { return *this; }
  bool empty() const { return no_bindings; }
};
bool Doa4Use4K(int x,int y){return x==3 && y==3;}
struct Emitter {
  int ops=0, cond=0, alt=0, paths=0;
  void OpAnd(int,int,int){ ++ops; }
  void OpIf(bool,int){ ++cond; }
  void OpElse(){ ++alt; }
  void OpEndIf(){ --cond; }
};
namespace dxbc {
  struct Src { static int R(int,int){return 0;} static int LU(int){return 0;}
               static constexpr int kXXXX=0; };
  using Dest=Src;
}
int LoadFlagsSystemConstant(){return 0;}
int main(){
 for(unsigned flags=0; flags<256; ++flags){
  bool specialize_srv=flags&1, memexport_draw=flags&2, memexport_raster_routed=flags&4;
  bool use_tessellation_emulation=flags&8;
  Shader sh{bool(flags&16),bool(flags&32)};
  auto vertex_shader=&sh;
  int draw_resolution_scale_x_=(flags&64)?2:3, draw_resolution_scale_y_=(flags&128)?2:3;
  const bool memexport_uav_bound = """ + binding + """;
  bool srv_only = specialize_srv && """ + guard + """;
  assert(srv_only==(flags==1));
  Emitter a_;
  int system_temp_result_=0,kSysFlagSharedMemoryIsUAV=1;
  int kBindingIndexUnallocated=-1,srv_index_shared_memory_=-1,uav_index_shared_memory_=-1;
  int srv_count_=0,uav_count_=0;
""" + branches + """
    ++a_.paths;
  }
  if (!srv_only) a_.OpEndIf();
  assert(a_.cond==0 && a_.paths==(srv_only?1:2));
  assert(srv_count_==1 && uav_count_==!srv_only);
  assert(a_.ops==!srv_only && a_.alt==!srv_only);
 }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "vertex_srv"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("256 vertex memory binding and branch cases passed")
