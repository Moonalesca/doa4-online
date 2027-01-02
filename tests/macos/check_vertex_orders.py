"""Check fixed-order vertex instructions and binding keys without Metal."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk/src/gpu/xenos"
command = (root / "metal/metal_command_processor.mm").read_text()
fetch = (root / "pipeline/shader/dxbc_translator_fetch.cpp").read_text()
def braced_block(text, start):
    """Extract exactly the requested C++ function/statement including its closing brace."""
    first = text.index(start)
    depth = 0
    for i in range(text.index("{", first), len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[first:i + 1]
    raise ValueError(f"Unclosed C++ block: {start}")


key = braced_block(command, "template <typename Bindings, typename Registers>\nuint32_t Doa4VertexByteOrders")
decode = braced_block(fetch, "    if (orders & (1u << 16))")
# Extract the two complete legacy exact byte-swap branches, without pulling
# in the independent simple-swap alternative or future surrounding helpers.
ops = "\n".join(braced_block(fetch, start) for start in (
    "        if (fixed_order == 1 || fixed_order == 2)",
    "        if (fixed_order >= 2)"))
source = """
#include <cassert>
#include <cstdint>
#include <random>
#include <vector>
using u32 = uint32_t;
struct Binding { u32 fetch_constant; };
struct Registers {
  struct Fetch { u32 endian; } slots[96]{};
  Fetch GetVertexFetch(u32 i) const { return slots[i]; }
};
""" + key + """
struct Ops {
  void OpAnd(u32& d,u32 a,u32 b){d=a&b;}
  void OpUShR(u32& d,u32 a,u32 b){d=a>>b;}
  void OpUMAd(u32& d,u32 a,u32 b,u32 c){d=a*b+c;}
  void OpBFI(u32& d,u32 w,u32 n,u32 a,u32 b){
    assert(w==16 && n==16); d=(a<<16)|(b&65535);
  }
} a_;
namespace dxbc { struct Src { static u32 LU(u32 v){return v;} }; }
u32 apply(int fixed_order,u32 dst){
  u32 work=0;
  const u32 &result_src=dst,&saved=work;
""" + ops + """
  return dst;
}
int lookup(u32 orders, const std::vector<Binding>& bindings, u32 slot) {
  int fixed_order=-1;
""" + decode.replace("const auto& bindings = GetCurrentShader().GetVertexBindings();", "").replace("instr.operands[1].storage_index", "slot") + """
  return fixed_order;
}
int main(){
  Registers regs;
  std::vector<Binding> b;
  assert(!Doa4VertexByteOrders(b,regs));
  for(u32 i=0;i<8;i++) b.push_back({95-11*i});
  for(u32 value=0;value<65536;value++){
    for(u32 i=0;i<8;i++) regs.slots[b[i].fetch_constant].endian=(value>>(2*i))&3;
    auto k=Doa4VertexByteOrders(b,regs);
    assert(k==65536+value);
    for(auto item:b) assert(lookup(k,b,item.fetch_constant)==int(regs.slots[item.fetch_constant].endian));
    assert(lookup(k,b,0)==-1 && lookup(0,b,95)==-1);
  }
  b.push_back({0}); assert(!Doa4VertexByteOrders(b,regs));
  b={{96}}; assert(!Doa4VertexByteOrders(b,regs));
  std::mt19937 rng(4);
  for(int i=0;i<65536;i++){
    u32 w=rng();
    assert(apply(0,w)==w);
    assert(apply(1,w)==((u32(__builtin_bswap16(w)) | (u32(__builtin_bswap16(w>>16))<<16))));
    assert(apply(2,w)==__builtin_bswap32(w));
    assert(apply(3,w)==((w<<16)|(w>>16)));
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "orders"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=source, text=True, check=True)
    subprocess.run([exe], check=True)
print("65536 binding layouts and 262144 fixed byte swaps passed")
