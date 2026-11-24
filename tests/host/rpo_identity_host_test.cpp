// Host test for the real-online identity file and name rules (src/retail/rpo_identity.h, rpo_identity.cpp). Built
// and run by run_rpo_identity_test.bat (links rpo_crypto for OsRandom). Opens no socket. Writes only under its own
// per-run folder <temp>/doa4_rpo_identity_test/run_<random hex>, and removes that folder (only it) at the end.
//
// Oracle: the plan's Task 9 block and the controller's rulings PR-9a (SanitiseName upper-cases first: "kasumi!" ->
// "KASUMI", "kas umi" -> "KASUMI", "ab-c" -> "ABC"), PR-9b (CR LF and LF read; unknown key, missing v=1, duplicated key,
// a seed that is not 64 hex digits, a number failing ValidNumber other than 0: kMalformed; writing uses LF), PR-9c (a
// DIRECTORY named identity is the unreadable fixture; it is still there and empty afterwards), and rule 5 (a leftover
// temp file is ignored).
//
// Every refusal row asserts WHICH error (kMalformed vs kUnreadable vs kNone), and that the file's bytes are unchanged
// and no temp file appeared. The malformed fixtures are each ONE change from a good file, and their bytes are never
// what the writer writes (a rewrite would change them). Wrong versions excluded: SanitiseName dropping before
// upper-casing ("kasumi!" -> "PLAYER"), cutting before dropping ("-ABCDEFGHIJKLMNOP" keeps 15, not 14), upper-casing
// high bytes; a duplicated key read as "last wins" (both name lines are valid names); a number cut to 32 bits
// (4294967297 would read as 1); a temp file recovered when the file is missing; a load that rewrites the file.

#include "../../src/retail/rpo_identity.h"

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

fs::path Tmp(const fs::path& file) {
  fs::path t = file;
  t += ".tmp";
  return t;
}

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
    CHECK(SanitiseName("kasumi!") == "KASUMI");
    CHECK(SanitiseName("kas umi") == "KASUMI");
    CHECK(SanitiseName("ab-c") == "ABC");
    CHECK(SanitiseName("KASUMI") == "KASUMI");
    CHECK(SanitiseName("") == "PLAYER");
    CHECK(SanitiseName("!!! ---") == "PLAYER");
    CHECK(SanitiseName("ABCDEFGHIJKLMNOPQRST") == "ABCDEFGHIJKLMNO");  // cut at 15
    CHECK(SanitiseName("-ABCDEFGHIJKLMNOP") == "ABCDEFGHIJKLMNO");     // dropped first, then cut: 15 kept
    CHECK(SanitiseName("ABCDEFGHIJKLMN!O") == "ABCDEFGHIJKLMNO");
    CHECK(SanitiseName("z9a0") == "Z9A0");
    CHECK(SanitiseName("\xE9t\xC3\xA9\xFF\x7F\x01") == "T");  // high and control bytes dropped, never upper-cased
    CHECK(SanitiseName(std::string("A\0B", 3)) == "AB");
    CHECK(SanitiseName("{@[`") == "PLAYER");  // the bytes beside A-Z and a-z
    CHECK(SanitiseName("/:") == "PLAYER");    // the bytes beside 0-9

    CHECK(ValidName("KASUMI"));
    CHECK(ValidName("A"));
    CHECK(ValidName("0"));
    CHECK(ValidName("Z9"));
    CHECK(ValidName("ABCDEFGHIJKLMNO"));    // 15: last accepted
    CHECK(!ValidName("ABCDEFGHIJKLMNOP"));  // 16
    CHECK(!ValidName(""));
    CHECK(!ValidName("kasumi"));  // no case folding
    CHECK(!ValidName("KASUMi"));
    CHECK(!ValidName("KAS UMI"));
    CHECK(!ValidName("A-B"));
    CHECK(!ValidName("A\xC3"));
    CHECK(!ValidName(std::string("A\0", 2)));
    CHECK(!ValidName("@"));
    CHECK(!ValidName("["));
    CHECK(!ValidName("/"));
    CHECK(!ValidName(":"));
  }

  std::printf("group: a missing file is created, a second load returns it\n");
  {
    const fs::path dir = root / "made";
    const fs::path file = dir / "online" / "identity";  // its folder does not exist either
    IdentityError e = IdentityError::kMalformed;
    const Identity a = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(fs::is_regular_file(file));
    CHECK(!fs::exists(Tmp(file)));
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

    const fs::path file = fresh();  // the folder exists, but <file>.tmp is a directory: the write fails
    fs::create_directory(Tmp(file));
    e = IdentityError::kNone;
    const Identity id2 = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kCannotCreate);
    CHECK(id2 == Identity{});
    CHECK(!fs::exists(file));
  }

  std::printf("group: a good file loads exactly; its bytes are not rewritten\n");
  {
    const fs::path file = fresh();
    const std::string text = Join(GoodLines(), "\n");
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
    CHECK(id.name == "KASUMI");
    CHECK(id.seed == SeedA());
    CHECK(Get(file) == std::optional<std::string>(text));  // not rewritten with the clean name
    const fs::path file2 = fresh();
    Put(file2, std::string("v=1\nseed=") + kSeedAHex + "\nname=\nnumber=0\n");
    e = IdentityError::kMalformed;
    CHECK(LoadOrCreateIdentity(file2, &e).name == "PLAYER" && e == IdentityError::kNone);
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
      const bool no_tmp = !fs::exists(Tmp(file));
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
    CHECK(!fs::exists(Tmp(file)));
  }

  std::printf("group: SaveIdentity then load\n");
  {
    const fs::path file = fresh();
    const Identity want{SeedA(), "RYU", 0x630001u};
    CHECK(SaveIdentity(file, want));
    CHECK(Get(file) == std::optional<std::string>(std::string("v=1\nseed=") + kSeedAHex + "\nname=RYU\nnumber=6488065\n"));
    CHECK(!fs::exists(Tmp(file)));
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
    CHECK(!fs::exists(Tmp(file)));

    const std::string before = Get(file).value_or("");  // refused identities write nothing
    CHECK(!before.empty());
    CHECK(!SaveIdentity(file, Identity{SeedA(), "ryu", 1u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "", 1u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "ABCDEFGHIJKLMNOP", 1u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "RYU", 256u}));
    CHECK(!SaveIdentity(file, Identity{SeedA(), "RYU", 16777215u}));
    CHECK(Get(file) == std::optional<std::string>(before));
    CHECK(!fs::exists(Tmp(file)));
    CHECK(SaveIdentity(file, Identity{SeedA(), "RYU", 0u}));  // number 0 is allowed

    // The write goes through <file>.tmp: with that path taken by a directory the save fails and the file is unchanged
    // (a save that wrote the file in place would succeed here).
    fs::create_directory(Tmp(file));
    const std::string kept = Get(file).value_or("");
    CHECK(!SaveIdentity(file, want));
    CHECK(Get(file) == std::optional<std::string>(kept));
    CHECK(fs::is_directory(Tmp(file)) && fs::is_empty(Tmp(file), ec));
    fs::remove(Tmp(file), ec);

    const fs::path dirfile = fresh();  // the target is a directory: refused, no temp left
    fs::create_directory(dirfile);
    CHECK(!SaveIdentity(dirfile, want));
    CHECK(fs::is_directory(dirfile));
    CHECK(!fs::exists(Tmp(dirfile)));
  }

  std::printf("group: a leftover temp file is ignored\n");
  {
    const fs::path file = fresh();
    const std::string text = Join(GoodLines(), "\n");
    Put(file, text);
    const std::string junk = "v=1\nseed=zz\n";
    Put(Tmp(file), junk);
    IdentityError e = IdentityError::kMalformed;
    const Identity id = LoadOrCreateIdentity(file, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(id.seed == SeedA() && id.name == "KASUMI" && id.number == 66051u);
    CHECK(Get(file) == std::optional<std::string>(text));

    const fs::path lone = fresh();  // only a (good-looking) temp file: not recovered, a new identity is made
    const std::string tmp_text = std::string("v=1\nseed=") + kSeedAHex + "\nname=KASUMI\nnumber=66051\n";
    Put(Tmp(lone), tmp_text);
    e = IdentityError::kMalformed;
    const Identity made = LoadOrCreateIdentity(lone, &e);
    CHECK(e == IdentityError::kNone);
    CHECK(made.seed != SeedA());
    CHECK(made.number == 0u);
    CHECK(IsPlayerDigits(made.name));
    CHECK(fs::is_regular_file(lone));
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
