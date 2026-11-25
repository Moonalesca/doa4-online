#include "doa4_library_layout.h"

#include <algorithm>
#include <array>
#include <map>
#include <utility>

#include "doa4_file_rows.h"

namespace doa4::library {

namespace {

constexpr uint16_t kNone = 0xFFFF;

// "<source>/<label>", or "<label>" when the source is empty (the shape of Loaded::skipped).
std::string Name(const Costume& c) { return c.source.empty() ? c.label : c.source + "/" + c.label; }

bool AllZero(const std::array<uint8_t, 20>& id) {
  return std::all_of(id.begin(), id.end(), [](uint8_t b) { return b == 0; });
}

// D5: a colour slot is the costume with one file (no body cat).
bool IsColourSlot(const Costume& c) { return !c.body_cat; }

}  // namespace

std::vector<uint8_t> Layout::SecondTable(uint8_t archive, uint32_t first_entry) const {
  const uint64_t rows = 4 * uint64_t(list.size());
  if (rows == 0 || uint64_t(first_entry) + rows > 65536) return {};
  std::vector<uint8_t> out;
  out.reserve(size_t(rows) * 4);
  for (uint64_t i = 0; i < rows; ++i) {
    const std::vector<uint8_t> row = file_rows::RowBytes(archive, uint16_t(first_entry + i));
    out.insert(out.end(), row.begin(), row.end());
  }
  return out;
}

std::vector<afs::Appended> Layout::AppendedEntries(const std::vector<Checked>& held) const {
  std::vector<afs::Appended> out(4 * list.size());
  for (size_t k = 0; k < list.size(); ++k) {
    const Entry& e = list[k];
    if (!e.held) continue;
    const auto match = std::find_if(held.begin(), held.end(),
                                    [&](const Checked& c) { return c.costume.identity == e.costume.identity; });
    if (match == held.end()) continue;  // a placeholder; MarkEmptySlots marks it
    out[4 * k + 0].data = match->body_tpr;
    if (IsColourSlot(e.costume)) continue;
    out[4 * k + 1].data = match->body_cat;
    if (e.costume.head != kOwnHead) continue;
    out[4 * k + 2].data = match->part_tpr;
    out[4 * k + 3].data = match->part_cat;
  }
  return out;
}

std::vector<costumes::Extra> Layout::TableRows(const std::function<std::vector<HeadPair>(uint32_t)>& heads) const {
  std::vector<costumes::Extra> out;
  out.reserve(list.size());
  for (size_t k = 0; k < list.size(); ++k) {
    const Entry& e = list[k];
    costumes::Extra x;
    x.character = e.costume.character;
    x.label = e.costume.label;
    x.body_tpr = uint16_t(FileNumber(k, 0));
    if (IsColourSlot(e.costume)) {
      x.body_cat = e.retail_cat;
      x.part_tpr = x.part_cat = kNone;
      x.replaces = e.replaces;
    } else {
      x.body_cat = uint16_t(FileNumber(k, 1));
      x.replaces = -1;
      if (e.costume.head == kOwnHead) {
        x.part_tpr = uint16_t(FileNumber(k, 2));
        x.part_cat = uint16_t(FileNumber(k, 3));
      } else {
        const std::vector<HeadPair> pairs = heads ? heads(e.costume.character) : std::vector<HeadPair>{};
        if (e.costume.head < pairs.size()) {
          x.part_tpr = pairs[e.costume.head].first;
          x.part_cat = pairs[e.costume.head].second;
        } else {  // an empty head list (index 0), or an index Load refuses
          x.part_tpr = x.part_cat = kNone;
        }
      }
    }
    out.push_back(std::move(x));
  }
  return out;
}

Layout Order(const std::vector<Entry>& builtin, const std::vector<Checked>& loaded) {
  std::vector<Entry> all;
  all.reserve(builtin.size() + loaded.size());
  all.insert(all.end(), builtin.begin(), builtin.end());
  for (const Checked& c : loaded) {
    Entry e;
    e.costume = c.costume;
    e.held = true;
    e.replaces = -1;
    e.retail_cat = kNone;
    all.push_back(std::move(e));
  }
  // D1: characters ascending; stable, so builtin stays before loaded and each keeps its own order inside a character.
  std::stable_sort(all.begin(), all.end(),
                   [](const Entry& a, const Entry& b) { return a.costume.character < b.costume.character; });

  Layout out;
  std::map<std::array<uint8_t, 20>, size_t> listed;  // identity -> its index in out.list
  for (Entry& e : all) {
    const std::string name = Name(e.costume);
    if (AllZero(e.costume.identity)) {
      out.refused.push_back(name + ": its identity could not be computed");
      continue;
    }
    if (const auto it = listed.find(e.costume.identity); it != listed.end()) {
      out.refused.push_back(name + ": the same costume as " + Name(out.list[it->second].costume));
      continue;
    }
    if (out.FileNumber(out.list.size(), 3) > 0xFFFE) {  // 65535 is "no file"
      out.refused.push_back(name + ": no file number left");
      continue;
    }
    listed.emplace(e.costume.identity, out.list.size());
    out.list.push_back(std::move(e));
  }
  return out;
}

}  // namespace doa4::library
