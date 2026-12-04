// Host test for the real-online identity file and name rules (src/retail/rpo_identity.h, rpo_identity.cpp). Built
// and run by run_rpo_identity_test.bat (links rpo_crypto for OsRandom). Opens no socket. Writes only under its own
// per-run folder <temp>/doa4_rpo_identity_test/run_<random hex>, and removes that folder (only it) at the end.
//
// Oracle: the plan's Task 9 block and the controller's rulings PR-9a (replaced by the name rule of the server limits
// plan Task 9, rulings SL-T9b..e: TypedName, ValidName, SanitiseName keeps case and single spaces: "kasumi!" ->
// "kasumi", "kas umi" -> "kas umi", "ab-c" -> "abc"), PR-9b (CR LF and LF read; unknown key, missing v=1, duplicated
// key, a seed that is not 64 hex digits, a number failing ValidNumber other than 0: kMalformed; writing uses LF),
// PR-9c (a DIRECTORY named identity is the unreadable fixture; it is still there and empty afterwards), and rule 5 (a
// leftover temp file is ignored).
//
// Every refusal row asserts WHICH error (kMalformed vs kUnreadable vs kNone), and that the file's bytes are unchanged
// and no temp file appeared. The malformed fixtures are each ONE change from a good file, and their bytes are never
// what the writer writes (a rewrite would change them). Wrong versions excluded: SanitiseName cutting before folding
// ("A" + 14 spaces + "B" -> "A"), folding before dropping ("a - - b" -> "a   b"), no trim after the cut
// ("ABCDEFGHIJKLMN OP" -> 15 with a trailing space), a tab treated as a space ("a\tb" -> "a b"), cutting before
// dropping ("-ABCDEFGHIJKLMNOP" keeps 15, not 14), upper-casing; ValidName refusing a digit first (= TypedName:
// "9LIVES" would no longer save); a duplicated key read as "last wins" (both name lines are valid names); a number
// cut to 32 bits (4294967297 would read as 1); a temp file recovered when the file is missing; a load that rewrites
// the file.
//
// Fix round 1 (ledger R68): the "not rewritten" start files are not in the writer's form (F1); creation never replaces
// a file that appeared after the check, and every save has a temp of its own (F2; driven through the test seam
// detail::SetSaveHookForTest, which pauses a save at kSynced / kBeforeCommit); a save flushes before it commits, and a
// failed flush (seam kSynced -> false) fails the save and keeps the old file (F3: the real FlushFileBuffers / fsync
// call itself is checked by reading only); a link named identity, dangling, is kUnreadable and never replaced (F4).

#include "../../src/retail/rpo_identity.h"

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::rpo;
namespace fs = std::filesystem;

namespace {

void Put(const fs::path& p, const std::string& text) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(text.data(), std::streamsize(text.size()));
}

std::optional<std::string> Get(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  if (!in.is_open()) return std::nullopt;
  return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

// Every temp file beside `file`: <name>.<anything>.tmp, which covers the save's own <name>.<16 hex>.tmp and the older
// <name>.tmp. An empty list for a missing folder.
std::vector<fs::path> Temps(const fs::path& file) {
  std::vector<fs::path> out;
  std::error_code e;
  const std::string stem = file.filename().string() + ".";
  for (fs::directory_iterator it(file.parent_path(), e), end; !e && it != end; it.increment(e)) {
    const std::string n = it->path().filename().string();
    if (n.size() >= stem.size() + 3 && n.compare(0, stem.size(), stem) == 0 && n.compare(n.size() - 4, 4, ".tmp") == 0)
      out.push_back(it->path());
  }
  return out;
}

// The save's own temp name: <name>.<16 lower-case hex>.tmp.
bool IsOwnTempName(const fs::path& tmp, const fs::path& file) {
  const std::string n = tmp.filename().string();
  const std::string stem = file.filename().string() + ".";
  if (tmp.parent_path() != file.parent_path()) return false;
  if (n.size() != stem.size() + 16 + 4 || n.compare(0, stem.size(), stem) != 0) return false;
  if (n.compare(n.size() - 4, 4, ".tmp") != 0) return false;
  for (size_t i = stem.size(); i < stem.size() + 16; ++i) {
    const char c = n[i];
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
  }
  return true;
}

// Installs a save hook for one scope and always removes it (a failed check never leaves it set).
struct HookScope {
  explicit HookScope(detail::SaveHook h) { detail::SetSaveHookForTest(std::move(h)); }
  ~HookScope() { detail::SetSaveHookForTest(nullptr); }
};

bool AllZero(const crypto::Key32& k) {
  for (uint8_t b : k)
    if (b != 0) return false;
  return true;
}

std::string HexOf(const crypto::Key32& k) {
  static const char* d = "0123456789abcdef";
  std::string s;
  for (uint8_t b : k) {
    s += d[b >> 4];
    s += d[b & 15];
  }
  return s;
}

bool IsPlayerDigits(const std::string& name) {
  if (name.size() != 10 || name.compare(0, 6, "PLAYER") != 0) return false;
  for (size_t i = 6; i < 10; ++i)
    if (name[i] < '0' || name[i] > '9') return false;
  return true;
}

// The seed 10 11 12 ... 2f: no zero byte, every byte different.
crypto::Key32 SeedA() {
  crypto::Key32 k{};
  for (size_t i = 0; i < k.size(); ++i) k[i] = uint8_t(0x10 + i);
  return k;
}
const char* kSeedAHex = "101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f";
const char* kSeedAHexUpper = "101112131415161718191A1B1C1D1E1F202122232425262728292A2B2C2D2E2F";

std::string Join(const std::vector<std::string>& lines, const char* eol) {
  std::string s;
  for (const std::string& l : lines) s += l + eol;
  return s;
}

// The good file every malformed row changes by one line.
std::vector<std::string> GoodLines() {
  return {"v=1", std::string("seed=") + kSeedAHex, "name=KASUMI", "number=66051"};
}

}  // namespace

int main() {
  std::error_code ec;
  crypto::Key32 tag{};
  if (!crypto::OsRandom(tag)) {
    std::printf("BROKEN TEST: OsRandom failed\n");
    return 2;
  }
  const fs::path root = fs::temp_directory_path() / "doa4_rpo_identity_test" / ("run_" + HexOf(tag).substr(0, 16));
  if (!fs::create_directories(root, ec)) {
    std::printf("BROKEN TEST: cannot create %s\n", root.string().c_str());
    return 2;
  }
  int case_no = 0;
  auto fresh = [&]() {  // a new empty folder per case; returns <folder>/identity
    const fs::path dir = root / ("c" + std::to_string(++case_no));
    fs::create_directories(dir);
    return dir / "identity";
  };

  std::printf("group: names\n");
  {
    // Every input of these rows also goes into the invariant corpus below (the macros record it).
    std::vector<std::string> corpus;
#define SAN(in, want)                       \
  do {                                      \
    corpus.push_back(std::string(in));      \
    CHECK(SanitiseName(in) == want);        \
  } while (0)
#define TYPED(in, want)                     \
  do {                                      \
    corpus.push_back(std::string(in));      \
    CHECK(TypedName(in) == want);           \
  } while (0)
#define VALID(in, want)                     \
  do {                                      \
    corpus.push_back(std::string(in));      \
    CHECK(ValidName(in) == want);           \
  } while (0)

    // SanitiseName: case kept, single spaces kept (server limits plan Task 9, SL-T9b).
    SAN("kasumi!", "kasumi");
    SAN("kas umi", "kas umi");
    SAN("ab-c", "abc");
    SAN("KASUMI", "KASUMI");
    SAN("", "PLAYER");
    SAN("!!! ---", "PLAYER");
    SAN("ABCDEFGHIJKLMNOPQRST", "ABCDEFGHIJKLMNO");  // cut at 15
    SAN("-ABCDEFGHIJKLMNOP", "ABCDEFGHIJKLMNO");     // dropped first, then cut: 15 kept
    SAN("ABCDEFGHIJKLMN!O", "ABCDEFGHIJKLMNO");
    SAN("z9a0", "z9a0");
    SAN("\xE9t\xC3\xA9\xFF\x7F\x01", "t");  // high and control bytes dropped, the 't' keeps its case
    SAN(std::string("A\0B", 3), "AB");
    SAN("{@[`", "PLAYER");  // the bytes beside A-Z and a-z
    SAN("/:", "PLAYER");    // the bytes beside 0-9
    // the plan's Step 1 rows
    SAN("Dw Test 1", "Dw Test 1");
    SAN("  Dw   Test  ", "Dw Test");
    SAN("a - b", "a b");
    SAN("ABCDEFGHIJKLMN OP", "ABCDEFGHIJKLMN");  // the cut at 15 leaves a trailing space, trimmed: 14
    SAN("1PLAYER", "1PLAYER");
    // SL-T9c: each row kills a named wrong version
    SAN("A" + std::string(14, ' ') + "B", "A B");    // A + 14 spaces + B: folded before the cut (cut-first: "A")
    SAN("  A", "A");                                 // leading trim
    SAN("A  ", "A");                                 // trailing trim
    SAN("a\tb", "ab");                               // a tab is not a space: dropped, never folded to one
    SAN("a\xA0" "b", "ab");                          // 0xA0 is not a space
    SAN("a - - b", "a b");                           // spaces brought together by the drop fold too (2 after 1)
    SAN(" ", "PLAYER");                              // empty after the trims
    SAN("   ", "PLAYER");
    SAN("ABCDEFGHIJKLMNO Z", "ABCDEFGHIJKLMNO");     // 15 letters, a space, Z: cut
    SAN("AZ az 09", "AZ az 09");                     // the kept side of every range edge (#1158)
    SAN("A\x1F!B", "AB");                            // 0x1F and 0x21, the bytes beside the space: dropped

    // TypedName (what a player may type): the plan's Step 1 rows
    TYPED("Dwreck", true);
    TYPED("Dw Test 1", true);
    TYPED("a", true);
    TYPED("1abc", false);  // a digit first
    TYPED(" Dw", false);
    TYPED("Dw ", false);
    TYPED("Dw  X", false);
    TYPED("Dw-1", false);
    TYPED("", false);
    TYPED("ABCDEFGHIJKLMNOP", false);  // 16
    // SL-T9c
    TYPED("A", true);
    TYPED("z", true);
    TYPED("A B C", true);
    TYPED("Abcdefghijklmn1", true);  // 15: last accepted
    TYPED("1", false);
    TYPED("9LIVES", false);
    TYPED("A\tB", false);
    TYPED("a_b", false);
    TYPED("Abcdefghijklmn1X", false);  // 16
    // the edges of every range: first byte (letters only) and a later byte (letters, digits, space)
    TYPED("Z", true);
    TYPED("@", false);
    TYPED("[", false);
    TYPED("`", false);
    TYPED("{", false);
    TYPED("0", false);
    TYPED("/", false);
    TYPED(":", false);
    TYPED("Aa", true);
    TYPED("Az", true);
    TYPED("AZ", true);
    TYPED("AA", true);
    TYPED("A0", true);
    TYPED("A9", true);
    TYPED("A@", false);
    TYPED("A[", false);
    TYPED("A`", false);
    TYPED("A{", false);
    TYPED("A/", false);
    TYPED("A:", false);
    TYPED("A!B", false);       // 0x21, beside the space
    TYPED("A\x1F" "B", false);  // 0x1F, beside the space

    // ValidName (a stored name): as TypedName, but a digit may come first. Old rows kept (SL-T9b).
    VALID("KASUMI", true);
    VALID("A", true);
    VALID("0", true);
    VALID("Z9", true);
    VALID("ABCDEFGHIJKLMNO", true);    // 15: last accepted
    VALID("ABCDEFGHIJKLMNOP", false);  // 16
    VALID("", false);
    VALID("kasumi", true);  // case kept
    VALID("KASUMi", true);
    VALID("KAS UMI", true);  // a single space
    VALID("A-B", false);
    VALID("A\xC3", false);
    VALID(std::string("A\0", 2), false);
    VALID("@", false);
    VALID("[", false);
    VALID("/", false);
    VALID(":", false);
    // the plan's Step 1 rows
    VALID("1abc", true);
    VALID("PLAYER1234", true);
    VALID("Dw Test 1", true);
    VALID(" Dw", false);
    VALID("Dw ", false);
    VALID("Dw  X", false);
    VALID("Abcdefghijklmn1X", false);  // 16
    // SL-T9c
    VALID("1", true);
    VALID("9LIVES", true);
    VALID("A B", true);
    VALID("1 ", false);
    VALID(" 1", false);
    VALID("A\tB", false);
    VALID("a-b", false);
    VALID("\xC3\xA9", false);
    // the edges of every range: first byte (letters, digits) and a later byte (letters, digits, space)
    VALID("a", true);
    VALID("z", true);
    VALID("Z", true);
    VALID("9", true);
    VALID("`", false);
    VALID("{", false);
    VALID(" ", false);
    VALID("Aa", true);
    VALID("Az", true);
    VALID("AZ", true);
    VALID("AA", true);
    VALID("A0", true);
    VALID("A9", true);
    VALID("A@", false);
    VALID("A[", false);
    VALID("A`", false);
    VALID("A{", false);
    VALID("A/", false);
    VALID("A:", false);
    VALID("A!B", false);       // 0x21, beside the space
    VALID("A\x1F" "B", false);  // 0x1F, beside the space
#undef SAN
#undef TYPED
#undef VALID

    // SL-T9d: the invariant ValidName(SanitiseName(s)), and SanitiseName(SanitiseName(s)) == SanitiseName(s), over
    // every 1-byte string, every row input above, 200 strings over all bytes and 200 over {' ', 'a', 'Z', '7', '-',
    // '\t'} (random bytes hit a space once in 256), from the LCG x = x * 6364136223846793005 + 1442695040888963407,
    // seed 1, length (x >> 33) % 41, each byte from a new x: (x >> 33) % 256 or the alphabet's (x >> 33) % 6.
    const size_t rows = corpus.size();
    for (int b = 0; b < 256; ++b) corpus.push_back(std::string(1, char(b)));
    uint64_t x = 1;
    auto next = [&x]() {
      x = x * 6364136223846793005ull + 1442695040888963407ull;
      return x >> 33;
    };
    const char kAlphabet[6] = {' ', 'a', 'Z', '7', '-', '\t'};
    for (int set = 0; set < 2; ++set) {
      for (int i = 0; i < 200; ++i) {
        const size_t len = size_t(next() % 41);
        std::string s;
        for (size_t j = 0; j < len; ++j) s += set == 0 ? char(next() % 256) : kAlphabet[next() % 6];
        corpus.push_back(s);
      }
    }
    int not_valid = 0, not_fixed = 0, shown = 0;
    for (const std::string& s : corpus) {
      const std::string once = SanitiseName(s);
      const bool valid = ValidName(once);
      const bool fixed = SanitiseName(once) == once;
      if (!valid) ++not_valid;
      if (!fixed) ++not_fixed;
      if ((!valid || !fixed) && shown < 20) {
        ++shown;
        std::string hex;
        for (unsigned char c : s) {
          static const char* d = "0123456789abcdef";
          hex += d[c >> 4];
          hex += d[c & 15];
        }
        std::printf("  invariant broken (valid %d, fixed %d) for hex [%s]\n", int(valid), int(fixed), hex.c_str());
      }
    }
    std::printf("invariant: %zu strings (%zu row inputs)\n", corpus.size(), rows);
    CHECK(rows == 124u && corpus.size() == 780u);  // 124 row lines above (30 SAN, 41 TYPED, 53 VALID) + 256 + 400
    CHECK(not_valid == 0);
    CHECK(not_fixed == 0);
  }

  std::printf("group: a missing file is created, a second load returns it\n");
  {
    const fs::path dir = root / "made";
    const fs::path file = dir / "online" / "identity";  // its folder does not exist either
    IdentityError e = IdentityError::kMalformed;
    const Identity a = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(fs::is_regular_file(file));
    CHECK(Temps(file).empty());
    CHECK(!AllZero(a.seed));
    CHECK(IsPlayerDigits(a.name));
    CHECK(ValidName(a.name));
    CHECK(a.number == 0u);
    const std::optional<std::string> text = Get(file);
    CHECK(text.has_value() &&
          *text == "v=1\nseed=" + HexOf(a.seed) + "\nname=" + a.name + "\nnumber=0\n");  // LF only
    e = IdentityError::kMalformed;
    const Identity b = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(b.seed == a.seed);
    CHECK(b == a);
    CHECK(Get(file) == text);  // the second load wrote nothing

    const fs::path other = root / "made2" / "identity";
    e = IdentityError::kMalformed;
    const Identity c = LoadOrCreateIdentity(other, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(c.seed != a.seed);  // OsRandom, not a fixed seed

    const Identity d = LoadOrCreateIdentity(root / "made3" / "identity", nullptr);  // a null error pointer is allowed
    CHECK(fs::is_regular_file(root / "made3" / "identity"));
    CHECK(IsPlayerDigits(d.name));
    CHECK(!(a.name == c.name && c.name == d.name));  // the digits come from OsRandom (all three equal: 1 in 10^8)
  }

  std::printf("group: a missing file that cannot be created\n");
  {
    const fs::path blocker = fresh();  // a regular FILE where the folder should be
    Put(blocker, "x");
    IdentityError e = IdentityError::kNone;
    const Identity id = LoadOrCreateIdentity(blocker / "identity", &e);
    CHECK(e == IdentityError::kCannotCreate);
    CHECK(id == Identity{});
    CHECK(Get(blocker) == std::optional<std::string>("x"));

    const fs::path file = fresh();  // the folder exists, but the flush to the disk fails (seam: kSynced -> false)
    {
      HookScope scope([](detail::SaveStage s, const fs::path&, const fs::path&) {
        return s != detail::SaveStage::kSynced;
      });
      e = IdentityError::kNone;
      const Identity id2 = LoadOrCreateIdentity(file, &e);
      CHECK(e == IdentityError::kCannotCreate);
      CHECK(id2 == Identity{});
    }
    CHECK(!fs::exists(file));
    CHECK(Temps(file).empty());
  }

  std::printf("group: creation never replaces a file that appeared after the check (F2)\n");
  {
    // Between our check and our commit another process creates the file (the seam writes it at kBeforeCommit). Ours
    // must be dropped: the file keeps the other bytes, the load returns the other identity, no temp is left.
    const fs::path file = fresh();
    const std::string other = std::string("v=1\nseed=") + kSeedAHex + "\nname=OTHER\nnumber=66051\n";
    int calls = 0;
    IdentityError e = IdentityError::kMalformed;
    Identity got;
    {
      HookScope scope([&](detail::SaveStage s, const fs::path& tmp, const fs::path& f) {
        if (s == detail::SaveStage::kBeforeCommit) {
          ++calls;
          CHECK(IsOwnTempName(tmp, f));
          Put(f, other);
        }
        return true;
      });
      got = LoadOrCreateIdentity(file, &e);
    }
    CHECK(calls == 1);
    CHECK(e == IdentityError::kNone);
    CHECK(got.seed == SeedA() && got.name == "OTHER" && got.number == 66051u);
    CHECK(Get(file) == std::optional<std::string>(other));
    CHECK(Temps(file).empty());
  }

  std::printf("group: creation where the folder has no hard links (N1, seam: the link step's errno)\n");
  {
    struct LinkScope {
      explicit LinkScope(detail::LinkHook h) { detail::SetLinkHookForTest(std::move(h)); }
      ~LinkScope() { detail::SetLinkHookForTest(nullptr); }
    };
    const std::string other = std::string("v=1\nseed=") + kSeedAHex + "\nname=OTHER\nnumber=66051\n";
    // Each "no hard links" errno: the link step does not run, the fallback creates the file; no temp is left.
    const int no_links[] = {EPERM, ENOTSUP, EOPNOTSUPP, ENOSYS, EXDEV};
    for (int code : no_links) {
      const fs::path file = fresh();
      int calls = 0;
      IdentityError e = IdentityError::kMalformed;
      Identity made;
      {
        LinkScope scope([&](const fs::path&, const fs::path&) -> std::optional<int> {
          ++calls;
          return code;
        });
        made = LoadOrCreateIdentity(file, &e);
      }
      const bool created = calls == 1 && e == IdentityError::kNone && fs::is_regular_file(file) &&
                           IsPlayerDigits(made.name) && !AllZero(made.seed);
      IdentityError e2 = IdentityError::kMalformed;
      const bool same = LoadOrCreateIdentity(file, &e2) == made && e2 == IdentityError::kNone;
      const bool no_tmp = Temps(file).empty();
      CHECK(created);
      CHECK(same);
      CHECK(no_tmp);
      if (!created || !same || !no_tmp) std::printf("  errno: %d\n", code);
    }
    {  // at the seam point another process has made the file, and links are not supported: never replaced
      const fs::path file = fresh();
      IdentityError e = IdentityError::kMalformed;
      Identity got;
      {
        LinkScope scope([&](const fs::path&, const fs::path& f) -> std::optional<int> {
          Put(f, other);
          return ENOTSUP;
        });
        got = LoadOrCreateIdentity(file, &e);
      }
      CHECK(e == IdentityError::kNone);
      CHECK(got.name == "OTHER" && got.seed == SeedA() && got.number == 66051u);
      CHECK(Get(file) == std::optional<std::string>(other));
      CHECK(Temps(file).empty());
    }
    {  // the link step reports EEXIST (another process won): that file is loaded, ours dropped
      const fs::path file = fresh();
      IdentityError e = IdentityError::kMalformed;
      Identity got;
      {
        LinkScope scope([&](const fs::path&, const fs::path& f) -> std::optional<int> {
          Put(f, other);
          return EEXIST;
        });
        got = LoadOrCreateIdentity(file, &e);
      }
      CHECK(e == IdentityError::kNone);
      CHECK(got.name == "OTHER");
      CHECK(Get(file) == std::optional<std::string>(other));
      CHECK(Temps(file).empty());
    }
    {  // any other error (EIO) is a failure: no fallback, no file, no temp
      const fs::path file = fresh();
      IdentityError e = IdentityError::kNone;
      Identity got;
      {
        LinkScope scope([](const fs::path&, const fs::path&) -> std::optional<int> { return EIO; });
        got = LoadOrCreateIdentity(file, &e);
      }
      CHECK(e == IdentityError::kCannotCreate);
      CHECK(got == Identity{});
      CHECK(!fs::exists(file));
      CHECK(Temps(file).empty());
    }
    {  // nullopt runs the real step (the control: the seam itself changes nothing)
      const fs::path file = fresh();
      int calls = 0;
      IdentityError e = IdentityError::kMalformed;
      {
        LinkScope scope([&](const fs::path&, const fs::path&) -> std::optional<int> {
          ++calls;
          return std::nullopt;
        });
        (void)LoadOrCreateIdentity(file, &e);
      }
      CHECK(calls == 1);
      CHECK(e == IdentityError::kNone && fs::is_regular_file(file));
      CHECK(Temps(file).empty());
    }
  }

  std::printf("group: every save flushes to the disk before it commits, through a temp of its own (F2, F3)\n");
  {
    const fs::path file = fresh();
    const std::string old_text = std::string("v=1\nseed=") + kSeedAHex + "\nname=OLD\nnumber=0\n";
    Put(file, old_text);
    crypto::Key32 seed2{};
    seed2.fill(0x5A);
    const Identity next{seed2, "NEW", 0x630001u};
    std::vector<detail::SaveStage> stages;
    bool old_kept_at_commit = false, temp_full_at_commit = false, own_name = false;
    {
      HookScope scope([&](detail::SaveStage s, const fs::path& tmp, const fs::path& f) {
        stages.push_back(s);
        if (s == detail::SaveStage::kBeforeCommit) {  // the file still holds the old bytes; the temp the whole new one
          old_kept_at_commit = Get(f) == std::optional<std::string>(old_text);
          const std::optional<std::string> t = Get(tmp);
          temp_full_at_commit = t.has_value() && t->size() > 80 && t->find("name=NEW\nnumber=6488065\n") != std::string::npos;
          own_name = IsOwnTempName(tmp, f);
        }
        return true;
      });
      CHECK(SaveIdentity(file, next));
    }
    CHECK(stages.size() == 2 && stages[0] == detail::SaveStage::kSynced && stages[1] == detail::SaveStage::kBeforeCommit);
    CHECK(old_kept_at_commit);
    CHECK(temp_full_at_commit);
    CHECK(own_name);
    IdentityError e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file, &e) == next && e == IdentityError::kNone);
    CHECK(Temps(file).empty());

    // The flush to the disk fails (seam kSynced -> false): the save fails, the old file is untouched, no temp left.
    const std::string before = Get(file).value_or("");
    {
      HookScope scope([](detail::SaveStage s, const fs::path&, const fs::path&) {
        return s != detail::SaveStage::kSynced;
      });
      CHECK(!SaveIdentity(file, Identity{SeedA(), "LOST", 0u}));
    }
    CHECK(!before.empty() && Get(file) == std::optional<std::string>(before));
    CHECK(Temps(file).empty());

    // The commit step fails (seam kBeforeCommit -> false): the same.
    {
      HookScope scope([](detail::SaveStage s, const fs::path&, const fs::path&) {
        return s != detail::SaveStage::kBeforeCommit;
      });
      CHECK(!SaveIdentity(file, Identity{SeedA(), "LOST", 0u}));
    }
    CHECK(Get(file) == std::optional<std::string>(before));
    CHECK(Temps(file).empty());

    // A creation goes the same way: flushed, then committed.
    stages.clear();
    {
      HookScope scope([&](detail::SaveStage s, const fs::path&, const fs::path&) {
        stages.push_back(s);
        return true;
      });
      e = IdentityError::kMalformed;
      (void)LoadOrCreateIdentity(fresh(), &e);
    }
    CHECK(e == IdentityError::kNone);
    CHECK(stages.size() == 2 && stages[0] == detail::SaveStage::kSynced && stages[1] == detail::SaveStage::kBeforeCommit);
  }

  std::printf("group: two saves in flight on one file never share a temp (F2)\n");
  {
    // Save A pauses before its commit; save B runs whole inside that pause (another process). A's temp must still
    // hold A's complete bytes after B, both saves succeed, the file ends whole (the last commit, A's), no temp left.
    const fs::path file = fresh();
    crypto::Key32 sa{}, sb{};
    sa.fill(0x11);
    sb.fill(0x22);
    const Identity a{sa, "SAVEA", 0x101u};
    const Identity b{sb, "SAVEB", 0x102u};
    bool nested = false, b_ok = false, a_temp_intact = false, distinct = false;
    fs::path a_tmp;
    {
      HookScope scope([&](detail::SaveStage s, const fs::path& tmp, const fs::path& f) {
        if (s != detail::SaveStage::kBeforeCommit) return true;
        if (nested) {  // B's pause point: A's temp is still there, and B's is another file
          distinct = tmp != a_tmp && fs::exists(a_tmp);
          return true;
        }
        nested = true;
        a_tmp = tmp;
        b_ok = SaveIdentity(f, b);
        const std::optional<std::string> t = Get(a_tmp);
        a_temp_intact = t.has_value() && t->find("name=SAVEA\nnumber=257\n") != std::string::npos;
        return true;
      });
      CHECK(SaveIdentity(file, a));
    }
    CHECK(b_ok);
    CHECK(distinct);
    CHECK(a_temp_intact);
    IdentityError e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file, &e) == a && e == IdentityError::kNone);
    CHECK(Temps(file).empty());
  }

  std::printf("group: a good file loads exactly; its bytes are not rewritten\n");
  {
    // The start bytes are NOT the writer's form (keys in another order, a blank line at the end), so a load that
    // rewrote the file would change them (#0817; review finding F1).
    const fs::path file = fresh();
    const std::string text = std::string("seed=") + kSeedAHex + "\nv=1\nname=KASUMI\nnumber=66051\n\n";
    Put(file, text);
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.seed == SeedA());
    CHECK(id.name == "KASUMI");
    CHECK(id.number == 66051u);  // 0x010203
    CHECK(Get(file) == std::optional<std::string>(text));
  }
  {  // CR LF line ends, upper-case hex, empty lines, no newline at the end
    const fs::path file = fresh();
    const std::string text = std::string("v=1\r\n\r\nseed=") + kSeedAHexUpper + "\r\nname=KASUMI\r\n\r\nnumber=66051";
    Put(file, text);
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.seed == SeedA());
    CHECK(id.name == "KASUMI");
    CHECK(id.number == 66051u);
    CHECK(Get(file) == std::optional<std::string>(text));
  }
  {  // keys in another order; number 0; the top number
    const fs::path file = fresh();
    Put(file, std::string("number=16777214\nname=RYU\nseed=") + kSeedAHex + "\nv=1\n");
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.number == 16777214u);
    CHECK(id.name == "RYU");
    const fs::path file0 = fresh();
    Put(file0, std::string("v=1\nseed=") + kSeedAHex + "\nname=RYU\nnumber=0\n");
    e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file0, &e).number == 0u && e == IdentityError::kNone);
  }

  std::printf("group: a hand-edited name passes SanitiseName\n");
  {
    const fs::path file = fresh();
    const std::string text = std::string("v=1\nseed=") + kSeedAHex + "\nname=kasumi!\nnumber=66051\n";
    Put(file, text);
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.name == "kasumi");  // case kept (server limits Task 9)
    CHECK(id.seed == SeedA());
    CHECK(Get(file) == std::optional<std::string>(text));  // not rewritten with the clean name
    const fs::path file2 = fresh();
    Put(file2, std::string("v=1\nseed=") + kSeedAHex + "\nname=\nnumber=0\n");
    e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file2, &e).name == "PLAYER" && e == IdentityError::kNone);

    // Server limits Task 9 (SL-T9e): a spaced mixed-case name, an old-rule name, a digit-first old-rule name load
    // unchanged; garbage loads as "PLAYER". CR LF start files (not the writer's form): a load never rewrites them.
    struct NameRow {
      const char* stored;
      const char* loads;
    };
    const NameRow name_rows[] = {{"Dw Test 1", "Dw Test 1"}, {"KASUMI", "KASUMI"}, {"  !!", "PLAYER"}, {"9LIVES", "9LIVES"}};
    for (const NameRow& r : name_rows) {
      const fs::path f = fresh();
      const std::string t = std::string("v=1\r\nseed=") + kSeedAHex + "\r\nname=" + r.stored + "\r\nnumber=66051\r\n";
      Put(f, t);
      e = IdentityError::kMalformed;
      const Identity got = LoadOrCreateIdentity(f, &e);
      const bool ok = e == IdentityError::kNone && got.name == r.loads && got.seed == SeedA() && got.number == 66051u;
      const bool same = Get(f) == std::optional<std::string>(t);
      CHECK(ok);
      CHECK(same);
      if (!ok || !same) std::printf("  stored name: [%s] loaded [%s]\n", r.stored, got.name.c_str());
    }
  }

  std::printf("group: malformed files are refused and never written\n");
  {
    struct Row {
      const char* what;
      std::string text;
    };
    const std::string seed = std::string("seed=") + kSeedAHex;
    std::vector<Row> rows = {
        {"seed=zz", Join({"v=1", "seed=zz", "name=KASUMI", "number=66051"}, "\n")},
        {"seed 63 hex", Join({"v=1", seed.substr(0, seed.size() - 1), "name=KASUMI", "number=66051"}, "\n")},
        {"seed 65 hex", Join({"v=1", seed + "0", "name=KASUMI", "number=66051"}, "\n")},
        {"seed with g", Join({"v=1", "seed=g" + seed.substr(6), "name=KASUMI", "number=66051"}, "\n")},
        {"seed empty", Join({"v=1", "seed=", "name=KASUMI", "number=66051"}, "\n")},
        {"no v line", Join({seed, "name=KASUMI", "number=66051"}, "\n")},
        {"v=2", Join({"v=2", seed, "name=KASUMI", "number=66051"}, "\n")},
        {"no seed", Join({"v=1", "name=KASUMI", "number=66051"}, "\n")},
        {"no name", Join({"v=1", seed, "number=66051"}, "\n")},
        {"no number", Join({"v=1", seed, "name=KASUMI"}, "\n")},
        {"unknown key", Join({"v=1", seed, "name=KASUMI", "number=66051", "colour=1"}, "\n")},
        {"key case", Join({"v=1", seed, "Name=KASUMI", "number=66051"}, "\n")},
        {"key with space", Join({"v=1", seed, "name =KASUMI", "number=66051"}, "\n")},
        {"duplicated name", Join({"v=1", seed, "name=KASUMI", "name=RYU", "number=66051"}, "\n")},
        {"duplicated v", Join({"v=1", "v=1", seed, "name=KASUMI", "number=66051"}, "\n")},
        {"duplicated seed", Join({"v=1", seed, seed, "name=KASUMI", "number=66051"}, "\n")},
        {"duplicated number", Join({"v=1", seed, "name=KASUMI", "number=66051", "number=66051"}, "\n")},
        {"line without =", Join({"v=1", seed, "name=KASUMI", "number=66051", "hello"}, "\n")},
        {"number low byte 0", Join({"v=1", seed, "name=KASUMI", "number=256"}, "\n")},
        {"number low byte 255", Join({"v=1", seed, "name=KASUMI", "number=255"}, "\n")},
        {"number 16777215", Join({"v=1", seed, "name=KASUMI", "number=16777215"}, "\n")},
        {"number 16777217", Join({"v=1", seed, "name=KASUMI", "number=16777217"}, "\n")},
        {"number 2^32+1", Join({"v=1", seed, "name=KASUMI", "number=4294967297"}, "\n")},
        {"number 11 digits", Join({"v=1", seed, "name=KASUMI", "number=00000066051"}, "\n")},
        {"number -1", Join({"v=1", seed, "name=KASUMI", "number=-1"}, "\n")},
        {"number +1", Join({"v=1", seed, "name=KASUMI", "number=+1"}, "\n")},
        {"number empty", Join({"v=1", seed, "name=KASUMI", "number="}, "\n")},
        {"number 12a", Join({"v=1", seed, "name=KASUMI", "number=66051a"}, "\n")},
        {"number space", Join({"v=1", seed, "name=KASUMI", "number= 66051"}, "\n")},
        {"lone CR line ends", Join({"v=1", seed, "name=KASUMI", "number=66051"}, "\r")},
        {"empty file", ""},
    };
    for (const Row& r : rows) {
      const fs::path file = fresh();
      Put(file, r.text);
      IdentityError e = IdentityError::kNone;
      const Identity id = LoadOrCreateIdentity(file, &e);
      const bool refused = e == IdentityError::kMalformed;
      const bool same = Get(file) == std::optional<std::string>(r.text);
      const bool no_tmp = Temps(file).empty();
      const bool empty = id == Identity{};
      CHECK(refused);
      CHECK(same);
      CHECK(no_tmp);
      CHECK(empty);
      if (!refused || !same || !no_tmp || !empty) std::printf("  row: %s\n", r.what);
    }
  }

  std::printf("group: the size bound\n");
  {
    std::string good = Join(GoodLines(), "\n");
    std::string at = good + std::string(kIdentityMaxBytes - good.size(), '\n');  // exactly the bound: accepted
    CHECK(at.size() == 4096u);
    const fs::path f1 = fresh();
    Put(f1, at);
    IdentityError e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(f1, &e).number == 66051u);
    CHECK(e == IdentityError::kNone);
    const std::string over = at + "\n";  // one byte more: refused
    const fs::path f2 = fresh();
    Put(f2, over);
    e = IdentityError::kNone;
    (void)LoadOrCreateIdentity(f2, &e);
    CHECK(e == IdentityError::kMalformed);
    CHECK(Get(f2) == std::optional<std::string>(over));
  }

  std::printf("group: a file that exists but cannot be read (a directory named identity)\n");
  {
    const fs::path file = fresh();
    fs::create_directory(file);
    IdentityError e = IdentityError::kNone;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kUnreadable);
    CHECK(id == Identity{});
    CHECK(fs::is_directory(file));
    CHECK(fs::is_empty(file, ec) && !ec);
    CHECK(Temps(file).empty());
  }

  std::printf("group: SaveIdentity then load\n");
  {
    const fs::path file = fresh();
    const Identity want{SeedA(), "RYU", 0x630001u};
    CHECK(SaveIdentity(file, want));
    CHECK(Get(file) == std::optional<std::string>(std::string("v=1\nseed=") + kSeedAHex + "\nname=RYU\nnumber=6488065\n"));
    CHECK(Temps(file).empty());
    IdentityError e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file, &e) == want);
    CHECK(e == IdentityError::kNone);

    crypto::Key32 seed2{};
    seed2.fill(0xA5);
    const Identity next{seed2, "HAYATE1", 16777214u};  // over the existing file
    CHECK(SaveIdentity(file, next));
    e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file, &e) == next);
    CHECK(e == IdentityError::kNone);
    CHECK(Temps(file).empty());

    const std::string before = Get(file).value_or("");  // refused identities write nothing
    CHECK(!before.empty());
    CHECK(!SaveIdentity(file, Identity{SeedA(), "ryu!", 1u}));  // was "ryu": a valid name since server limits Task 9
    CHECK(!SaveIdentity(file, Identity{SeedA(), " Dw", 1u}));   // SL-T9e: a leading space
    CHECK(!SaveIdentity(file, Identity{SeedA(), "Dw  X", 1u}));  // two spaces in a row
    CHECK(!SaveIdentity(file, Identity{SeedA(), "Dw ", 1u}));   // a trailing space
    CHECK(!SaveIdentity(file, Identity{SeedA(), "", 1u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "ABCDEFGHIJKLMNOP", 1u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "RYU", 256u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "RYU", 16777215u}));
    CHECK(Get(file) == std::optional<std::string>(before));
    CHECK(Temps(file).empty());
    CHECK(SaveIdentity(file, Identity{SeedA(), "RYU", 0u}));  // number 0 is allowed
    CHECK(Temps(file).empty());

    // SL-T9e: a spaced mixed-case name and a digit-first old-rule name save and read back unchanged (SaveIdentity uses
    // ValidName, not TypedName).
    const Identity spaced{SeedA(), "Dw Test 1", 66051u};
    CHECK(SaveIdentity(file, spaced));
    CHECK(ReadIdentity(file, nullptr) == std::optional<Identity>(spaced));
    CHECK(Get(file).value_or("").find("\nname=Dw Test 1\n") != std::string::npos);
    const Identity digit_first{SeedA(), "9LIVES", 66051u};
    CHECK(SaveIdentity(file, digit_first));
    CHECK(ReadIdentity(file, nullptr) == std::optional<Identity>(digit_first));
    CHECK(Temps(file).empty());

    const fs::path dirfile = fresh();  // the target is a directory: refused, no temp left
    fs::create_directory(dirfile);
    CHECK(!SaveIdentity(dirfile, want));
    CHECK(fs::is_directory(dirfile));
    CHECK(Temps(dirfile).empty());
  }

  std::printf("group: ReadIdentity reads and never creates (Task 17, R169)\n");
  {
    // a missing file in a missing folder: nullopt, kUnreadable, neither the file nor its folder made
    const fs::path dir = root / ("c" + std::to_string(++case_no));  // never created
    const fs::path missing = dir / "identity";
    IdentityError e = IdentityError::kNone;
    CHECK(!ReadIdentity(missing, &e).has_value());
    CHECK(e == IdentityError::kUnreadable);
    CHECK(!fs::exists(dir));
    // a missing file in an existing folder: the same, no file and no temp made
    const fs::path missing2 = fresh();
    e = IdentityError::kNone;
    CHECK(!ReadIdentity(missing2, &e).has_value());
    CHECK(e == IdentityError::kUnreadable);
    CHECK(!fs::exists(missing2) && Temps(missing2).empty());
    // malformed (one change from a good file, bytes the writer never writes): nullopt, kMalformed, bytes unchanged
    const fs::path bad = fresh();
    const std::string junk = "v=1\r\nseed=zz\r\nname=KASUMI\r\nnumber=66051\r\n";
    Put(bad, junk);
    e = IdentityError::kNone;
    CHECK(!ReadIdentity(bad, &e).has_value());
    CHECK(e == IdentityError::kMalformed);
    CHECK(Get(bad) == std::optional<std::string>(junk));
    // a good file (CR LF, a hand-edited lower-case name): equal to LoadOrCreateIdentity's result, kNone, not rewritten
    const fs::path good = fresh();
    const std::string text = "v=1\r\nseed=" + std::string(kSeedAHex) + "\r\nname=kasumi\r\nnumber=66051\r\n";
    Put(good, text);
    e = IdentityError::kMalformed;
    const std::optional<Identity> read = ReadIdentity(good, &e);
    CHECK(e == IdentityError::kNone);
    IdentityError e2 = IdentityError::kMalformed;
    const Identity loaded = LoadOrCreateIdentity(good, &e2);
    CHECK(e2 == IdentityError::kNone);
    CHECK(read.has_value() && *read == loaded);
    CHECK(read.has_value() && read->seed == SeedA() && read->name == "kasumi" && read->number == 66051u);
    CHECK(Get(good) == std::optional<std::string>(text));
    // a null error pointer is allowed
    CHECK(ReadIdentity(good, nullptr) == std::optional<Identity>(loaded));
    CHECK(!ReadIdentity(missing, nullptr).has_value() && !fs::exists(dir));
  }

  std::printf("group: leftover temp files are ignored and left alone\n");
  {
    // Both temp shapes: the save's own <file>.<16 hex>.tmp and the older <file>.tmp. The good file is NOT in the
    // writer's form (CR LF), so a load that rewrote it would show.
    const fs::path file = fresh();
    const std::string text = Join(GoodLines(), "\r\n");
    Put(file, text);
    fs::path t_new = file;
    t_new += ".0123456789abcdef.tmp";
    fs::path t_old = file;
    t_old += ".tmp";
    const std::string junk = "v=1\nseed=zz\n";
    Put(t_new, junk);
    Put(t_old, junk);
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.seed == SeedA() && id.name == "KASUMI" && id.number == 66051u);
    CHECK(Get(file) == std::optional<std::string>(text));
    CHECK(Get(t_new) == std::optional<std::string>(junk) && Get(t_old) == std::optional<std::string>(junk));
    CHECK(Temps(file).size() == 2u);
    CHECK(SaveIdentity(file, id));  // a save beside them leaves them too, and adds none
    CHECK(Get(t_new) == std::optional<std::string>(junk) && Get(t_old) == std::optional<std::string>(junk));
    CHECK(Temps(file).size() == 2u);

    // Only a (good-looking) temp file of each shape: not recovered, a new identity is made; the temps stay.
    const fs::path lone = fresh();
    const std::string tmp_text = std::string("v=1\nseed=") + kSeedAHex + "\nname=KASUMI\nnumber=66051\n";
    fs::path l_new = lone;
    l_new += ".fedcba9876543210.tmp";
    fs::path l_old = lone;
    l_old += ".tmp";
    Put(l_new, tmp_text);
    Put(l_old, tmp_text);
    e = IdentityError::kMalformed;
    const Identity made = LoadOrCreateIdentity(lone, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(made.seed != SeedA());
    CHECK(made.number == 0u);
    CHECK(IsPlayerDigits(made.name));
    CHECK(fs::is_regular_file(lone));
    CHECK(Get(l_new) == std::optional<std::string>(tmp_text) && Get(l_old) == std::optional<std::string>(tmp_text));
    CHECK(Temps(lone).size() == 2u);
  }

  std::printf("group: a link named identity (F4)\n");
  {
    // A dangling link (its target on an unplugged drive) exists: kUnreadable, and the link is never replaced. A link
    // to a good file loads it. Runs only where this account can make a link; the summary line says so either way.
    const fs::path file = fresh();
    const fs::path target = root / "nowhere" / "identity";  // the folder "nowhere" does not exist
    std::error_code le;
    fs::create_symlink(target, file, le);
    if (le) {
      std::printf("links: NOT TESTED (cannot create a link here: %s)\n", le.message().c_str());
    } else {
      std::printf("links: tested\n");
      IdentityError e = IdentityError::kNone;
      const Identity id = LoadOrCreateIdentity(file, &e);
      CHECK(e == IdentityError::kUnreadable);
      CHECK(id == Identity{});
      CHECK(fs::is_symlink(fs::symlink_status(file, ec)));
      CHECK(fs::read_symlink(file, ec) == target);
      CHECK(!fs::exists(target.parent_path()));
      CHECK(Temps(file).empty());

      const fs::path good = fresh();
      const std::string text = Join(GoodLines(), "\r\n");
      Put(good, text);
      const fs::path link = good.parent_path() / "link";
      fs::create_symlink(good, link, le);
      CHECK(!le);
      e = IdentityError::kMalformed;
      const Identity via = LoadOrCreateIdentity(link, &e);
      CHECK(e == IdentityError::kNone);
      CHECK(via.seed == SeedA() && via.name == "KASUMI");
      CHECK(fs::is_symlink(fs::symlink_status(link, ec)));
      CHECK(Get(good) == std::optional<std::string>(text));
    }
  }

  fs::remove_all(root, ec);  // only this run's folder
  if (ec) std::printf("note: could not remove %s\n", root.string().c_str());

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
