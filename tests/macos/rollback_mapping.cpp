// Exercise the real SDK enable path without requiring shm_open or a game dump.
#include <rex/savestate.h>
#include <rex/memory/map_table.h>

#include <cassert>
#include <cstdio>
#include <sys/mman.h>
#include <unistd.h>

int main() {
  namespace ss = rex::savestate;
  namespace mt = rex::memory::map_table;
  const size_t page = getpagesize();
  constexpr size_t prefix = ss::kMacStoreMapSize;
  const size_t size = mt::SectionSize(page);
  FILE* file = tmpfile();
  assert(file && ftruncate(fileno(file), size) == 0);
  auto* map = static_cast<uint8_t*>(mmap(nullptr, prefix + size, PROT_NONE,
                                         MAP_PRIVATE | MAP_ANON, -1, 0));
  assert(map != MAP_FAILED);
  auto* base = map + prefix;
  auto* physical = base + mt::kPhysicalFileBase;
  assert(mmap(physical, page, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED,
              fileno(file), mt::kPhysicalFileBase) == physical);

  // An unowned caller must not replace the prefix. A failed save view
  // must leave it available for the next enable attempt.
  assert(!ss::Enable({base, physical, fileno(file)}));
  assert(!ss::Enable({base, physical, rex::memory::kFileMappingHandleInvalid, true}));
  assert(!ss::Enabled() && !ss::Map());
  assert(ss::Enable({base, physical, fileno(file), true}));
  assert(ss::Map() == map && !map[0] && !map[prefix - 1]);
  map[prefix - 1] = 1;
  assert(ss::Map()[prefix - 1] == 1);
  *ss::SavePtr(0xA0000000) = 42;
  assert(*physical == 42 && *ss::SavePtr(0xC0000000) == 42);
  fclose(file);
  puts("Darwin rollback map placement, retry and physical alias passed");
}
