Scenarios for tools/rp_pair.py, the pair driver of the retail DOA ONLINE proof
================================================================================

  py -3 -I tools/rp_pair.py NAME --exe EXE --runs DIR --scenario FILE [--solo] [--rp log|on] [--fix LIST] [--ping MS]
      [--poke-copy 1|2 --poke FRAME] [--stats-copy N=empty] [--userdata DIR] [--userdata-1 DIR] [--userdata-2 DIR]
      [--mask-1 M] [--mask-2 M] [--index-1 1|2] [--index-2 1|2] [--name-1 NAME] [--name-2 NAME] [--cache DIR]
      [--timeout S] [--take-timeout S] [--quit-grace S]

Real runs use --exe C:/Users/fsop1/doa4/np_runs/rp/bin/dead_or_alive_4.exe (bin/snapshot.txt names the build).
Defaults: --userdata <DOA4_ROOT>/np_phase0/ud_pristine, --cache <DOA4_ROOT>/np_runs/rp/cache, --index-1 1, --index-2 2,
--name-1 PLAYER1, --name-2 PLAYER2, --fix none, --timeout 1800, --take-timeout 30, --quit-grace 60.

What each copy gets
-------------------
The caller's environment with every DOA4_ variable removed, then DOA4_NP=record, DOA4_NP_DIR=<run>/out,
DOA4_NP_FIX=<--fix or none>, DOA4_NP_SEED=7, DOA4_NP_SCRIPT=<run>/start.txt (only "connect 0 1": user 0 plugged in, no
input), SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT=0x0000/0x0000 (no real controller is opened, whatever the caller set) and,
with --rp, DOA4_RP, DOA4_RP_INDEX, DOA4_RP_NAME, DOA4_RP_DIR=<DIR>/NAME_meet (both copies), and under --rp on the
DOA4_RP_PING / DOA4_RP_POKE / DOA4_RP_STATS of the options. Arguments: --game_data_root, --user_data_root=<run>/ud,
--log_file=<run>/game.log, --audio_mute=true, --cache_path=<--cache>. Started directly from the exe, minimized without
activation; the run has no session quit frame, so a copy runs until a `quit` step (or the driver) ends it.

Scenario files
--------------
One step per line; blank lines and lines starting with # are skipped. A step names the copy first: 1, 2 or both (under
--solo, `both` is copy 1 and a step for copy 2 is refused with its line number). Steps run one after the other; a step for
`both` is done on both copies before the next step starts.

  1|2|both pad <script line>; <script line>...
      Writes the script lines (np_core.h grammar: "<frames> <pad> ...", "random ...", "connect ...", "shot", "quit") into
      out/np_pad.on. The step ends when the copy has taken the file and its out/np_log.txt says
      "np_pad.on: <n> frames from frame <f>" (any other np_pad.on line fails the step: the session refused the lines).
      Pad lines queue behind each other: a second pad step plays after the first one's last frame, so idle frames inside
      pad lines ("60 -") are exact by construction. Use them when frames must be counted exactly.
  1|2|both wait <file>:<regex> <seconds>
      Waits until a whole line of <file> matches the regex (Python re.search on the line, without its line end).
      <file> is game.log, out/live_calls.log or out/rp_fight_hash.txt. The regex is everything between the first ':' and
      the last word, spaces included. game.log lines carry a prefix ("[2026-11-13 02:14:41.279] [info] [core] [t59196] "),
      so match the part from the tag on, e.g. "\[doa4\]\[UPDATE\] title: PRESS START on screen".
      Read positions (R15): each copy keeps a position per watched file. The first wait on a file reads it from its start;
      every later wait on that file reads only the lines after the line its previous SUCCESSFUL wait matched. So an event
      that repeats can be waited for twice (each wait takes the next occurrence), and a line already passed is not seen
      again. A wait that times out moves nothing.
      out/live_calls.log folds repeated calls: the first two calls of a run of identical lines are written at once, the
      rest only as a "(repeated: ...)" summary every 600 game frames, when the run ends and at the quit; a wait on a
      repeating call sees its first occurrence at once and a summary only later. Its f= is the game's own frame count,
      not the session frame.
  1|2|both shot
      Writes out/np_shot.on; the step ends when the copy took it and out/np_log.txt says "shot <frame> saved" (anything
      else, e.g. "shot <frame>: no guest output yet", fails the step). The shot is taken at the frame the request is read,
      not after queued pad lines; for a shot at a point inside pad input, put "shot" into the pad lines instead. (A "shot"
      inside pad lines also logs "shot <frame> saved"; do not let one fire while a shot step waits for its line.)
  1|2|both frames <n>
      Waits until the copy's own frame count has advanced by n since the step began. The frame source is the frame number
      in the last whole row of out/digest.d4d, which a record session writes once per frame (src/net/np_session.cpp
      WriteRows) and flushes when frame % 60 == 0. So the count starts from a frame that trails the session by up to 60,
      and the step ends when the file shows the target, up to 60 frames after the session passed it, plus the driver's
      poll (0.1 s, about 6 frames). A request written by the next step is read at the session's next request poll (every
      15 frames, np_session.cpp OnFrame). A step after `frames n` therefore lands between about n - 60 and n + 80 frames
      after the session's frame at the start of the `frames` step, never before the frame the file showed plus n. For
      exact spacing use idle pad lines.
  1|2|both quit
      Writes out/np_ctl.on with "quit"; the session quits at the frame it reads it ("quit at frame N: quit frame"), and the
      step ends when the copy's process has ended, within --quit-grace seconds of the take (the real game ends about 5 s,
      some 300 game frames, after its session logged the quit). A copy that does not end in time fails the step.

Requests are handed over whole: the driver writes <name>.tmp beside the request and renames it; it never replaces a
request the copy has not taken yet (it waits for the file to go, up to --take-timeout seconds, then fails the step), and
every request must be taken within --take-timeout. Requests are read only every 15 frames.

Every step addressed to a copy that has already ended fails; a copy that ends before a quit step reached it fails the run at
once; a scenario that ends with a copy still running fails the run (the driver ends that copy). Every wait has its own
timeout, and --timeout bounds the whole run.

The verdict
-----------
<DIR>/NAME_pair.txt starts with the verdict line:
  verdict ok
  verdict refused: <why>        (exit 2)
  verdict not judged: <why>     (exit 1): mute not shown / switch not applied for copy N / no socket line for copy N
  verdict failed: <why>         (exit 1): a step, a judge, an exit code, a copy the driver had to end, a leftover process
then every problem ("problem: <kind>: <text>"; the verdict is decided from this one list: the first refusal, else the first
not-judged problem, else the first failure), then per copy: pid, exit code, np_run.judge's result, the fixes= line of
out/rec.d4r's meta text, the CPU mask read back from the process, the [doa4][RP] audio_mute line, with --rp the switch line
(the DOA ONLINE block is lifted, or the copy's refusal line), under --rp on the socket line
"[doa4][RP] socket: copy <index> guest 10.99.0.<index>:1000 host 127.0.0.1:<7300 + index>"; then one line per step and copy
(what was matched or read, and when), and a process listing after the end. Exit 0 only for ok.

Refusals before anything (nothing is created or started; the verdict is printed): equal indexes (equal ports), an index
outside 1-2, an invalid or repeated name, a save at or inside <DOA4_ROOT>/userdata (by path only: that folder is never
opened), a missing exe or save, a scenario error (with its line number), options that need --rp on, a bad CPU mask, an
existing run folder or verdict file, a non-empty NAME_meet, and a running dead_or_alive_4.exe this driver did not start or
deadlock.exe / RocketLeague.exe (named with pid and path). The game processes are listed again before every launch; a
refusal after copy 1 started ends copy 1 and writes the verdict file.
