// Pure Max Ping policy, session record codec, pre-join probe planner, and ping-refusal copy.
// Standard library + rp_meet.h only so host tests stay SDK-free and platform-independent.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "rp_meet.h"

namespace doa4::rpo {

inline constexpr std::array<uint16_t, 5> kAllowedMaxPings = {0, 50, 100, 150, 200};
inline constexpr const char* kRecordKeyMaxPing = "rpo_max_ping";
inline constexpr const char* kRecordKeyAlpha152 = "rpo_alpha152";
inline constexpr const char* kRecordKeyDoa2uStages = "rpo_doa2u_stages";
inline constexpr const char* kRecordKeyDoa2uCompat = "rpo_doa2u_compat";
inline constexpr const char* kRecordKeyCrossplay = "rpo_crossplay";
inline constexpr const char* kDoa2uStagesRefusalText =
    "This lobby requires DOA2U stages. Import DOA2U stages in Extras to join.";

bool IsAllowedMaxPing(uint16_t ms);
uint16_t SanitizeMaxPing(int32_t raw);
uint16_t StepMaxPing(uint16_t cur, int delta);
std::string FormatMaxPingLabel(uint16_t ms);
std::string FormatAlpha152Label(bool enabled);
std::string FormatDoa2uStagesLabel(bool required, bool has_local_stages);
std::string FormatCrossplayLabel(bool enabled);

uint16_t ReadRecordMaxPing(const rp::meet::Record& rec);
void WriteRecordMaxPing(rp::meet::Record* rec, uint16_t ms);
bool ReadRecordAlpha152(const rp::meet::Record& rec);
void WriteRecordAlpha152(rp::meet::Record* rec, bool enabled);
bool ReadRecordDoa2uStages(const rp::meet::Record& rec);
void WriteRecordDoa2uStages(rp::meet::Record* rec, bool enabled);
// True unless rec["rpo_doa2u_compat"] == "0".
bool ReadRecordDoa2uCompat(const rp::meet::Record& rec);
bool ReadRecordCrossplay(const rp::meet::Record& rec);
void WriteRecordCrossplay(rp::meet::Record* rec, bool enabled);

struct PreJoinProbeResult {
  bool done = false;
  uint16_t rtt_ms = 0xFFFF;
  uint8_t path = 0;  // 0=none, 1=relay, 2=direct

  bool operator==(const PreJoinProbeResult&) const = default;
};

// Pure pre-join probe state machine: schedules up to 5 probes at 120 ms spacing
// (t = 0, 120, 240, 360, 480 ms), finishes early on >= 3 direct replies OR
// (>= 3 relay replies AND elapsed >= 360 ms AND not just one direct reply), hard timeout 1000 ms; selects direct
// lower-middle median if >= 2 direct replies (path = 2), else relay lower-middle median
// if >= 2 relay replies (path = 1), else {true, 0xFFFF, 0}.
//
// Timestamps use unsigned 32-bit difference (now_ms - start_ms_), matching Carrier::Impl::Now()
// and PathState; callers pass non-decreasing millisecond timestamps.
class PreJoinProbePlanner {
 public:
  static constexpr size_t kMaxProbes = 5;
  static constexpr uint32_t kProbeSpacingMs = 120;
  static constexpr uint32_t kMinRelayWindowMs = 360;
  static constexpr uint32_t kTimeoutMs = 1000;
  static constexpr size_t kEarlyFinishCount = 3;
  static constexpr size_t kMinQuorumCount = 2;
  static constexpr uint16_t kInvalidRttMs = 0xFFFF;
  static constexpr uint8_t kPathNone = 0;
  static constexpr uint8_t kPathRelay = 1;
  static constexpr uint8_t kPathDirect = 2;

  void Start(uint32_t now_ms);
  void Reset();

  bool active() const { return active_; }
  PreJoinProbeResult result() const { return result_; }
  size_t sent_count() const { return sent_count_; }
  size_t direct_count() const { return direct_rtts_.size(); }
  size_t relay_count() const { return relay_rtts_.size(); }

  std::optional<uint32_t> TakeDueProbe(uint32_t now_ms);
  PreJoinProbeResult OnDirectReply(uint32_t probe_id, uint32_t now_ms);
  PreJoinProbeResult OnRelayReply(uint32_t probe_id, uint32_t now_ms);
  PreJoinProbeResult Tick(uint32_t now_ms);

 private:
  PreJoinProbeResult Evaluate(uint32_t now_ms);
  PreJoinProbeResult RecordReply(uint32_t probe_id, uint32_t now_ms, std::array<bool, kMaxProbes>& seen,
                                 std::vector<uint16_t>& rtts);

  bool active_ = false;
  uint32_t start_ms_ = 0;
  size_t sent_count_ = 0;
  std::array<uint32_t, kMaxProbes> send_times_{};
  std::array<bool, kMaxProbes> direct_replied_{};
  std::array<bool, kMaxProbes> relay_replied_{};
  std::vector<uint16_t> direct_rtts_;
  std::vector<uint16_t> relay_rtts_;
  PreJoinProbeResult result_{};
};

std::string FormatPingRefusalMessage(uint16_t measured_rtt_ms, uint16_t max_ping_ms);

// Create Lobby ("UiRoomSettingsPage", 0x82E6FDE4) row-16 ("Max Ping") constants & verified dialog addresses.
inline constexpr uint32_t kCreateLobbyPageAddr = 0x82E6FDE4u;
inline constexpr uint32_t kQuickMatchNoticePageAddr = 0x82E6FD40u;      // Quick Match notice page (sub_824AAC60 / sub_824AAE80)
inline constexpr uint32_t kJoinNoticePageAddr = 0x82E7462Cu;            // ui_NoticeDisconnectedShowMessageOnce
inline constexpr uint32_t kJoinSearchLostNoticePageAddr = 0x82E745F4u;  // ui_NoticeSearchLostRetryStep
inline constexpr uint32_t kLrApplyMessageToWidgets = 0x824A4484u;       // sub_824A43D8 -> bl sub_823B2578
inline constexpr uint16_t kCreateConfirmRowIndex = 0;
inline constexpr uint16_t kCreateLanguageRowIndex = 14;
inline constexpr uint16_t kCreateFlagRowIndex = 15;
inline constexpr uint16_t kCreateMaxPingRowIndex = 16;
inline constexpr uint16_t kCreateAlpha152RowIndex = 17;
inline constexpr uint16_t kCreateDoa2uStagesRowIndex = 18;
inline constexpr uint16_t kCreateCrossplayRowIndex = 19;
inline constexpr uint32_t kCreateMaxPingSfxId = 0xBCu;
inline constexpr uint32_t kCreateFocusMoveSfxId = 9u;
inline constexpr uint32_t kCreateEditEnterSfxId = 0x3Cu;
inline constexpr uint32_t kCreateEditCancelSfxId = 5u;
inline constexpr const char* kCreateMaxPingLabel = "Max Ping";
inline constexpr const char* kCreateMaxPingHelpText = "Set the maximum ping allowed to join this lobby.";
inline constexpr const char* kCreateAlpha152Label = "Alpha-152";
inline constexpr const char* kCreateAlpha152HelpText =
    "Allow Alpha-152 in character select (matches with her are unranked).";
inline constexpr const char* kCreateAlpha152FirstTimeNotice =
    "Matches in this lobby where Alpha-152 is picked are unranked and will not count for grade points or leaderboard "
    "stats.\nYou will still earn Zack Cash as normal.";
inline constexpr const char* kCreateDoa2uStagesLabel = "DOA2U Stages";
inline constexpr const char* kCreateDoa2uStagesHelpText =
    "Require players to have DOA2U stages imported to join (matches on DOA2U stages are unranked).";
inline constexpr const char* kCreateDoa2uStagesNoStagesHelpText =
    "Import DOA2U stages in Extras to require them for this lobby.";
inline constexpr const char* kCreateDoa2uStagesFirstTimeNotice =
    "Matches on DOA2U stages are unranked and will not count for grade points or leaderboard stats.\nYou will still "
    "earn Zack Cash as normal.";
inline constexpr const char* kCreateCrossplayLabel = "Xbox 360 Crossplay";
inline constexpr const char* kCreateCrossplayHelpText =
    "Allow Xbox 360 players to join (retail content only, delay netcode).";

enum class CustomFocus : uint8_t { kNone = 0, kMaxPing = 1, kAlpha152 = 2, kDoa2uStages = 3, kCrossplay = 4 };

struct CreateLobbyMaxPingStepResult {
  bool handled = false;
  CustomFocus focus = CustomFocus::kNone;
  bool editing = false;
  std::optional<uint16_t> exited_to_native_row;
  bool value_changed = false;
  bool alpha152_changed = false;
  bool doa2u_stages_changed = false;
  bool crossplay_changed = false;
  bool cancelled_page = false;
  bool rejected = false;
  uint32_t sfx_id = 0;
  uint16_t value_ms = 0;
  bool alpha152_enabled = false;
  bool doa2u_stages_required = false;
  bool crossplay_enabled = false;

  bool operator==(const CreateLobbyMaxPingStepResult&) const = default;
};

// Pure 2-column browse-vs-edit state machine for the custom widgets below row 14 ("Language") in Create Lobby:
//   Row 13/14: [ Grade (13) ]      [ Language (14) ]
//   Row 15/16: [ Flag (15) ]       [ Max Ping (16) ]
//   Row 17/18: [ Alpha-152 (17) ]  [ DOA2U Stages (18) ]
//   Row 0:                 [ Create (0) ]
// While browsing (editing == false), directional input moves focus across columns/rows, A enters edit mode
// (or rejects on DOA2U Stages when no local stages are imported), and B cancels the Create Lobby page.
// While editing (editing == true), Left/Right step the staged value with SFX 9, Up/Down are ignored,
// A confirms the staged value (SFX 0x3C), and B reverts to the pre-edit value and exits edit mode (SFX 5)
// without cancelling the page. Open() always resets Alpha-152 and DOA2U Stages to false.
class CreateLobbyMaxPingMenuState {
 public:
  void Open(int32_t initial_raw_ms, bool has_local_doa2u_stages = true);
  void Reset();

  bool open() const { return open_; }
  CustomFocus focus() const { return focus_; }
  bool editing() const { return editing_; }
  bool has_local_doa2u_stages() const { return has_local_doa2u_stages_; }
  uint16_t value_ms() const { return value_ms_; }
  uint16_t confirmed_ms() const { return confirmed_ms_; }
  std::string value_label() const { return FormatMaxPingLabel(value_ms_); }
  bool alpha152_enabled() const { return alpha152_enabled_; }
  bool confirmed_alpha152() const { return confirmed_alpha152_; }
  std::string alpha152_label() const { return FormatAlpha152Label(alpha152_enabled_); }
  bool doa2u_stages_required() const { return doa2u_stages_required_; }
  bool confirmed_doa2u_stages() const { return confirmed_doa2u_stages_; }
  std::string doa2u_stages_label() const {
    return FormatDoa2uStagesLabel(doa2u_stages_required_, has_local_doa2u_stages_);
  }
  bool crossplay_enabled() const { return crossplay_enabled_; }
  bool confirmed_crossplay() const { return confirmed_crossplay_; }
  std::string crossplay_label() const { return FormatCrossplayLabel(crossplay_enabled_); }

  CreateLobbyMaxPingStepResult HandleInput(uint8_t native_focused_row, bool up, bool down, bool left, bool right,
                                           bool confirm_a, bool cancel_b);
  uint16_t Confirm();
  void Cancel();

 private:
  bool open_ = false;
  CustomFocus focus_ = CustomFocus::kNone;
  bool editing_ = false;
  bool has_local_doa2u_stages_ = true;
  uint8_t last_bottom_col_ = 0;  // 0 = Alpha-152 (left), 1 = DOA2U Stages (right)
  uint16_t value_ms_ = 0;
  uint16_t confirmed_ms_ = 0;
  bool alpha152_enabled_ = false;
  bool confirmed_alpha152_ = false;
  bool doa2u_stages_required_ = false;
  bool confirmed_doa2u_stages_ = false;
  bool crossplay_enabled_ = false;
  bool confirmed_crossplay_ = false;
  uint16_t edit_saved_ms_ = 0;
  bool edit_saved_alpha152_ = false;
  bool edit_saved_doa2u_stages_ = false;
  bool edit_saved_crossplay_ = false;
};

// Encodes UTF-8 text into null-terminated big-endian UTF-16 bytes (Xbox 360 guest layout).
// Truncates to at most max_chars UTF-16 code units without splitting a surrogate pair.
std::vector<uint8_t> EncodeUtf16BeNullTerminated(std::string_view text, size_t max_chars = 255);
std::vector<uint8_t> FormatPingRefusalUtf16Be(uint16_t measured_rtt_ms, uint16_t max_ping_ms, size_t max_chars = 255);

// A refused join the player is told the reason of: no public slot was free, no slot at all for a player with an
// invitation (it opens the private ones too), or the ping over the lobby's limit.
struct JoinRefusal {
  uint16_t measured_rtt_ms = 0xFFFF;
  uint16_t max_ping_ms = 0;
  bool no_public_slot = false;
  bool lobby_full = false;
  bool doa2u_stages_required = false;
  bool operator==(const JoinRefusal&) const = default;
};
std::vector<uint8_t> FormatJoinRefusalUtf16Be(const JoinRefusal& refusal, size_t max_chars = 255);

// Returns true iff a sub_823B2578 call is a DOA ONLINE join-failure dialog that may consume TakeJoinRefusal().
bool ShouldSwapJoinRefusalDialog(bool online, uint32_t lr, uint32_t r3, uint32_t r4, uint32_t current_page);

// Quick Match offers the first of the game's search results only. `results` is the game's own array (kSearchResultBytes
// each, big-endian) after its ping prune and its sort by ping; the answer is the entries to keep, in order. Entries
// where `is_doa2u_incompat(sid)` is true are hard-skipped (returns empty if every room is incompatible). Otherwise the
// first of these groups that has an entry wins: normal lobbies this player can enter, special-rule lobbies
// (`is_alpha152` or `is_doa2u_required`) this player can enter, full normal ones, full special-rule ones. The open
// slots are the fields the game shows (and sorts by); a free private slot counts when `invited` says this player holds
// an invitation to that sid.
inline constexpr size_t kSearchResultBytes = 0x88;
std::vector<uint8_t> QuickMatchResults(std::span<const uint8_t> results, const std::function<bool(uint64_t)>& invited,
                                       const std::function<bool(uint64_t)>& is_alpha152 = {},
                                       const std::function<bool(uint64_t)>& is_doa2u_incompat = {},
                                       const std::function<bool(uint64_t)>& is_doa2u_required = {},
                                       const std::function<bool(uint64_t)>& is_crossplay = {});

}  // namespace doa4::rpo
