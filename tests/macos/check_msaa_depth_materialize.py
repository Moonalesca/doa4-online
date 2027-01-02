"""CPU physical-coverage proof for 2x depth pending-clear and native prefix."""
from pathlib import Path
import tempfile,subprocess
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
pack=rt[rt.index("static constexpr bool CanonicalPackCoversWholeTiles("):
        rt.index("bool MetalRenderTargetCache::EncodeCanonicalAuthorityOperation(")]
prefix_start=rt.index("template <typename TileReader>\nstatic uint32_t UniformDepthPrefixEnd")
# Extract just the device-free helper, not subsequent Objective-C++ methods.
prefix=rt[prefix_start:rt.index("\n}\n",prefix_start)+2]
seam=rt[rt.index("bool MetalRenderTargetCache::EncodeCanonicalDepthMsaaMaterialize("):
        rt.index("bool MetalRenderTargetCache::EncodeCanonicalDepthMsaaPack(")]
for clause in ("MsaaNativeDepthPrefixEnabled()", "depth_format == 1u && two_source.empty()",
               "texture.sampleCount == 2u", "texture.height % 24u == 0",
               "UniformDepthPrefixEnd(", "FlushDeferredCanonicalClears(command_buffer, prefix_end, end_tiles)",
               "NSUInteger(start_tiles - base) / pitch * 24u",
               "range.start_tiles = prefix_end", "materialize_start, work_height"):
    assert clause in seam,clause
assert "msaa_samples == 1u && MsaaDeferredDepthEnabled()" in rt
assert "edram_tile_height_samples() >> uint32_t(msaa2)" in rt
code=r"""
#include <cstdint>
#include <cassert>
#include <array>
#include <cstdio>
namespace rex::xenos {constexpr uint32_t kEDRAMTileCount=2048;}
struct Tile {uint32_t lo,hi;bool uniform;};
"""+pack+"\n"+prefix+r"""
int main(){
 std::array<Tile,2048> tiles{};
 constexpr uint32_t base=736,pitch=8,scene=720,padded=736;
 auto read=[&](uint32_t i){assert(i<tiles.size());return tiles[i];};
 for(uint32_t stop=0;stop<=padded;++stop) {
   tiles.fill({0xFFFFFF00u,0xFFFFFF00u,true});
   if(stop<padded) tiles[base+stop].uniform=false;
   uint32_t last=UniformDepthPrefixEnd(base,base+padded,pitch,read);
   assert(last==base+stop/pitch*pitch);
   assert(((last-base)/pitch)*24u<=2208u);
 }
 assert(CanonicalPackCoversWholeTiles(base,pitch,base,base+scene,1920,2160,240,24));
 assert(!CanonicalPackCoversWholeTiles(base,pitch,base,base+scene+1,1920,2160,240,24));
 assert(CanonicalPackCoversWholeTiles(base,pitch,base+1,base+padded,1920,2208,240,24));
 // 2x vertical: every pixel maps two guest sample rows inside one tile.
 // The depth addressing half-width swap is bijective per row; the host
 // sample order reversal only permutes the two samples.
 std::array<bool,240*48> addresses{};
 unsigned n=0;
 for(unsigned y=0;y<24;++y)for(unsigned x=0;x<240;++x)for(unsigned host=0;host<2;++host){
   unsigned guest=host^1u,sample_y=y*2u+guest;
   unsigned swap_x=x>=120?x-120:x+120;
   unsigned address=sample_y*240u+swap_x;
   assert(address<addresses.size()&&!addresses[address]);
   addresses[address]=true;++n;
 }
 for(bool written:addresses)assert(written);
 assert(n==240*48);
 printf("MSAA physical pack proof: all %u sample words per tile, 737 clipped prefixes\\n",n);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"msaa-depth"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
