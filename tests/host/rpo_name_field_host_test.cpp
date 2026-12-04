// Host test for the player name field's pure part (src/retail/rpo_live.h: PendingName, SetPendingName, NameFieldShown,
// NameSetText; real online plan Task 17, rulings R169-R173). Built and run by run_rpo_name_field_test.bat (the same
// sources as run_rpo_live_start_test.bat). The tab's drawing (src/doa4_online_tab.cpp) is built by no runner: it is
// verified by plan Task 22 Step 5's list (the Online tab item).
//
// Oracle: the plan's Task 17 Step 1 and the brief's items 1-5 (R169-R173), with the gamertag rule of the server limits
// plan Task 10 (rulings SL-T10a..h): SetPendingName first refuses with TypedName on the bytes as typed (kInvalid,
// nothing touched; case kept, no upper-casing, no SanitiseName: "ab  cd" and " Dw" are kInvalid, "Dw Test 1" is saved
// as typed), then a start that is neither kOnline nor kOffline gives kCannotSave (nothing touched), then the file is
// READ (never created: a missing file is kCannotSave) and saved with only the name changed (seed and number kept); a
// failed save is kCannotSave with PendingName unchanged. Name() (the running session's name) never changes.
// PendingName is memory only.
//
// The "file unchanged" fixtures start from bytes the writer never writes (CR LF and a trailing empty line, #0817), so a
// save of the same identity would still change them. Starts: an online start against the fake server (127.0.0.1:0; the
// carrier takes port 0 through SetCarrierPortForTest) and the empty built-in host's offline start (no connection).
// Every case has its own user folder under %TEMP%\doa4_rpo_name_field_test_<pid>\, removed at the end.

#include "rpo_fake_server.h"

#include "../../src/retail/rpo_identity.h"
#include "../../src/retail/rpo_costume_gate.h"  // Task 21 (R256): a made-up captured table before the starts
#include "../../src/retail/rpo_live.h"

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

#include <process.h>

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

namespace fs = std::filesystem;
namespace live = doa4::rpo::live;
using doa4::rp::Switch;
using doa4::rpo::Identity;
using doa4::rpo::IdentityError;
using live::NameSet;
using live::Start;
using Env = std::map<std::string, std::string>;

static Switch Parsed(const Env& env) {
  return doa4::rp::Parse([&env](const char* name) -> std::string {
    const auto it = env.find(name);
    return it == env.end() ? std::string() : it->second;
  });
}

static std::string Hex(const doa4::rpo::crypto::Key32& k) {
  static const char kHex[] = "0123456789abcdef";
  std::string s;
  for (uint8_t b : k) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  return s;
}

// std::nullopt for a missing or unopenable file (a missing file must not read as empty bytes).
static std::optional<std::string> ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  if (!in.is_open()) return std::nullopt;
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

static void WriteAll(const fs::path& p, const std::string& bytes) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out << bytes;
}

static void Mkdirs(const fs::path& p) {
  std::error_code ec;
  fs::create_directories(p, ec);
}

static bool Exists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}

// <ud>/online/identity, derived here (rpo_live.h IdentityFile), never through the code under test.
static fs::path Idf(const fs::path& ud) { return ud / "online" / "identity"; }

// Temp files beside the identity file (<name>.<anything>.tmp): a failed or refused save leaves none.
static size_t Temps(const fs::path& file) {
  size_t n = 0;
  std::error_code e;
  const std::string stem = file.filename().string() + ".";
  for (fs::directory_iterator it(file.parent_path(), e), end; !e && it != end; it.increment(e)) {
    const std::string s = it->path().filename().string();
    if (s.size() > stem.size() + 3 && s.compare(0, stem.size(), stem) == 0 && s.compare(s.size() - 4, 4, ".tmp") == 0) {
      ++n;
    }
  }
  return n;
}

// The seed 10 11 12 ... 2f, and a good identity file in a form the writer never writes (CR LF, an empty last line).
static doa4::rpo::crypto::Key32 SeedA() {
  doa4::rpo::crypto::Key32 k{};
  for (size_t i = 0; i < k.size(); ++i) k[i] = uint8_t(0x10 + i);
  return k;
}
static std::string GoodCrlf(const std::string& name) {
  return "v=1\r\nseed=" + Hex(SeedA()) + "\r\nname=" + name + "\r\nnumber=66051\r\n\r\n";
}

static std::optional<Identity> Read(const fs::path& file) {
  IdentityError e = IdentityError::kNone;
  return doa4::rpo::ReadIdentity(file, &e);
}

static doa4::rpo::Log NoLog() {
  return [](const std::string&) {};
}

static Switch OfflineSwitch() { return Parsed({{"DOA4_RP", "online"}}); }  // the empty built-in host: offline at once

// ---- the values before any start or reset (the production initialisers, #0850) and row d's first half ----
static void InitialValues() {
  CHECK(!live::Started().has_value());
  CHECK(live::PendingName().empty());
  CHECK(!live::NameFieldShown(live::Started()));
  CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);  // d: no start yet
  CHECK(live::PendingName().empty());
  // the name is judged before the start (step 1 before step 2): a refused name is kInvalid even with no start
  CHECK(live::SetPendingName(" Dw") == NameSet::kInvalid);
  CHECK(live::PendingName().empty());
}

// ---- rows i and j: the pure decisions ----
static void Pure() {
  // i
  CHECK(!live::NameFieldShown(std::nullopt));
  CHECK(!live::NameFieldShown(Start::kRefusedToStart));
  CHECK(live::NameFieldShown(Start::kOnline));
  CHECK(live::NameFieldShown(Start::kOffline));
  // j: byte for byte
  CHECK(live::NameSetText(NameSet::kSaved) == "Name saved.");
  CHECK(live::NameSetText(NameSet::kInvalid) ==
        "Use 1 to 15 letters, numbers and single spaces, starting with a letter.");
  CHECK(live::NameSetText(NameSet::kCannotSave) ==
        "The name could not be saved: the identity file cannot be written.");
}

// ---- row a: an online start; the save changes the file's name only ----
static void OnlineStart(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  const fs::path ud = root / "a";
  const fs::path idf = Idf(ud);
  FakeServer::Options o;
  o.number = 0x010203;
  FakeServer fake(o);
  CHECK(fake.Start());
  const live::StartReport r = live::AtPostSetup(Parsed({{"DOA4_RP", "online"},
                                                         {"DOA4_RPO_SERVER", "127.0.0.1:" + std::to_string(fake.port())},
                                                         {"DOA4_RPO_KEY", Hex(fake.server_public())}}),
                                                  ud, NoLog());
  CHECK(r.start == Start::kOnline && live::Online());
  CHECK(live::NameFieldShown(live::Started()));
  const std::optional<Identity> before = Read(idf);
  CHECK(before && before->number == 0x010203u && !before->name.empty());  // the start saved the WELCOME's number
  const std::string x = live::Name();
  CHECK(before && x == before->name);
  CHECK(live::PendingName() == x);  // the start's name until a save
  CHECK(live::SetPendingName("kasumi") == NameSet::kSaved);
  const std::optional<Identity> after = Read(idf);
  CHECK(after && after->name == "kasumi");  // case kept
  {
    const std::optional<std::string> raw = ReadAll(idf);  // byte for byte, not through the (sanitising) reader
    CHECK(raw && raw->find("\nname=kasumi\n") != std::string::npos);
  }
  CHECK(before && after && after->seed == before->seed && after->number == before->number);
  CHECK(live::Name() == x);  // the running session keeps its name
  CHECK(live::PendingName() == "kasumi");
  CHECK(live::TabLine() == "DOA ONLINE: signed in as " + x);  // the tab line too (O12)
  CHECK(Temps(idf) == 0);
  live::ResetForTest();
  fake.Stop();
}

// ---- rows b, c, g, h, f: one offline start on a hand-written file ----
static void OfflineStart(const fs::path& root) {
  const fs::path ud = root / "b";
  const fs::path idf = Idf(ud);
  Mkdirs(ud / "online");
  const std::string start_bytes = GoodCrlf("RYU");
  WriteAll(idf, start_bytes);
  const live::StartReport r = live::AtPostSetup(OfflineSwitch(), ud, NoLog());
  CHECK(r.start == Start::kOffline);
  CHECK(live::NameFieldShown(live::Started()));
  CHECK(live::Name() == "RYU" && live::PendingName() == "RYU");
  CHECK(ReadAll(idf) == std::optional<std::string>(start_bytes));  // the offline start did not write it

  // b: refused by TypedName on the bytes as typed, before anything is touched (a SanitiseName before the check would
  // save "ab cd", "PLAYER", a cut 15, "kasumi", "KASMI", "Dw X" or "Dw"; ValidName in place of TypedName would save the
  // last two, "1dw" and "9LIVES", whose first byte is a digit)
  for (const std::string typed : {std::string("ab  cd"), std::string(""), std::string("ABCDEFGHIJKLMNOP"),
                                  std::string("abcdefghijklmnop"), std::string("kas-umi"), std::string("kasumi "),
                                  std::string("KAS\xC9MI"), std::string("Dw  X"), std::string(" Dw"),
                                  std::string("Dw "), std::string("1dw"), std::string("9LIVES")}) {
    CHECK(live::SetPendingName(typed) == NameSet::kInvalid);
    CHECK(ReadAll(idf) == std::optional<std::string>(start_bytes));
    CHECK(live::PendingName() == "RYU");
  }
  CHECK(Temps(idf) == 0);

  // c: a read-only identity file (Windows: the rename does not replace it): kCannotSave, the old file intact
  {
    std::error_code ec;
    fs::permissions(idf, fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write,
                    fs::perm_options::remove, ec);
    CHECK(!ec);
    CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);
    CHECK(ReadAll(idf) == std::optional<std::string>(start_bytes));
    CHECK(live::PendingName() == "RYU");
    CHECK(live::Name() == "RYU");
    CHECK(Temps(idf) == 0);
    fs::permissions(idf, fs::perms::owner_write, fs::perm_options::add, ec);
    CHECK(!ec);
  }

  // g: mixed case and digits, saved as typed; 15 characters
  CHECK(live::SetPendingName("Kasumi9") == NameSet::kSaved);
  {
    const std::optional<Identity> id = Read(idf);
    CHECK(id && id->name == "Kasumi9" && id->seed == SeedA() && id->number == 66051u);
    CHECK(live::PendingName() == "Kasumi9");
  }
  CHECK(live::SetPendingName("abcdefghijklmn5") == NameSet::kSaved);
  {
    const std::optional<Identity> id = Read(idf);
    CHECK(id && id->name == "abcdefghijklmn5" && id->seed == SeedA() && id->number == 66051u);
    CHECK(live::PendingName() == "abcdefghijklmn5");
  }

  // h: two saves in a row: PendingName follows the second, Name() is still the start's
  CHECK(live::SetPendingName("ayane") == NameSet::kSaved);
  CHECK(live::PendingName() == "ayane");  // lower case kept
  CHECK(live::SetPendingName("HAYATE") == NameSet::kSaved);
  CHECK(live::PendingName() == "HAYATE");
  CHECK(live::Name() == "RYU");
  {
    const std::optional<Identity> id = Read(idf);
    CHECK(id && id->name == "HAYATE" && id->seed == SeedA() && id->number == 66051u);
  }
  CHECK(Temps(idf) == 0);

  // the gamertag rule (server limits plan Task 10): single spaces inside, case kept; the file holds the typed bytes
  CHECK(live::SetPendingName("Dw Test 1") == NameSet::kSaved);
  {
    const std::optional<Identity> id = Read(idf);
    CHECK(id && id->name == "Dw Test 1" && id->seed == SeedA() && id->number == 66051u);
    const std::optional<std::string> raw = ReadAll(idf);  // byte for byte, not through the (sanitising) reader
    CHECK(raw && raw->find("\nname=Dw Test 1\n") != std::string::npos);
    CHECK(live::PendingName() == "Dw Test 1");
  }
  CHECK(live::SetPendingName("dwreck") == NameSet::kSaved);
  {
    const std::optional<Identity> id = Read(idf);
    CHECK(id && id->name == "dwreck" && id->seed == SeedA() && id->number == 66051u);
    const std::optional<std::string> raw = ReadAll(idf);
    CHECK(raw && raw->find("\nname=dwreck\n") != std::string::npos);
    CHECK(live::PendingName() == "dwreck");
  }

  // f: the file deleted after a good start: kCannotSave and NO file created (no new key); PendingName is memory
  {
    std::error_code ec;
    fs::remove(idf, ec);
    CHECK(!ec && !Exists(idf));
    CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);
    CHECK(!Exists(idf));
    CHECK(Temps(idf) == 0);
    CHECK(live::PendingName() == "dwreck");  // the last saved name
    CHECK(live::Name() == "RYU");
  }
  live::ResetForTest();
}

// ---- row e: a refused start (a malformed file), then the same file repaired while the process runs ----
static void RefusedStart(const fs::path& root) {
  const fs::path ud = root / "e";
  const fs::path idf = Idf(ud);
  Mkdirs(ud / "online");
  const std::string junk = "v=1\r\nseed=zz\r\n# not an identity\r\n";
  WriteAll(idf, junk);
  const live::StartReport r = live::AtPostSetup(OfflineSwitch(), ud, NoLog());
  CHECK(r.start == Start::kRefusedToStart);
  CHECK(!live::NameFieldShown(live::Started()));
  CHECK(live::PendingName().empty());
  CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);
  CHECK(ReadAll(idf) == std::optional<std::string>(junk));
  CHECK(live::PendingName().empty());
  // the file made readable after the refusal: still kCannotSave, the start decides (design :425), never the file
  const std::string fixed = GoodCrlf("RYU");
  WriteAll(idf, fixed);
  CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);
  CHECK(ReadAll(idf) == std::optional<std::string>(fixed));
  CHECK(live::PendingName().empty());
  CHECK(Temps(idf) == 0);
  live::ResetForTest();
}

// ---- row d's second half: after ResetForTest no start is known; the old folder is not made again ----
static void AfterReset(const fs::path& root) {
  const fs::path ud = root / "d";
  Mkdirs(ud / "online");
  WriteAll(Idf(ud), GoodCrlf("RYU"));
  CHECK(live::AtPostSetup(OfflineSwitch(), ud, NoLog()).start == Start::kOffline);
  live::ResetForTest();
  CHECK(!live::Started().has_value() && live::PendingName().empty());
  std::error_code ec;
  fs::remove_all(ud, ec);
  CHECK(!ec && !Exists(ud));
  CHECK(live::SetPendingName("KASUMI") == NameSet::kCannotSave);
  CHECK(!Exists(ud));  // no file and no folder created
  CHECK(live::PendingName().empty());
}

int main() {
  InitialValues();  // first, before any reset (#0850)
  {  // Task 21 (R256): AtPostSetup refuses an online start without a captured costume table; a made-up one (6 each)
    std::array<uint8_t, 25> table{};
    table.fill(6);
    doa4::rpo::gate::SetRetailMax(doa4::rpo::gate::CaptureRetailMax(table));
  }
  live::SetCarrierPortForTest(0);  // the online start's carrier takes any free port, never 7240
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / ("doa4_rpo_name_field_test_" + std::to_string(_getpid()));
  fs::remove_all(root, ec);
  fs::create_directories(root, ec);
  Pure();
  OnlineStart(root);
  OfflineStart(root);
  RefusedStart(root);
  AfterReset(root);
  live::ResetForTest();
  fs::remove_all(root, ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
