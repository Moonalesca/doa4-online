# DOA ONLINE two-PC test build

This is a test build of DOA4 Online for one test: two players, each on their own PC, play DOA4's own DOA ONLINE
mode (the game's Xbox Live menus) through our test server. It is not a release. Please do not pass it on.

Both players read this same page and do the same steps. The only difference is the role in the play test below:
decide between you who is **Player A (makes the room)** and who is **Player B (joins)**.

## What is in the folder

- `dead_or_alive_4.exe`, `rexruntime.dll`, `TracyClient.dll`: the program files of the test build.
- `SHA256SUMS.txt`: the SHA-256 of those three files.
- `REAL_ONLINE_TEST.md`: this page.

There is no game data in it. Each player uses their own Dead or Alive 4 game files, as with every DOA4 Online build.

## Putting it in place (each player)

1. In your DOA4 Online folder (the one with your `dead_or_alive_4.exe`), copy your current `dead_or_alive_4.exe`,
   `rexruntime.dll` and `TracyClient.dll` into a new folder, for example `before test build`, so you can go back.
2. Copy the three program files from this test build into your DOA4 Online folder, replacing those three.
3. Leave everything else in that folder as it is. Your own `dead_or_alive_4.toml` (your settings) stays yours: the
   test build reads it and does not need another one, and none comes with this build.
4. To go back after the test, copy the three files from `before test build` back.

## What this build does

- **It signs in to our test server at every start.** Nothing needs to be set for that. The server is
  doa4online.duckdns.org, port 7400 (TCP and UDP).
- **The first time it goes online, Windows may ask once whether to allow the game through the firewall.** Tick
  both Private and Public networks, then Allow. The question can hide behind the game window: press Alt+Tab to find it.
- **Your DOA ONLINE identity** is the file `<save folder>\online\identity` (where the save folder is, see below).
  The game makes it at the first start. Your grade on the server belongs to this file: a copy of it is its backup.
  Keep that copy, and keep it private: it is your sign-in.
- **Grade and progress:** your grade follows the identity file. Your money and items follow your save, as always.
- **Turning the server off:** set the environment variable `DOA4_RP` to `off` before starting the game, and it
  does not use the server. For example, in a Command Prompt opened in your DOA4 Online folder:
  `set DOA4_RP=off` and then `dead_or_alive_4.exe`.

## The save folder and the files to send back

The save folder is where the game keeps your save and shader cache. Unless you chose another folder for it, it is
`dead_or_alive_4` inside your Windows Documents folder:

    C:\Users\<your Windows user name>\Documents\dead_or_alive_4

(or `C:\Users\<your Windows user name>\OneDrive\Documents\dead_or_alive_4` when OneDrive keeps your Documents). The
game shows the exact folder: Esc menu, Game tab, under "Saves".

The test needs two files from each player, both in `<save folder>\online\`:

- `rpo.log`
- `rp_fight_hash.txt`

`rp_fight_hash.txt` starts again, empty, at every online start of the game (a start with `DOA4_RP=off` leaves it
alone). So the list below has each player copy both files to another folder before starting the game again (steps 11 and
13), and step 15 says what to send.

**Direct links test (this build):** do steps 1 to 6 below, play three matches in that room, then both close the
game and send `rpo.log` and `rp_fight_hash.txt` from `<save folder>\online\` (steps 7 to 15 are not needed for it).

## The play test, in order

1. Both players start the game and reach the main menu.
2. Both open the Esc menu's Online tab and see `DOA ONLINE test: signed in as <name> (player <number>)`.
3. Both enter DOA ONLINE.
4. Player A creates a room.
5. Player B searches, and sees Player A's room with a ping figure.
6. Player B joins the room.
7. Play three matches with retail costumes.
8. In one match, both try to pick a custom costume (if you have any): the costume select offers retail costumes
   only, and the overlay says so.
9. Player B leaves the room and joins it again.
10. Player A closes the game while in the room. After about 20 seconds Player B is alone in the room and can leave to
    the menu. Player B's old room is no longer listed; to play again, Player B creates a new room.
11. Player A, before starting the game again: copy `rpo.log` and `rp_fight_hash.txt` from
    `<save folder>\online\` to another folder (this keeps the hash lines of the matches above).
12. Player A starts the game again and enters DOA ONLINE. Both players look at a ranking board.
13. Player B, before restarting: copy `rpo.log` and `rp_fight_hash.txt` the same way. Player A: copy them again too
    (new folder, so the step 11 copy stays).
14. Both restart the game and check that their grade is still there.
15. Both close the game. Then each player sends to the player who handed out this build: the copies made at step 11
    (Player A only) and at step 13 (both players), and the current `<save folder>\online\rpo.log` (it holds step 14's
    sign-in). Do not send the current `rp_fight_hash.txt`: step 14's start emptied it. (The player who handed out the
    build keeps their own files the same way.)
