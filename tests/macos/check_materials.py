"""Exercise the actual Metal binding keys and sampler lookup on the CPU."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
h = (sdk / "include/rex/graphics/metal/metal_command_processor.h").read_text()
c = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
code = """
#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>
namespace xenos { struct VertexFetch {uint32_t address,other;}; }
struct MetalCommandProcessor {
""" + h[h.index("  struct DescriptorTable {"):h.index("  uint64_t table_hits_")] + """
};
""" + c[c.index("bool MetalCommandProcessor::DescriptorTable::Matches"):c.index("void MetalCommandProcessor::WriteRegister")] + """
int main() {
  MetalCommandProcessor cp;
  // Force identical hashes with different bytes, including the last bucket.
  for (bool paired : {false,true}) {
    unsigned uploads=0;
    auto access=[&](unsigned stage, uint64_t submission, uint32_t value) {
      bool hit=false;
      auto* entry=cp.SelectDescriptorTable(cp.descriptor_tables_[stage],
          0xFFFFFFFFu,submission,&value,1,paired,hit);
      if (hit) {
        assert(entry->gpu==value+1000u);
      } else {
        ++uploads;
        entry->submission=submission;
        entry->words[0]=value;
        entry->count=1;
        entry->gpu=value+1000u;
      }
      return hit;
    };
    for (unsigned i=0;i<100;++i) {
      assert(access(0,1,i%2)==(paired && i>=2));
    }
    assert(uploads==(paired ? 2u : 100u));
    assert(!access(1,1,1));  // separate shader stage
    assert(!access(0,2,1));  // expired allocation
    assert(access(0,2,1));
    assert(!access(0,2,2));
    assert(!access(0,2,3));
    assert(access(0,2,3));
  }
  auto& table = cp.descriptor_tables_[0][0];
  uint32_t words[17]{};
  for (unsigned n=1;n<=16;++n) {
    table.submission = 42;
    table.count = n;
    assert(table.Matches(42,words,n));
    assert(!table.Matches(43,words,n));
    assert(!table.Matches(42,words,n-1));
    for(unsigned w=0;w<17;++w) {
      words[w]=1;
      assert(table.Matches(42,words,n)==(w>=n));
      words[w]=0;
    }
  }
  table.count=17;
  assert(!table.Matches(42,words,17));
  uint64_t sampler_checks_=0;
  bool sampler_disabled_=false;
  auto REXLOG_WARN=[](const char*){};
""" + h[h.index("  struct SamplerLookup {"):h.index("  std::unordered_map<uint64_t, uint32_t> sampler_slot_cache_")] + """
  struct {uint32_t base_address, extra[5];} f{};
  struct {uint32_t mag_filter,min_filter,mip_filter,aniso_filter,bindless_descriptor_index;} sb{};
  bool reuse_samplers=true;
  uint32_t indices[1]{};
  for(unsigned n=0;n<6;++n) {
    f.extra[3] = n==2;
    sb.mip_filter = n>=4;
    uint32_t sampler_slot=n==1 ? 1 : n+1;
""" + c[c.index("        SamplerLookup* lookup"):c.index("          // Upstream-delta census",c.index("        SamplerLookup* lookup"))].rstrip().removesuffix("{") + c[c.index("        if (verify_sampler) {",c.index("        SamplerLookup* lookup")):c.index("        indices[sb.bindless_descriptor_index] = sampler_slot;")] + """
  }
  assert(sampler_reuses_==2 && indices[0]==5);
  assert(sampler_checks_==1 && !sampler_disabled_);
  constexpr uint32_t kMetalFetchConstantsSize=768;
  uint32_t patched_fetch[192], uploaded[192];
  struct {void* cpu_ptr;} fetch_alloc{uploaded};
  struct DrawVfetchRename {uint32_t fetch_constant,guest_start,length,buffer_offset;};
  std::vector<DrawVfetchRename> draw_vfetch_renames_{
    {0,4,8,100},{0,100,8,200},{95,4,8,300},{96,4,8,400},{1,8,4,500}};
  for(bool patch_fetch : {true,false}) {
    for(auto& w: uploaded) w=1;
    std::memcpy(patched_fetch,uploaded,768);
""" + c[c.index("  for (const DrawVfetchRename& r : draw_vfetch_renames_) {",c.index("uint32_t patched_fetch")):c.index("  // Descriptor indices (b4)")]+"""
    assert(uploaded[0]==50 && uploaded[190]==75);
    for(unsigned i=1;i<192;++i) if(i!=190) assert(uploaded[i]==1);
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "materials"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Descriptor boundaries, sampler collisions and vertex rename checks passed")
