// Real online M1, the session identity round (R298): the session table (rpo_sessions.h).
#include "rpo_sessions.h"

namespace doa4::rpo::sessions {

void Table::PutRoom(uint32_t object, uint64_t sid, bool host, uint32_t ticket) {
  if (object == 0) return;  // a create that named no object: nothing to tell its reports apart by
  Entry e;
  e.room = true;
  e.sid = sid;
  e.host = host;
  e.ticket = ticket;
  entries_[object] = e;
}

void Table::PutLocal(uint32_t object) {
  if (object == 0) return;
  entries_[object] = Entry{};
}

void Table::DropTicket(uint32_t ticket) {
  if (ticket == 0) return;  // a LOCAL entry's ticket: never a create's
  for (auto it = entries_.begin(); it != entries_.end(); ++it) {
    if (it->second.ticket == ticket) {
      entries_.erase(it);
      return;  // a ticket makes one entry at most
    }
  }
}

std::vector<uint64_t> Table::LeaveJoinedBefore(uint32_t object) {
  std::vector<uint64_t> sids;
  for (auto& [key, e] : entries_) {
    if (key == object || !e.room || e.host || e.left) continue;
    e.left = true;
    sids.push_back(e.sid);
  }
  return sids;
}

bool Table::HasActiveJoined(uint32_t exclude_object, uint64_t sid) const {
  if (sid == 0) return false;
  for (const auto& [key, e] : entries_) {
    if (key == exclude_object || !e.room || e.host || e.left) continue;
    if (e.sid == sid) return true;
  }
  return false;
}

std::optional<uint64_t> Table::ActiveJoinedSid(uint32_t object) const {
  const auto it = entries_.find(object);
  if (it == entries_.end()) return std::nullopt;
  const Entry& e = it->second;
  if (!e.room || e.host || e.left) return std::nullopt;
  return e.sid;
}

std::vector<uint64_t> Table::LeaveJoinedExcept(uint32_t object, uint64_t keep_sid) {
  std::vector<uint64_t> sids;
  for (auto& [key, e] : entries_) {
    if (key == object || !e.room || e.host || e.left) continue;
    if (keep_sid != 0 && e.sid == keep_sid) continue;
    e.left = true;
    sids.push_back(e.sid);
  }
  return sids;
}

void Table::MarkJoinedLeft(uint32_t exclude_object, uint64_t sid) {
  if (sid == 0) return;
  for (auto& [key, e] : entries_) {
    if (key == exclude_object || !e.room || e.host || e.left) continue;
    if (e.sid == sid) e.left = true;
  }
}

void Table::FinishHostCreate(uint32_t object, uint32_t ticket, uint64_t final_sid, uint64_t mark_left_sid) {
  if (object != 0 && ticket != 0) {
    const auto it = entries_.find(object);
    if (it != entries_.end() && it->second.room && it->second.ticket == ticket) {
      it->second.sid = final_sid;
    }
  }
  MarkJoinedLeft(object, mark_left_sid);
}

Route Table::Report(uint32_t object, Kind kind) {
  const auto it = entries_.find(object);
  if (it == entries_.end()) return {};  // object 0 never has an entry (PutRoom, PutLocal)
  Entry& e = it->second;
  Route r;
  if (!e.room) {
    r = {What::kLocal, 0};
  } else if (e.left) {
    r = {What::kLeft, e.sid};
  } else {
    r = {What::kPost, e.sid};
    if (kind == Kind::kLeave && !e.host) e.left = true;  // a host's leave is its report of a member leaving (R105)
  }
  if (kind == Kind::kDelete) entries_.erase(it);
  return r;
}

size_t Table::Size() const { return entries_.size(); }

LeaveWho ClassifyLeave(const std::optional<std::vector<uint64_t>>& xuids, uint64_t self_xuid) {
  if (!xuids || xuids->empty() || self_xuid == 0) return LeaveWho::kUnknown;
  for (uint64_t x : *xuids) {
    if (x == self_xuid) return LeaveWho::kSelf;
  }
  return LeaveWho::kRemote;
}

const char* LeaveWhoName(LeaveWho w) {
  switch (w) {
    case LeaveWho::kRemote: return "remote";
    case LeaveWho::kSelf: return "self";
    case LeaveWho::kUnknown: return "unknown";
  }
  return "unknown";
}

}  // namespace doa4::rpo::sessions
