# Changelog

## 0.3.9 (not released yet)

### New
- **DOA ONLINE is back: the game's own online mode, with public rooms.** Pick **DOA ONLINE** on MODE SELECT. The game
  signs in to a server that stands in for Xbox Live, so you can use the game's own lobbies, rooms and ranking boards. It
  is on for everyone, with nothing to set up. Every match played through a public lobby is ranked. Private matches
  through a lobby code still work as before (Esc menu > **Online** tab) and don't affect your rank. Both players need
  the same release.
- **Ranks may be reset later.** The project owner may reset all ranks in the future, for example when rollback netcode
  is released. Avatars, lobbies, cosmetics and Zack cash are never reset.
- **No voice chat.** There is no voice chat. You can type messages to other players only in the avatar lobby, after you
  leave the match queue.
- **Rooms hold up to 6 players.**
- **Everything is unlocked in DOA ONLINE rooms.** In a room, every character, every costume and the stages Nassau
  Station, Biolab Core and Tatami are open for everyone, whatever each player has unlocked, and all stages are offered
  in Tag battle. Your own save is not changed by this. Left out: Alpha-152, costumes imported from other games (DOA2U,
  DOAX2), the colour costumes, the extra kimonos, the opera dress and Christie's extra costume. Extra costumes are
  planned for DOA ONLINE later, once the public lobbies are more polished. A costume bought in Zack's Shop is still
  saved to your game as before.
- **Matches in rooms wait for the other player's input instead of skipping a moment.** If the other fighter's input is
  late, your game waits a few milliseconds inside the frame (at most 16 ms) instead of dropping a step, and each input
  is also sent again with the last few, so one lost packet costs nothing.
- **The players in your room, with your ping to them.** In the Esc overlay menu's **Online** tab, under **Current
  Connections**, each other player in the room shows as "NAME: ping N ms, auto input delay = N frames", or "NAME:
  measuring" until the game has a ping for them.
- **Gamertags.** The Online tab has a **Gamertag** field; it says "DOA ONLINE: signed in as <name>" once you are in. A
  new gamertag is used from the next start.
- **Gamertags can have spaces and lower case, like Xbox Live.** 1 to 15 characters: letters (either case, kept as
  typed), digits and single spaces; the first character is a letter; no space at the start or the end and no two
  spaces in a row. Gamertags in room lists and on the ranking boards show as typed. Every gamertag that worked before
  still works. Two players can use the same gamertag.
- **The ranking boards load before they show.** Survival, Time Attack, the world rankings and the other boards are
  downloaded when you sign in. WORLD RANKING > Popularity and > Strength say "World rankings are not available yet."
  (the server keeps no world vote totals yet).
- **DOA2U costumes, from your own copy of Dead or Alive 2 Ultimate (the NTSC version).** Like the DOAX2 swimsuits,
  the game builds them on your PC from your own disc image or folder: on the first start (the setup screen's DOA2U
  step, under the swimsuits) or any time in the Esc menu (**Extras** tab, **Import DOA2U costumes...**). The first
  import downloads the DOA2U importer from this release's GitHub page once (about 171 MB, about 412 MB on disk, in the
  `doa2u` folder beside `dead_or_alive_4.exe`), so it needs an internet connection; later imports, and later game
  updates whose importer did not change, download nothing. The first import took 9 to 11 minutes on the developer's
  PC (AMD Ryzen 7 9800X3D, 32 GB DDR5-5600, Samsung 990 PRO NVMe SSD, GeForce RTX 5070), not counting the download;
  it can take longer on a slower PC. Importing again later reuses what was already built (about 20 seconds when
  nothing changed). The costumes are offline only for now: online sessions use DOA4's own costumes. They will be made
  available online in a future update. Windows only for now. Built on the DOA2U model editor and import tool by
  cambion0685 (Discord), used with their permission: thank you, this is what made the DOA2U costumes in DOA4 possible
  (THIRD_PARTY_NOTICES.md).
- **58 DOAX2 swimsuits (24 new).** The DOAX2 swimsuit import now builds 58 swimsuits. It writes about 535 MB into
  your saves folder and needs about 600 MB free there while it works. If you imported the 34 swimsuits of an earlier
  version, use **Import again...** (Esc menu, **Extras** tab) to get the new ones.
- **RecompLauncher can install the game.** The download is now `DOA4-<tag>-Windows-x64.zip` and carries a
  `recomplauncher.json`, so [RecompLauncher](https://github.com/elripalda/RecompLauncher) can set the game up from
  your own copy and back up its saves (issue #27).
- **The hotkeys can be rebound.** The Controls tab of the Esc menu has a **Hotkeys** table: the menu, fullscreen,
  photo, frames per second, online ping, audio-glitch mark, diagnostics, debug, settings and console keys. Click a
  key and press the one you want, **Clear** a row, or use **Reset hotkeys**. A key another row already uses is
  swapped, the menu always keeps a key, and your keys are kept for the next start, also after an online session.
- **F11 switches between fullscreen and windowed.** From windowed it goes to borderless fullscreen, or to exclusive
  fullscreen when exclusive was your last fullscreen pick. During an online session the change is not saved.
- **The controller opens the Esc menu.** The Xbox / PS button (also Share on a Series controller and the PS
  touchpad) opens and closes the menu, and the controller then drives it: D-pad or left stick to move, A to press,
  B to go back, LB and RB for the tabs. The game does not see that button. It needs the SDL input backend (the
  default); Windows' Xbox Game Bar and Steam's overlay may also react to that button, and the README says how to
  turn them off.
- **Quit Game asks first.** The Esc menu's **Quit Game** opens a small window, "Quit the game? Any unsaved progress
  will be lost." (in an online session also "You will leave the online session."; while a DOA2U or DOAX2 costume
  import is running, also that the import will stop and is offered again at the next start): **Quit** closes the
  game, and **Cancel** (highlighted first) or the controller's **B** goes back to the menu.
- **The controller reaches Quit Game from the Online tab.** In the Esc menu, with the **Online** tab's name
  highlighted, **Right** goes to **Quit Game**, and **Left** comes back to the tab.
- **Alpha-152's teleport light takes her colour costume's colour.** In one of her colour costumes, the light of her
  teleport is drawn in that costume's colour instead of the retail teal, for each fighter on its own (also in Tag,
  online and in replays).
- **F8 saves a frame-by-frame trace.** In an online session, F8 marks a glitch, and about 2 seconds later the last 12
  seconds (each frame's timings, the network wait, the sound output and the pads) are saved as `trace_f<frame>.csv`
  in the session's folder; a session that ends in the game (not after a crash) also saves `trace_end_f<frame>.csv`.
  The trace is only written to your own disk: nothing is sent to the other player and nothing in the match changes.
- **The Online tab says what your router did.** While you host, a **Router:** line shows whether the router opened
  the game's port (UPnP, PCP or NAT-PMP), sits behind another router or your internet provider's equipment, or whether the game's
  traffic may leave through another address (a VPN). When the port cannot be reached from outside, the hint says to
  let the other player host (or to use **Reach out** with their code), and a joiner's connect-timeout message, when
  the game saw nothing more specific, now asks the two players to swap who hosts.
- **The Online tab shows the delay Auto picks.** Once the other player has connected, the host sees the line "For this
  ping (42 ms), Auto picks 3 frames." under the input delay, so a host who prefers **Manual** can compare.
- **The host's game also tries PCP / NAT-PMP.** When UPnP finds no router or the router refuses it, the hosting game
  now asks the router to open its port with PCP or NAT-PMP instead. The **Router:** line says which way worked:
  (UPnP), (PCP) or (NAT-PMP).
- **Read release notes.** The Online tab has a **Read release notes** button next to **Check for Updates**. It opens
  the releases page on GitHub in your browser (not during online play).
- **The Online tab says why a join did not connect.** When a join does not connect, the Online tab says what the game
  saw - the host answered from another port, the host's Reach out came but your joins got no answer, or the code holds
  your own internet address - and what to try; the host is told when a player reached it but the host's answers do not
  reach that player.
- **Joining works through more routers.** While a join connects, both games also knock on the ports next to the
  other player's (up to three above and one below), an idea from Melee Unlocked. When the host uses **Reach out** and
  its router gave the host's game another port, the joiner now follows the host's game to that port.
- **Online, the sound no longer crackles in a slow match.** When an online match runs below full speed, the sound
  now slows with it instead of breaking into short gaps and pops; in a slow match it plays a little lower in pitch.
  At full speed nothing changes. Each player chooses for their own PC: Esc menu > Game, under Volume, **Slow the
  sound with the game (online)** (on by default).
- Message boxes (save device, sign in, yes/no) answer to the player's pad, Enter and Esc; the mouse still works.
- **Ping and input delay during online matches.** While you fight online (a DOA ONLINE room match or a session with
  a code), a small box at the top of the screen, above "VERSUS", shows your ping to the other fighter (in Tag, the
  largest ping to the other fighters) and the match's input delay, for example "Ping 42 ms" beside "Delay 3 frames".
  It is on by default. F9 hides it until the game closes; the Online tab's **Show ping and input delay during
  matches** checkbox turns it off for good (change it outside an online session). A game that only watches a match
  shows nothing. It replaces the old F9 box in the top right corner.

### Fixed
- **The Esc menu stays inside the game window.** A long message on the Online tab made the menu wider than the game
  window, so its right side was cut off. The message now wraps inside the menu, and if the menu still grows it moves
  left to stay inside the window.
- **Crash message when you close the game window (issue #22).** Since 0.3.4, closing the window often ended with
  "closed with code -1073741819 (access violation)". The game shuts its threads down when you close it, and some of
  them were napping while they waited for the graphics side; the next wake-up touched a thread that was already gone.
  The game now stops those wake-ups before it shuts the threads down, also in online matches, recordings and replays.
  Saves and settings were never affected. In tests, closes crashed 5 of 6 times before and 0 of 25 after (menus,
  offline and recording).
- **Saving settings with the F4 overlay no longer breaks the settings file.** **Save to config** in the F4 overlay
  broke the settings file when a value held a quote or a backslash (for example a custom photo folder). Such values
  are now saved correctly. A file an earlier build already broke is not loaded at start (the game starts with default
  settings, and the settings in that file do not come back): set what you need and press **Save to config** again to
  write a good file, or delete `dead_or_alive_4.toml`.

### Input delay in DOA ONLINE (public lobbies)

- **Public lobbies need about one frame more input delay than private matches.** A match in DOA ONLINE's public
  lobbies runs on the retail game's own Xbox Live netcode, which waits for the other player's input in a way that
  costs about one frame more than a private match through a lobby code. In the developer's tests at a 116 ms ping, a
  private match ran at full speed (the game's normal 60 steps a second) with an input delay of 3 frames, and a
  public-lobby match needed 4.
- **One frame less input delay in public DOA ONLINE, still at a steady 60fps.** We updated the retail Xbox Live
  netcode so matches in public DOA ONLINE rooms can be played with one frame less input delay than before and still
  hold a steady 60fps. In our tests, a player with a 116 ms ping can now play at 4 frames of delay instead of 5, and
  at 150 ms at 5 instead of 6. It is on for everyone, with nothing to set. It works in one-on-one matches; tag
  matches with four players don't get the lower delay yet.
- **Want even less delay? Play a private match.** You can always play a private match through a lobby code instead
  (Esc menu > **Online** tab). It doesn't use the retail netcode, so it can run just as smoothly with one frame less
  input delay than a public DOA ONLINE room.
- **How Auto picks the delay.** On **Auto** (Esc menu > **Online** tab > **Input delay**), the match's delay comes from
  the ping to the other fighter (in Tag, the largest ping to the other fighters), measured by one of the fighters'
  games, so both players always play at the same delay: 2 frames plus about 1 frame for every 33 ms of ping (about
  ping x 0.03 + 2, with the fraction dropped), and never more than 8. So Auto picks 3 frames at a 50 ms ping, 4 at
  80 ms, 5 at 116 ms, 6 at 150 ms, 7 at 200 ms and 8 from about 234 ms. Auto leaves some room for a ping that jumps
  around, so it is often a frame above the lowest delay that still holds full speed.
- **Setting the delay yourself works in DOA ONLINE too.** Esc menu > **Online** tab > **Input delay** > **Manual**
  (2 to 8 frames) applies to retail DOA ONLINE matches, not only to lobby-code matches. Who decides:
  - **When the room host fights,** the room host's setting decides for everyone in the match. A host on **Manual**
    plays every match at that delay; a host on **Auto** plays at the delay Auto picks, whatever the others have set.
  - **When the room host isn't fighting** (they're watching a match between other players in a room of 3 or more),
    the fighters can each set **Manual** if they want a lower delay than the one Auto picks for them. If both fighters
    in a 1v1 singles match, or all fighters in a tag match, have set a Manual delay below Auto's pick, the match uses
    the highest of their numbers; otherwise it uses Auto.
  - **The room host is whoever created the room,** not the player who currently has the lobby's crown.

  After a match, the Online tab shows "Last match: delay N frames".
- **Working out the lowest delay to try.** A frame is about 16.7 ms, and your input has to reach the other player
  within the delay, which needs about half the ping. You can see your ping to each player in the room in the Esc
  overlay menu's **Online** tab, under **Current Connections**. To leave a little room for a ping that moves, add 10 ms
  to your ping to the player you'll fight, divide by 33.3, drop the fraction and add 1 (never below 2):

  | Ping | Auto picks | Lowest to try, public lobby | Private match (lobby code), about |
  |---|---|---|---|
  | 50 ms | 3 | (60 / 33.3 = 1.8) -> 1 + 1 = **2** | 2 |
  | 80 ms | 4 | (90 / 33.3 = 2.7) -> 2 + 1 = **3** | 2 |
  | 116 ms | 5 | (126 / 33.3 = 3.8) -> 3 + 1 = **4** (tested) | 3 (tested) |
  | 150 ms | 6 | (160 / 33.3 = 4.8) -> 4 + 1 = **5** (tested) | 4 |
  | 200 ms | 7 | (210 / 33.3 = 6.3) -> 6 + 1 = **7** | 6 |

  If the match runs slow (the fight's timer counts down slower than real seconds and moves look like slow motion),
  go up one frame. The frame counter (F7) does not show this: the picture keeps 60 frames a second while the match
  itself slows down. A ping that jumps around a lot needs more room than 10 ms. The tested rows come from two copies
  of the game on one PC with a simulated ping; a real connection can need a frame more.

### Known issues

- **A DOA ONLINE room match can, rarely, go out of sync.** In the developer's tests, 2 test matches at a simulated
  150 ms ping with an input delay of 4 frames went out of sync partway through a fight: one fighter's move started one
  frame later on one side, so from then on the two players saw different fights. The cause is not found yet. A fix,
  if found, comes in 0.4.0. If it happens to you, please open an issue with the time of the match and your ping.

## 0.3.8 (2026-11-24)

### New
- **No AVX2 needed any more (issue #18).** The game now runs on CPUs with SSE4.2 (Intel Core from 2008 / AMD FX from 2011). Tested by a player on an AMD FX-8350. About 1 % more CPU on newer CPUs.
- **Heavy stages under Linux/Proton: less time in a memory call.** On Safari and the Experimental Playground the
  game changes the protection of its animation buffers about 170 to 190 times a frame. Under Proton each of those
  calls cost 37 to 39 microseconds on a tester's PC (about 2.4 on the developer's Windows PC). The game now skips
  the host's part of the call where the host's protection would not change or would only become stricter. In the
  tester's runs (on a test build with the same change) the main thread's
  wait for the background jobs fell from 12.7 to 8.8 ms a frame on Safari and from 14.0 to 10.7 ms on the
  Playground; the game's state was identical with the change off and on. On Windows the call was already cheap.
  If anything misbehaves, `cheap_physical_protect = false` in `dead_or_alive_4.toml` goes back to 0.3.7's
  behaviour.
- **Turn controller vibration off** ([issue #25](https://github.com/dwreckgg/doa4-online/issues/25)). Esc menu >
  Controls: under Player 1 to 4, a "Vibration" box for each controller slot (on by default). Off means that pad never
  rumbles; unticking it during a rumble stops it at once. It is your own setting: online, the other player's game is
  not affected.
- **Colour costumes for Alpha-152 and Spartan-458** ([issue #13](https://github.com/dwreckgg/doa4-online/issues/13)).
  Alpha-152: COS. 2 red (it was a copy of COS. 1), COS. 3 blue and COS. 4 lilac. Spartan-458: COS. 8 Halo 3 pink,
  COS. 9 Halo 3 orchid, COS. 10 Halo 2 orange and COS. 11 Halo 2 cyan, after her seven own costumes. No game data is
  in the release: at the first start the game makes them from your own DOA4 files (about a second, while the window
  title says "Preparing colour costumes") into a `colour_costumes` folder in your saves folder, about 86 MB. They are
  in every online session, for both players. A PC that could not make one shows a stand-in for it and still plays
  the same match.
  **These colours are not final, and feedback is welcome.** None of these costumes are meant to stay exactly as they
  are in this release; they are open to change. Alpha-152's colours are based on her costume colours in DOA
  Dimensions, but her costume there is less transparent than in this game, which changes how the colours look, so
  they may not carry over as well as hoped.
  Tell us what you think of the Alpha-152 and Spartan-458 colours on the subreddit
  [r/doa4online](https://www.reddit.com/r/doa4online) or on
  [issue #13](https://github.com/dwreckgg/doa4-online/issues/13), the request for more Alpha-152 colours.
- **"Vanilla DoA4 content only"** (Esc menu > Extras, at the top). While it is on (it applies after a restart), the
  costume select screen leaves out the colour costumes and the DOAX2 swimsuits, and the swimsuit import is off.
  Nothing is deleted, and the game tweaks, the extra costumes and the "Age:" box follow their own boxes as before. It
  only changes the game you start: an online session ignores it, and it is not sent to the other player.
- **Extras costumes: proper reflections and shadows.** Helena's opera dress and Kokoro's pink and blue kimonos
  (unlocked in the Esc menu's Extras tab) showed a plain stand-in body in stage reflections (the DOATEC Great Hall
  glass, the Waterfall Valley water), and their shadows had no long skirt or sleeves. At start-up the game now builds
  proper reflection and shadow copies of these three costumes from your own DOA4 files (no game data is in the
  release). They are built only at start-up, so the Extras tab now says so under those boxes and shows a "Restart
  now" button after you tick one. If a selected costume's copies could not be built or installed, a match with them
  (online, record or replay) is refused with a message saying so, instead of starting with a picture that differs
  between the players; untick the extra-costume boxes (online: on the host) or check the game files, then restart.
- **"Age:" box and slider for breast movement** (Esc menu > Extras > Physics). Off (the default) is retail DOA4; on,
  the slider sets the movement for every costume from 1 to 99, and 18 is retail. It takes effect at once. Online, the
  host's box and age are used for both players. It replaces the "Full DOAX2 breast movement" box, whose old setting is
  not carried over: the "Age:" box starts off.

### Fixed
- **Linux/Proton: no black screen at start-up** ([issue #12](https://github.com/dwreckgg/doa4-online/issues/12)).
  Outside an online session the game opens UDP port 1000 at start. Linux refuses that port to a normal user, and the
  game then waited on it forever. It now closes that port when the system refuses it, so the game starts under
  Proton without the `net.ipv4.ip_unprivileged_port_start` workaround. A player confirmed it under GE-Proton11-6. On
  Windows, where the port is free, nothing changes.
- **Controller settings changed during an online session are kept.** Button remaps, the keyboard keys, "Use keyboard
  as controller" and the new vibration boxes, changed in the Esc menu's Controls tab while playing online, were put
  back to what they were when the session ended. They are your own settings and now stay. Everything the host's
  game decides for the session is still never saved into your settings.
- **Story mode fades: no half-second still picture** ([issue #23](https://github.com/dwreckgg/doa4-online/issues/23)).
  The cross-fade after YOU LOSE / CONTINUE? (and other fades drawn the same way) now fades into the next round
  instead of holding the old picture for about half a second and then cutting. If a picture looks wrong,
  `d3d12_constant_alpha_blend_factor = false` in `dead_or_alive_4.toml` draws as 0.3.7 did.
- **Online Tag matches: no false "desync" at the character select.** When the second fighters were picked, the
  online check could end the session as a desync although both games were in step: a drawing pointer of the menus,
  which can differ for a few frames with each PC's loading speed, was part of the check. It is left out now, like
  the other drawing and timing values. Tested with four online Tag sessions that hit the old cause.
- **Experimental Playground: no seam through the raptors.** The small raptors on the
  Playground were cut by a vertical seam at the middle of the screen, and the left half could jump to another pose.
  The game draws each frame in two halves, and the emulated GPU read the creatures' pose data while the game was
  already writing the next frame's. It now reads a copy of that data taken when the frame was handed over. The
  game's state is the same with the fix on and off; online, the host's setting is used for both players. If
  anything looks wrong, `gpu_submit_snapshot = false` in `dead_or_alive_4.toml` draws as 0.3.7 did.
- Native Linux: the 3D picture, the PRESS START bar and a missing-library start-up error fixed (rynoster,
  Dwreckgg/rexglue-sdk#1).

### Notes
- Both players need 0.3.8: it does not connect to 0.3.7.
- Linux: players report that the Windows build works under Proton, offline and online, including online with players
  on Windows. Linux is still not officially supported.
- The source now also builds as a native Linux program, for people who build it themselves (steps:
  [docs/BUILDING.md, section 12](https://github.com/dwreckgg/doa4-online/blob/main/docs/BUILDING.md#12-native-linux-build));
  there is no Linux download. Online, a self-built game only joins the same self-built game, so Proton stays the way
  to play with everyone else.

## 0.3.7 (2026-11-19)

### New
- **A faster build of the game (profile-guided optimisation).** The game is now compiled with a profile of how it
  actually runs: four scripted fights were played on an instrumented build, and the compiler used what they recorded
  to lay out and inline the code that runs most. On the developer's PC, over seven scripted fights on a development
  build (four of them the training fights, three not), the main thread's work per frame took 1.8 to 5.7 % less CPU
  time on all seven, and the game's background jobs 0.8 to 6.2 % less on six of seven (the seventh unchanged). This
  release's own build, checked on two of those fights: 3.4 and 4.5 % less for the main thread, 1.0 and 3.8 % less
  for the background jobs. It is CPU time saved each frame; how much of it shows as frame rate depends on the PC (most
  where the processor is the slow part). Parts of the game no training fight plays (story, menus, other characters)
  are compiled as before. How the profile is made: `docs/PGO.md`.
- **One frame less input lag with a pad.** The game now reads the pads just before it uses them, instead of using
  what was read up to one frame earlier. On the developer's PC with four different pads (Xbox One S, 8BitDo in
  XInput mode, Switch Pro and a hitbox), the time from a press to the game's read fell from about 16.6 ms to under
  0.1 ms. That frame counts online too, at any distance: it is the
  same as one frame less input delay. The automatic input delay adds a frame for about every 33 ms of round-trip
  ping, so a connection one step farther away now feels about as responsive as the nearer one did in 0.3.6. If
  anything feels wrong with a pad, `pad_fresh_read = false` in `dead_or_alive_4.toml` goes back to 0.3.6's
  behaviour. Thanks to [Project Slippi](https://github.com/project-slippi/Ishiiruka) and Arte
  ([JulienBernard3383279](https://github.com/JulienBernard3383279)): this fix was found by checking Slippi 3.7.0's
  "input suggestions" (Arte's "subframe rollback" idea) against this game. The change itself is a different one:
  Slippi sends mid-frame inputs to the other player, this reads your own pad fresh. No code was taken.
- **Intel graphics: playable menus** ([issue #21](https://github.com/dwreckgg/doa4-online/issues/21)). On Intel GPUs
  the game now uses its faster drawing mode, with a fix for an Intel driver problem that left half the screen black
  in that mode. If anything looks wrong on an Intel GPU, `d3d12_clear_depth_via_drawing_intel = false` in
  `dead_or_alive_4.toml` goes back to 0.3.6's behaviour.

### Fixed
- Savanna Safari: slits could show through the buffaloes
  ([issue #10](https://github.com/dwreckgg/doa4-online/issues/10)).

### Notes
- Both players need 0.3.7: it does not connect to 0.3.6.

## 0.3.6 (2026-11-18)

### New
- **Online: the game's background jobs run side by side.** An online session used to run the game's 25 job workers
  (the threads that do cloth and other per-frame work) one at a time, and the game waited for them every frame. They now run
  in two lanes side by side, in one fixed order that both PCs follow, so both games still compute the same fight. On
  the developer's PC, in tests on a development build of the same order, the game's wait for the workers fell from
  1.8 to 7.7 ms a frame to 1.4 to 2.7 ms. It has not been measured on a slower PC yet: reports welcome. The host can
  go back to 0.3.5's order for a session with `netplay_worker_order = "serial"` in `dead_or_alive_4.toml`.
- **Batch GPU uploads.** The Esc menu's Game tab has a **Batch GPU uploads (for slower graphics cards)** checkbox
  under **Performance**. It is off by default. It can raise the frame rate when the graphics card is the slow part;
  as a side effect, hair and other moving parts can be drawn one frame late now and then. Online, the host's choice
  is used for both players. On the developer's PC, in tests on a development build of the same change over four
  scripted fights, the graphics card's work fell from 3.4 to 4.5 ms a frame to 1.7 to 2.2 ms (37 to 52 % less): the
  same data goes up in 6 to 23 times fewer uploads, the main thread's cost did not get worse, and every fight came out
  the same as without it. That PC's graphics card was far from its limit, so it shows no frame-rate change there;
  the gain on a slower graphics card has not been measured yet. **If an earlier version ran slowly for you because
  of the graphics card (high GPU usage, a low frame rate), please turn it on and tell us how it goes in
  [issue #20](https://github.com/dwreckgg/doa4-online/issues/20)**: your graphics card, the frame rate with it off
  and on, and anything that looks wrong.

### Fixed
- Kyoto in Bloom (day and night): after a fall into the canal, the water could stay flat and streaked for the rest of
  the fight, mostly on the first starts while the shader cache was still empty. The game now prepares each effect
  before drawing it; the cost is a short hitch the first time an effect is drawn, until the shader cache holds it.
- Online: when a session ended right at its start, before the other player's game had connected, the other player's
  game waited a minute and then said the other player did not connect. It is now told at once, and both games
  restart.

### Notes
- Online: a new message, "This PC could not keep the session's timing. The session ended; both games restart." (and
  "The other player's PC could not keep the session's timing. ..." on the other PC). It shows when one PC falls more
  than 8 seconds behind in one frame, for example during a virus scan or another heavy program, and ends the session
  cleanly before the games could go out of sync. A hitch longer than 10 seconds can show "The other player stopped
  responding" on the other PC instead.
- Both players need 0.3.6: it does not connect to 0.3.5.

## 0.3.5 (2026-11-17)

### New
- **Volume slider.** The Esc menu's Game tab has a **Volume** slider (0 to 200 %, 100 % by default) with a Reset
  button. It sets the game's overall loudness on your PC only and acts at once. A volume changed during an online
  session is kept until the game closes. (issue #16)
- **Online matches start on the same rules for everyone.** Every online session now starts with the life gauge at
  its largest setting, Single matches at first to 3 rounds with a 60 second time limit, and Tag matches at 99 seconds.
  These are starting values only: they can still be changed in the game's Settings during the session. Your own saved
  settings are never changed.

### Fixed
- Game audio was too quiet. On stereo output (speakers or headphones) the game is now about 8 dB louder, 2.5 times
  the old level. 5.1 surround output is unchanged. (issue #16)
- The "Select a Device" pop-up on the first start showed "?" characters in place of its text, and the mouse pointer
  was hidden. The text is readable now and the pointer shows while the pop-up is open. The pop-up is in English in
  every game language.
- Online: the joining player pressing START on the title screen at the start of a session froze both games. The
  joining player's controller is now ignored on the title screen and before it; the host presses START.

### Notes
- There is now a subreddit, https://www.reddit.com/r/doa4online, for sharing feedback and finding other players to
  play with online. Bugs still go to the GitHub Issues page: https://github.com/dwreckgg/doa4-online/issues
- Online: when a session returns to the title screen later on, a press by the joining player in the instant the title
  appears can still open the menu in the host's place. Nothing freezes.
- The log now has a line at start-up with the processor's name, its cores and threads, and the PC's memory. It helps
  with slowdown reports.

## 0.3.4 (2026-11-12)

### New
- **Alpha-152 is playable.** Tick "Alpha-152 playable" in the Esc menu's Extras tab, then restart the game (the
  "Restart now" button beside it does that). It is off by default. Online, the host's setting is used for both players.
  - She takes the old RANDOM cell on character select. RANDOM moves to a new last cell, and it can now pick her.
  - She has one costume.
  - Her model is not shown on character select in an online match where the two players' DOAX2 swimsuit imports
    differ, or in Tag's second-fighter panel. She is still playable there.
  - In Team Battle her icon in the team list shows "?".

### Fixed
- Fixed a crash when a throw is the final hit (seen at the end of Ayane's story against Alpha-152).
- Pressing START and BACK together in Sparring no longer leaves streaks on the paused picture (the pause now opens one
  frame after the position reset).

## 0.3.3 (2026-11-12)

### New
- A red **Quit Game** button at the top right of the Esc menu closes the game, offline or online.
- **Paste** buttons beside the join-code field and the Reach out field in the Online tab put a copied code in.
- Discord shows **"Playing Dead or Alive 4 Online"** (with the time played) while the game runs and the Discord app is
  open. Turn it off in the Esc menu's Game tab.
- The Esc menu's text is larger in fullscreen (borderless and exclusive). In a window it keeps the old size.

### Fixed
- The game's own DOA ONLINE (Xbox Live) item on MODE SELECT can no longer be entered: it froze the game. Everything else
  on that screen works as before.
- Ctrl+V, Ctrl+C, Ctrl+X and Ctrl+A now work in the Esc menu's text fields, so a join code can be pasted.
- Spaces and line breaks copied along with a code are removed, whether it is pasted with Ctrl+V or the Paste button.
- RANDOM on character select now gives every costume the same chance. Before, COS. 1 came up far more often than the rest.

### Notes
- RANDOM includes the DOAX2 swimsuits when you imported them. In an online match where only one player has the
  swimsuits (or the two imports differ), RANDOM gives both players only the normal costumes, because a randomly picked
  swimsuit there could make the match go out of sync. Picking a swimsuit by hand works as before.

## 0.3.2 (2026-11-11)

### Fixed
- The F7 FPS counter no longer makes the game send extra frames to the screen. With F7 on, the game showed each frame
  about 3 to 4 times (about 225 presents a second on a 144-164 Hz monitor), so other FPS overlays read 120-138 fps while
  F7 read 60, and motion could look uneven. Now every frame sent to the screen is a new one: 60 a second.
- Much lower CPU use, so the CPU runs cooler. Two of the game's threads (the file loader and the main thread's wait for
  the graphics) kept a CPU core each busy at 100% the whole time, even on the title screen. They now sleep while they wait.

### CPU use, measured (same scripted fight, same PC)
- Offline fight: about 2.7 CPU cores busy before, about 0.9 after (about a third).
- Online match (host): 1.8-2.4 cores before, about 0.7 after.
- The two threads that held a full core each now use almost none.
- Temperatures were not measured; the drop in CPU use is what lowers them.

### Unchanged (checked)
- Gameplay: the same fight recorded with the change off and on gives identical game state on every one of its 6995
  frames, and online matches stay in sync.
- Input lag: pad read to the frame handed to Windows, offline 20.5 ms before and after (online test 11.2 -> 10.9 ms).
- Frame rate and loading times.

### Notes
- If the new CPU behaviour ever causes trouble, add the line `doa4_idle_waits = false` to `dead_or_alive_4.toml`
  (in the game's folder) to go back to the old behaviour.

## 0.3.1 (2026-11-11)

### New
- Language and subtitles are saved, with a dropdown in the Esc menu's Game tab.
- Exclusive fullscreen (experimental), a VSync option (off by default), and customizable video output size.
- Shorter input lag (offline about 33 -> 20 ms).
- "Update available" notice on the title screen.
- The boot intro can be skipped.

### Fixed
- The white box behind PRESS START.

### Notes
- The first start after updating rebuilds the shader cache, so it is slower once.
