// The retail online proof's stand-in for Xbox Live (Task 5) and its diagnostics. The game build only (needs the SDK).
//
// Install(switch) runs once from AtStart (rp_log.cpp), after live_calls.log is open and before any guest code:
//   - with DOA4_RP=on it fills the SDK's hook table (rex/system/xam/live_hooks.h) with the built-in answers of
//     rp_answers.h less the file's skips, plus the file's result-only answers, and prints
//     "[doa4][RP] stand-in: <names of the built-in answers given>" and, with a file,
//     "[doa4][RP] answers: <s> skip, <r> result";
//   - with DOA4_RP_DIAG=1 (under log or on) it sets the SDK's `after` member for the diagnostic details and switches the
//     watches on, and prints "[doa4][RP] diagnostics on". Under `log` this is the only member it sets besides the log.
// After a bind of the game's port succeeds the game log gets
//   "[doa4][RP] socket: copy <n> guest 10.99.0.<n>:1000 host 127.0.0.1:<7300 + n>" (none when the bind fails).
// Lines the stand-in itself writes into live_calls.log (through the fold, "<seq> f=<frame> " first):
//   stand-in XamShowSigninUI: notify 0x<id> 0x<value>     a notification it broadcast (the call's frame, then 12 later)
//
// Diagnostics (DOA4_RP_DIAG=1 only; without it none of these reads is made). Details on the call's own line:
//   XNotifyGetNext returning a notification: "id=0x<id> param=0x<value>" (read from the guest's two out pointers after
//   the call; "id=? param=?" when they are not readable guest memory);
//   every XamShow* call and every XamUserCheckPrivilege call: "lr=<8 hex>" (the caller's return address).
// Lines of their own in live_calls.log:
//   diag watch <name> = 0x<v> (first sample)          the first sample of a watch
//   diag watch <name> = 0x<v> (was 0x<old>)           a change since the watch's last sample
//   diag watch <name> = unreadable (<why>)            a pointer the watch follows fails the check (logged on change)
//   diag watch <name> off: <address> is not readable guest memory   a fixed address failed the check; the watch stops
//   diag enter <function> r3=@<8 hex> r4=@<8 hex> lr=<8 hex>        an entry of a hooked game function
// Watches sampled at the start of every game frame (the frame hook, before the game's frame function):
//   ui_word      the word at 0x830C1CAC (the system-UI word the notification handler sub_82445300 stores)
//   busy_word    the word at 0x830CA810 (the third gate of sub_824A6A00)
//   mgr          the online manager pointer, the word at 0x82E6EC10
//   mgr+16       the manager's word at +16 (followed only when mgr passes the check)
//   mgr+4380     the manager's word at +4336+44 (the logged-on user index of the notification-10 loop)
// Watches sampled where their consumer reads them, at each entry of sub_824A69A8 (the sign-in screen's update):
//   69A8.ui_word, 69A8.mgr+16, and 69A8.r3+40 (the screen object's byte at +40; its line names the object, r3=@...)
// Entry lines: sub_824A69A8 (folded like any repeated line), sub_824A6218, sub_824A61A8.
// What a watch cannot see: a value that changes and changes back between two of its samples (a frame apart for the
// frame watches; one screen update apart for the 69A8 watches); a value written between the sample and its reader.
#pragma once

#include <cstdint>

#include "rp_switch.h"

namespace doa4::rp::live {

void Install(const Switch& s);

// The frame step (rp::OnFrame): delivers the due notifications, samples the frame watches.
void OnFrame(uint8_t* base);

}  // namespace doa4::rp::live
