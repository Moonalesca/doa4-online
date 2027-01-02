// Host test for src/doa4_import_notice (start-up outdated imported costumes/stages notice): start-up gating,
// outdated evaluation, display text formatting, doax2_accessories manifest converter reading, and the
// DOA4_TEST_IMPORT_NOTICE override parser. Built and run by run_import_notice_test.bat.

#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>

#include "../../src/doa4_import_notice.h"

namespace fs = std::filesystem;
namespace in = doa4::import_notice;

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)
#define CHECK_EQ(a, b)                                                                                    \
  do {                                                                                                    \
    ++g_checks;                                                                                           \
    const std::string va_ = (a), vb_ = (b);                                                               \
    if (va_ != vb_) {                                                                                     \
      std::printf("FAIL %s:%d: %s\n   got:  [%s]\n   want: [%s]\n", __FILE__, __LINE__, #a, va_.c_str(), \
                  vb_.c_str());                                                                           \
      ++g_failures;                                                                                       \
    }                                                                                                     \
  } while (0)

static void WriteBytes(const fs::path& p, const std::string& b) {
  std::error_code ec;
  fs::create_directories(p.parent_path(), ec);
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(b.data(), std::streamsize(b.size()));
}

static void TestEnabledAtStart() {
  CHECK(in::EnabledAtStart(/*enabled=*/true, /*session_relaunch=*/false, /*lobby=*/true, /*vanilla=*/false));
  CHECK(!in::EnabledAtStart(false, false, true, false));  // cvar off
  CHECK(!in::EnabledAtStart(true, true, true, false));    // session relaunch
  CHECK(!in::EnabledAtStart(true, false, false, false));  // match / replay process
  CHECK(!in::EnabledAtStart(true, false, true, true));    // vanilla mode
}

static void TestDisplayText() {
  CHECK_EQ(in::DisplayText(in::Outdated{}), "");
  CHECK_EQ(in::DisplayText({.doax2_suits = true}), "Re-import available: DOAX2 swimsuits");
  // When both swimsuits and accessories are outdated, swimsuits alone is shown (re-importing updates both).
  CHECK_EQ(in::DisplayText({.doax2_suits = true, .doax2_accessories = true}), "Re-import available: DOAX2 swimsuits");
  // Only accessories outdated (suits current or absent): shows DOAX2 accessories.
  CHECK_EQ(in::DisplayText({.doax2_accessories = true}), "Re-import available: DOAX2 accessories");
  CHECK_EQ(in::DisplayText({.doa2u_costumes = true}), "Re-import available: DOA2U costumes");
  CHECK_EQ(in::DisplayText({.doa2u_stages = true}), "Re-import available: DOA2U stages");
  CHECK_EQ(in::DisplayText({.doa2u_costumes = true, .doa2u_stages = true}),
           "Re-import available: DOA2U costumes & stages");
  CHECK_EQ(in::DisplayText({.doa3_costumes = true}), "Re-import available: DOA3 costumes");
  // Multi-source combinations in canonical order, with NO "(Esc -> Extras)" suffix.
  CHECK_EQ(in::DisplayText({.doax2_suits = true, .doa2u_stages = true}),
           "Re-import available: DOAX2 swimsuits, DOA2U stages");
  CHECK_EQ(in::DisplayText({.doax2_accessories = true, .doa2u_costumes = true, .doa3_costumes = true}),
           "Re-import available: DOAX2 accessories, DOA2U costumes, DOA3 costumes");
  CHECK_EQ(in::DisplayText({.doax2_suits = true,
                            .doax2_accessories = true,
                            .doa2u_costumes = true,
                            .doa2u_stages = true,
                            .doa3_costumes = true}),
           "Re-import available: DOAX2 swimsuits, DOA2U costumes & stages, DOA3 costumes");
  // Confirm no mention of Esc -> Extras anywhere.
  const std::string all = in::DisplayText({.doax2_suits = true,
                                           .doa2u_costumes = true,
                                           .doa2u_stages = true,
                                           .doa3_costumes = true});
  CHECK(all.find("Esc") == std::string::npos);
  CHECK(all.find("Extras") == std::string::npos);
}

static void TestEvaluate() {
  // Nothing installed / all current -> nothing outdated.
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    CHECK(!in::Evaluate(x).Any());
  }
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4h";
    x.accessories_converter = "proto-4h";
    CHECK(!in::Evaluate(x).Any());
  }
  // Older DOAX2 swimsuits converter triggers doax2_suits.
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4g";
    const in::Outdated o = in::Evaluate(x);
    CHECK(o.doax2_suits && !o.doax2_accessories && !o.doa2u_costumes && !o.doa2u_stages && !o.doa3_costumes);
  }
  // Suits current, accessories missing -> NOT outdated (no nag for missing accessories).
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4h";
    x.accessories_converter = "";
    CHECK(!in::Evaluate(x).Any());
  }
  // Suits current, existing accessories have older converter -> doax2_accessories flagged.
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4h";
    x.accessories_converter = "proto-4g";
    const in::Outdated o = in::Evaluate(x);
    CHECK(!o.doax2_suits && o.doax2_accessories);
  }
  // Finished DOAX2 import waiting for restart suppresses both suits and accessories notices.
  {
    in::Inputs x;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4g";
    x.accessories_converter = "proto-4g";
    x.suits_waiting = true;
    CHECK(!in::Evaluate(x).Any());
  }
  // Empty expected converter never false-triggers DOAX2.
  {
    in::Inputs x;
    x.expected_doax2_converter = "";
    x.suits_converter = "proto-4g";
    x.accessories_converter = "proto-4g";
    CHECK(!in::Evaluate(x).Any());
  }
  // Platform gate: check_doax2=false suppresses DOAX2; check_doa2u_and_doa3=false suppresses DOA2U/DOA3 (macOS).
  {
    in::Inputs x;
    x.check_doax2 = false;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4g";
    x.accessories_converter = "proto-4g";
    x.check_doa2u_and_doa3 = true;
    x.doa2u_costumes_outdated = true;
    x.doa2u_stages_outdated = true;
    x.doa3_costumes_outdated = true;
    const in::Outdated o = in::Evaluate(x);
    CHECK(!o.doax2_suits && !o.doax2_accessories && o.doa2u_costumes && o.doa2u_stages && o.doa3_costumes);
  }
  {
    in::Inputs x;
    x.check_doax2 = true;
    x.expected_doax2_converter = "proto-4h";
    x.suits_converter = "proto-4g";
    x.check_doa2u_and_doa3 = false;
    x.doa2u_costumes_outdated = true;
    x.doa2u_stages_outdated = true;
    x.doa3_costumes_outdated = true;
    const in::Outdated o = in::Evaluate(x);
    CHECK(o.doax2_suits && !o.doa2u_costumes && !o.doa2u_stages && !o.doa3_costumes);
  }
}

static void TestReadAccessoriesConverter(const fs::path& root) {
  // Empty user_data path or missing folder / manifest -> empty string.
  CHECK_EQ(in::ReadAccessoriesConverter(fs::path{}), "");
  CHECK_EQ(in::ReadAccessoriesConverter(root / "absent"), "");

  // Valid manifest with UTF-8 BOM, CRLF, blank lines, and '#' comments.
  const fs::path good = root / "good";
  WriteBytes(good / "doax2_accessories" / "manifest.txt",
             "\xEF\xBB\xBF# comment\r\n\r\n  doax2-accessories   1  \r\n# another\r\nconverter proto-4g\r\n"
             "acc head 1 1 0 0 head_001.bin 123 0123456789abcdef0123456789abcdef01234567\r\n");
  CHECK_EQ(in::ReadAccessoriesConverter(good), "proto-4g");

  // Wrong header -> empty string.
  const fs::path bad_hdr = root / "bad_hdr";
  WriteBytes(bad_hdr / "doax2_accessories" / "manifest.txt",
             "doax2-suits 1\nconverter proto-4g\n");
  CHECK_EQ(in::ReadAccessoriesConverter(bad_hdr), "");

  // Invalid converter characters (spaces / slash / over 32 chars) -> empty string.
  const fs::path bad_word = root / "bad_word";
  WriteBytes(bad_word / "doax2_accessories" / "manifest.txt",
             "doax2-accessories 1\nconverter proto/4g\n");
  CHECK_EQ(in::ReadAccessoriesConverter(bad_word), "");

  const fs::path extra_tok = root / "extra_tok";
  WriteBytes(extra_tok / "doax2_accessories" / "manifest.txt",
             "doax2-accessories 1\nconverter proto-4g extra\n");
  CHECK_EQ(in::ReadAccessoriesConverter(extra_tok), "");

  const fs::path too_long = root / "too_long";
  WriteBytes(too_long / "doax2_accessories" / "manifest.txt",
             "doax2-accessories 1\nconverter aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n");
  CHECK_EQ(in::ReadAccessoriesConverter(too_long), "");

  // Missing converter line -> empty string.
  const fs::path no_conv = root / "no_conv";
  WriteBytes(no_conv / "doax2_accessories" / "manifest.txt",
             "doax2-accessories 1\nacc head 1 1 0 0 head_001.bin 1 0123456789abcdef0123456789abcdef01234567\n");
  CHECK_EQ(in::ReadAccessoriesConverter(no_conv), "");

  // Directory where manifest.txt should be -> empty string (no throw).
  const fs::path is_dir = root / "is_dir";
  std::error_code ec;
  fs::create_directories(is_dir / "doax2_accessories" / "manifest.txt", ec);
  CHECK_EQ(in::ReadAccessoriesConverter(is_dir), "");

  // Converter line straddling the 4096-byte read cap without LF -> empty string (never a truncated word like "proto-4").
  const fs::path torn = root / "torn";
  std::string big = "doax2-accessories 1\n";
  while (big.size() < 4080) big += "# padding comment line to push converter past 4096 bytes\n";
  big.resize(4080, 'x');
  big += "\nconverter proto-4h\n";
  WriteBytes(torn / "doax2_accessories" / "manifest.txt", big);
  CHECK_EQ(in::ReadAccessoriesConverter(torn), "");
}

static void TestParseTestOverride() {
  CHECK(!in::ParseTestOverride("").has_value());
  CHECK(!in::ParseTestOverride("   ").has_value());
  CHECK(!in::ParseTestOverride("bogus").has_value());
  CHECK(!in::ParseTestOverride("doax2,bogus").has_value());
  CHECK(!in::ParseTestOverride("none,doax2").has_value());
  CHECK(!in::ParseTestOverride("doax2,").has_value());
  CHECK(!in::ParseTestOverride(",doax2").has_value());

  {
    const auto o = in::ParseTestOverride("none");
    CHECK(o.has_value() && !o->Any());
  }
  {
    const auto o = in::ParseTestOverride("all");
    CHECK(o.has_value() && o->doax2_suits && o->doa2u_costumes && o->doa2u_stages && o->doa3_costumes);
  }
  {
    const auto o = in::ParseTestOverride(" doax2 , doa2u_stages ");
    CHECK(o.has_value() && o->doax2_suits && !o->doax2_accessories && !o->doa2u_costumes && o->doa2u_stages &&
          !o->doa3_costumes);
    CHECK_EQ(in::DisplayText(*o), "Re-import available: DOAX2 swimsuits, DOA2U stages");
  }
  {
    const auto o = in::ParseTestOverride("doax2_acc,doa2u_costumes,doa3");
    CHECK(o.has_value() && !o->doax2_suits && o->doax2_accessories && o->doa2u_costumes && !o->doa2u_stages &&
          o->doa3_costumes);
  }
  {
    const auto o = in::ParseTestOverride("doax2_suits,doax2_accessories,doa3_costumes");
    CHECK(o.has_value() && o->doax2_suits && o->doax2_accessories && !o->doa2u_costumes && !o->doa2u_stages &&
          o->doa3_costumes);
  }
}

int main() {
#if defined(_WIN32)
  const unsigned long pid = static_cast<unsigned long>(GetCurrentProcessId());
#else
  const unsigned long pid = static_cast<unsigned long>(getpid());
#endif
  const fs::path root = fs::temp_directory_path() / ("doa4_import_notice_" + std::to_string(pid));
  std::error_code ec;
  fs::remove_all(root, ec);
  fs::create_directories(root, ec);

  TestEnabledAtStart();
  TestDisplayText();
  TestEvaluate();
  TestReadAccessoriesConverter(root);
  TestParseTestOverride();

  fs::remove_all(root, ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
