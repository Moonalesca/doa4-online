// The DOA3 one-pick import's swap at start. See doa4_doa3_import_swap.h.

#include "doa4_doa3_import_swap.h"

#include <system_error>

#include "doa4_utf8.h"

namespace doa4::doa3_import {

namespace fs = std::filesystem;

namespace {

bool LExists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}

}  // namespace

std::string CompleteSwapAtStart(const fs::path& user_data, std::function<void(const std::string&)> log) {
  return doa3_import::CompleteSwapAtStart(user_data, std::move(log), SwapSeams{});
}

std::string CompleteSwapAtStart(const fs::path& user_data, std::function<void(const std::string&)> log,
                                const SwapSeams& seams) {
  const auto say = [&](const std::string& line) {
    try {
      if (log) log(line);
    } catch (...) {  // the caller's callback must not leave a swap half done
    }
  };
  const RenameFn rename = seams.rename ? seams.rename : RenameFn(doa2u_import::RenameNoReplace);
  const fs::path work = user_data / "costumes_work";
  const fs::path costumes = user_data / "costumes";
  const fs::path old = user_data / "costumes_old";
  const fs::path N = work / "doa3.new";
  const fs::path M = work / "doa3.ready";
  const fs::path C = costumes / "doa3";

  std::error_code ec;
  if (LExists(N) && !fs::is_directory(N, ec)) {
    return Utf8(N) + " is not a folder; the DOA3 costumes were not put in place (move it away and start again)";
  }
  if (LExists(C) && !fs::is_directory(C, ec)) {
    return Utf8(C) + " is not a folder; the DOA3 costumes were not put in place (move it away and start again)";
  }
  if (LExists(M) && fs::is_directory(M, ec)) {
    return Utf8(M) + " is a folder, not the marker file; the DOA3 costumes were not put in place (move it away and "
                     "start again)";
  }
  const bool n = fs::is_directory(N, ec);
  const bool m = LExists(M);
  const bool c = fs::is_directory(C, ec);

  if (!n) {
    if (!m) return std::string();
    std::error_code rm;
    if (!fs::remove(M, rm) || rm) {
      return Utf8(M) + " could not be removed (" + (rm ? rm.message() : std::string("it was not removed")) +
             "); it is left from an earlier DOA3 import and changes nothing";
    }
    say(Utf8(M) + " removed (no finished import beside it)");
    return std::string();
  }
  if (!m || !doa2u_import::MarkerMatches(M, N)) {
    say(Utf8(N) + " left alone: " + (m ? "its marker " + Utf8(M) + " does not match it" : "it has no marker") +
        " (an unfinished import; the next DOA3 import moves it to costumes_old)");
    return std::string();
  }

  for (const fs::path& dir : {costumes, old}) {
    std::error_code mk;
    fs::create_directories(dir, mk);
    if (!fs::is_directory(dir, mk)) {
      return Utf8(dir) + " could not be made; the DOA3 costumes were not put in place";
    }
  }
  fs::path archive;
  if (c) {
    archive = doa2u_import::FreeName(old, "doa3-" + (seams.stamp ? seams.stamp() : doa2u_import::LocalStamp()));
    std::string why;
    if (!rename(C, archive, &why)) {
      return Utf8(C) + " could not be moved to " + Utf8(archive) + " (" + why +
             "); the DOA3 costumes were not put in place and the previous ones stay in use. Close every program "
             "that shows files in that folder and start the game again";
    }
    say(Utf8(C) + " moved to " + Utf8(archive) + " (the previous DOA3 library)");
  }
  std::string why;
  if (!rename(N, C, &why)) {
    std::string text = Utf8(N) + " could not be renamed to " + Utf8(C) + " (" + why + ")";
    if (c) {
      std::string back_why;
      if (rename(archive, C, &back_why)) {
        say(Utf8(archive) + " moved back to " + Utf8(C));
        text += "; the previous DOA3 costumes stay in use";
      } else {
        text += "; and the previous DOA3 library could not be moved back (" + back_why + "): it is now in " +
                Utf8(archive);
      }
    }
    return text + ". The game tries again at its next start";
  }
  say(Utf8(N) + " renamed to " + Utf8(C));
  std::error_code rm;
  if (!fs::remove(M, rm) || rm) {
    return Utf8(M) + " could not be removed (" + (rm ? rm.message() : std::string("it was not removed")) +
           "); the new DOA3 costumes are in place, and the game removes the marker at its next start";
  }
  say(Utf8(M) + " removed");
  return std::string();
}

}  // namespace doa4::doa3_import
