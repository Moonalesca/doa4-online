// Water reflections on Kyoto in Bloom and the dinosaur stage for imported models (DOA2U outfits, library costumes).
//
// Every retail costume's .cat lists two groups of copy objects after its main group: 0x02 (the low-detail copies the
// stage water reflects) and 0x04 (the shadow copies). A converted DOA2U outfit lists only a 0x04 group, and its copies
// are textured 32-byte objects, the kind a retail 0x02 group lists. Its copies also break the decl flag every retail
// costume keeps (slim::RetailDeclFlags: word 8 of a copy's decl head is the flag of the main objects of its code);
// that flag is left alone on them (see below).
// The likely reason that, with such a costume in the fight, neither fighter's reflection shows on those two stages
// (issue #24 comments; not yet confirmed in the game).
//
// Plan reads a model the way the game does and works out, without changing the files on disk:
//   - the .cat to serve: when the model has a 0x04 group, no 0x02 group, and every decl of every 0x04 copy has a texture
//     coordinate element, a 0x02 group listing the same copies is added (the type-2 map is rewritten at the end of the
//     file and the directory's type-2 entries point there; nothing else moves);
//   - the .tpr words to change in place: word 8 of every copy's decl head set from the main objects of its code, and
//     word 6 set to 0 on a copy that only the 0x04 group lists (as RetailDeclFlags does). Sizes never change. Never
//     for a model whose shadow copies are textured (DOA2U's kind): there word 8 broke the shadow (doa4_model_copies.cpp).
// A DOA2U package is matched to its model by the model's SHA-256 (doa2u_runtime binding()); the app gives the runtime
// the edits (doa2u::AddServedEdits) so it still knows the model.
#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "doa4_afs_overlay.h"

namespace doa4::library {
struct Loaded;
}

namespace doa4::model_copies {

struct ByteEdit {
  uint64_t offset = 0;
  std::vector<uint8_t> was, now;  // the same length
};

struct Fix {
  std::vector<ByteEdit> tpr;  // in-place edits, in offset order, never overlapping
  std::vector<uint8_t> cat;   // the .cat to serve; empty when it is served unchanged
  int copies_flagged = 0;     // copy objects whose decl words changed
  bool reflection_added = false;
  bool Empty() const { return tpr.empty() && cat.empty(); }
};

// Never throws. false and *why when the model cannot be read (then nothing changes); true otherwise, with an empty Fix
// when the model already keeps the retail layout.
bool Plan(const afs::Source& tpr, const afs::Source& cat, Fix* out, std::string* why);

// A Source that serves `base` with `edits` applied (the size is base's).
class EditedSource final : public afs::Source {
 public:
  EditedSource(std::shared_ptr<const afs::Source> base, std::vector<ByteEdit> edits)
      : base_(std::move(base)), edits_(std::move(edits)) {}
  uint64_t size() const override { return base_->size(); }
  bool Read(uint64_t offset, void* dst, size_t n) const override;

 private:
  std::shared_ptr<const afs::Source> base_;
  std::vector<ByteEdit> edits_;
};

// What FixLoaded did, for the log and for the DOA2U runtime.
struct Summary {
  int models = 0, reflections_added = 0, flags_fixed = 0;
  std::vector<std::string> refused;  // "<label>: <why>"
  // Per served .tpr with edits: its size and the original bytes at each edited offset.
  std::vector<std::pair<uint64_t, std::vector<std::pair<uint64_t, std::vector<uint8_t>>>>> edited_models;
};
// Plans every library model pair (format 1 costumes' body and own-head part pairs, format 2 outfits' body and part
// pairs; a source named by several entries is planned once) and swaps the held sources for the served ones.
Summary FixLoaded(library::Loaded* loaded);

}  // namespace doa4::model_copies
