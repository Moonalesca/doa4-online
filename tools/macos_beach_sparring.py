#!/usr/bin/env python3
"""Isolated Seaside Market lower beach (0x16) Sparring visual fixture.

Uses the existing test-control protocol and a disposable save copy. No guest
writes except normal pad inputs. The Training menu location is corroborated by
the Watch menu snapshot; its default Sparring submenu must be live verified.
Never accepts the upper stage or a different mode/roster as a beach result.
"""
from argparse import ArgumentParser
from collections import deque
import math
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
UP, DOWN, LEFT, RIGHT, START, A = 1, 2, 4, 8, 0x10, 0x1000
BEACH_PARENT, BEACH = 0x0E, 0x16


def stage_selection_ok(old, new):
    return old[0] == BEACH_PARENT and old[2] == 0xffffffff and new[0] == BEACH and new[1] == old[1] and new[2] == 0xffffffff


def fight_ok(stage, mode, pair, pos, *, legacy_no_mode=False):
    # Sparring active mode9, both Alpha IDs, no Tag; pad0 is the sole human.
    # Mode9's clock is static, not a basis for inferring actual Sparring.
    return (stage == BEACH and (mode == (9, 9) or (legacy_no_mode and mode is None))
            and pair and pair[:4] == (16, 16, 1, 0)
            and pair[5] == 0 and pos and pos[0] == 2 and all(map(math.isfinite, pos[1:])))


def main():
    p = ArgumentParser(description=__doc__)
    p.add_argument("--source-save", type=Path, default=ROOT / "out/macos-user-data")
    p.add_argument("--window", default="2560x1440")
    p.add_argument("--scale", type=int, choices=(1, 2, 3), default=3)
    p.add_argument("--msaa", action="store_true")
    p.add_argument("--fullscreen", action="store_true")
    p.add_argument("--legacy-no-mode", action="store_true",
                   help="Baseline binary only: permit absence of fight mode telemetry; never accept a conflicting mode")
    p.add_argument("--seconds", type=int, default=20)
    p.add_argument("--submenu", choices=("default", "left", "right", "up", "down"), default="default",
                   help="Normal Training submenu correction if default is not Sparring")
    p.add_argument("--manual-menu", action="store_true",
                   help="Pause at title for normal manual entry into Sparring character select; selection/measurement remain automated")
    p.add_argument("--warm-cache-from", type=Path, help="Copy only prior generated shader caches (path to user/cache)")
    a = p.parse_args()
    if not 5 <= a.seconds <= 180:
        p.error("--seconds must be 5–180")
    w, h = map(int, a.window.split("x"))
    work = Path(tempfile.mkdtemp(prefix="doa4-beach-sparring-"))
    data = work / "user"
    shutil.copytree(a.source_save, data, ignore=shutil.ignore_patterns("online", "doa4_save_backups"))
    if a.warm_cache_from:
        for name in ("metal", "shaders"):
            cache = a.warm_cache_from / name
            if cache.is_dir():
                shutil.copytree(cache, data / "cache" / name, dirs_exist_ok=True)
    control, log = work / "control", work / "game.log"
    env = dict(os.environ, DOA4_USER_DATA=str(data), DOA4_MAC_TEST_CONTROL=str(control),
               XE_METAL_PRESENT_METALFX="0", XE_METAL_PRESENT_MAX_PIXELS="0",
               SDL_VIDEO_MAC_FULLSCREEN_SPACES="0")
    env.pop("DOA4_MAC_TEST_DUAL_PAD", None)
    argv = [str(ROOT / "tools/run_macos.sh"), "--offline", "--apu.mute=true", "--kernel.headless=true",
            "--gpu.xenos.force_1x_msaa=" + ("false" if a.msaa else "true"),
            f"--gpu.resolution_scale_x={a.scale}", f"--gpu.resolution_scale_y={a.scale}",
            f"--ui.fullscreen={str(a.fullscreen).lower()}",
            f"--ui.window_width={w}", f"--ui.window_height={h}"]
    print(f"Test directory: {work}", flush=True)
    if a.legacy_no_mode:
        print("Legacy baseline: mode telemetry may be absent; confirm Sparring command bar in captured screenshots.", flush=True)
    seq = 0
    def command(mask=0, hold=140, delay=.65, photo=0):
        nonlocal seq
        seq += 1
        tmp = control.with_suffix(".tmp")
        tmp.write_text(f"{seq} {mask} {hold} {photo}\n")
        tmp.replace(control)
        time.sleep(delay)
        if photo == 1:
            path = Path(f"{control}.{seq}.ppm")
            until = time.monotonic() + 8
            while not path.exists() and time.monotonic() < until:
                time.sleep(.1)
            if not path.exists():
                raise RuntimeError(f"Screenshot was not produced: {path}")
            print(f"Screenshot: {path}", flush=True)

    def match(pattern, txt):
        m = re.search(pattern, txt)
        return tuple(map(int, m.groups())) if m else None

    def status():
        command(photo=4, delay=.18)
        until = time.monotonic() + 4
        while time.monotonic() < until:
            txt = log.read_text(errors="replace")
            stage = match(rf"stage status seq={seq} selected=(\d+) cursor=(\d+) exit=(\d+) active=(\d+)", txt)
            if stage:
                # The status line and remaining lines are emitted in one guest
                # action; give the logger a moment to finish this same seq.
                time.sleep(.10)
                return stage, log.read_text(errors="replace")
            time.sleep(.1)
        raise RuntimeError("Stage status could not be read")

    def cursor():
        _, txt = status()
        pat = (rf"select status seq={seq} columns=(\d+) rows=(\d+) slot=(\d+) "
               r"human=(\d+) pad=(\d+) state=(\d+) cell=(\d+) char=(\d+) committed=(\d+) limit=(\d+)")
        rows = [tuple(map(int, m)) for m in re.findall(pat, txt)]
        active = [r for r in rows if r[3:5] == (1, 0) and r[5] in (1, 2)]
        return active[0] if len(rows) == 4 and len(active) == 1 else None

    def wait_cursor(index, state):
        until = time.monotonic() + 25
        while time.monotonic() < until:
            cur = cursor()
            if cur and cur[5] == state and cur[8:10] == (index, 2):
                return cur
            time.sleep(.25)
        command(photo=1)
        raise RuntimeError(f"Expected Sparring sequential cursor {index}/2 state={state}; actual={cur}")

    def alpha(index):
        # Search actual observed cursor transitions, retaining the known
        # Alpha-152 cell22 and char ID16 verification from the prior harness.
        directions = {UP:(0,-1), DOWN:(0,1), LEFT:(-1,0), RIGHT:(1,0)}
        moves = {}
        cur = wait_cursor(index, 1)
        for _ in range(56):
            cols, rows, _, _, _, state, cell, char, _, _ = cur
            if (cell, char) == (22, 16):
                return
            if state != 1 or not (1<=cols<=16 and 1<=rows<=16 and cell<cols*rows and 22<cols*rows):
                raise RuntimeError(f"Wrong grid: {cur}")
            def dist(i):
                dx,dy = abs(i%cols-22%cols),abs(i//cols-22//cols)
                return min(dx,cols-dx)+min(dy,rows-dy)
            queue, visited, candidates = deque([(cell,())]), {cell}, []
            while queue:
                c,path = queue.popleft()
                for key,(dx,dy) in directions.items():
                    pred = ((c//cols+dy)%rows)*cols + (c%cols+dx)%cols
                    if (c,key) not in moves:
                        candidates.append((len(path)+dist(pred),len(path),dist(pred),path+(key,)))
                    else:
                        dest=moves[c,key]
                        if dest==22:
                            candidates.append((len(path),0,0,path+(key,)))
                        if dest not in visited:
                            visited.add(dest)
                            queue.append((dest,path+(key,)))
            if not candidates:
                raise RuntimeError("Alpha cell unreachable")
            key=min(candidates)[-1][0]
            command(key)
            cur=wait_cursor(index, 1)
            if cur[6]==cell:
                command(key)
                cur=wait_cursor(index,1)
            moves[cell,key]=cur[6]
        raise RuntimeError("Alpha steering exhausted")

    def roster(txt):
        return match(rf"select roster seq={seq} counts=\((\d+), (\d+)\) "
                     r"chars=\((\d+), (\d+), (\d+), (\d+)\) costumes=\((\d+), (\d+), (\d+), (\d+)\)", txt)

    def live():
        stage, txt = status()
        mode=match(rf"fight mode seq={seq} menu=(\d+) active=(\d+)",txt)
        pair=match(rf"fight fighters seq={seq} chars=\((\d+), (\d+)\) human=\((\d+), (\d+)\) time=(\d+) tag=(\d+)",txt)
        n=r"([-+\deE.]+)"
        m=re.search(rf"fight position seq={seq} phase=(\d+) heights=\({n}, {n}\) x=\({n}, {n}\) z=\({n}, {n}\)",txt)
        pos=(int(m[1]),*map(float,m.groups()[1:])) if m else None
        return stage[3],mode,pair,pos

    with log.open("w") as out:
        game=subprocess.Popen(argv,cwd=ROOT,env=env,stdout=out,stderr=subprocess.STDOUT)
        try:
            until=time.monotonic()+60
            while time.monotonic()<until:
                if game.poll() is not None:
                    raise RuntimeError("Game exited on startup")
                if "MetalFrameStats swap#256:" in log.read_text(errors="replace"):
                    break
                time.sleep(.5)
            else:
                raise RuntimeError("Title did not reach ready checkpoint")
            time.sleep(2)
            if a.manual_menu:
                input("Enter Training > Sparring character select, then press Return here: ")
            else:
                command(START, delay=2)
                for _ in range(9):
                    command(LEFT)
                command(photo=1)
                command(A,delay=2)
                if a.submenu!="default":
                    command({"left":LEFT,"right":RIGHT,"up":UP,"down":DOWN}[a.submenu])
                command(photo=1)
                command(A,delay=3)
            for index in range(2):
                alpha(index)
                command(A,delay=1.2)
                costume=wait_cursor(index,2)
                if costume[7]!=16:
                    raise RuntimeError(f"Unexpected costume character {costume}")
                if index==1:
                    command(DOWN)
                command(A,delay=1.5)
                if index==0:
                    wait_cursor(1,1)
                _,txt=status()
                r=roster(txt)
                if not r or r[:2]!=(1,1) or r[2+2*index]!=16 or r[6+2*index]==255:
                    raise RuntimeError(f"Wrong committed roster {r}")
            if r[2]!=16 or r[4]!=16:
                raise RuntimeError(f"Wrong final Alpha roster {r}")
            command(photo=1)
            until=time.monotonic()+35
            while time.monotonic()<until:
                selected,_=status()
                if selected[2]==0xffffffff:
                    break
                time.sleep(.3)
            else:
                raise RuntimeError("Stage select not reached")
            for _ in range(25):
                if selected[0] in (BEACH_PARENT,BEACH):
                    break
                command(RIGHT)
                selected,_=status()
                if selected[2]!=0xffffffff:
                    raise RuntimeError("Unexpected stage select exit")
            else:
                raise RuntimeError("Seaside Market not in carousel")
            if selected[0]==BEACH_PARENT:
                old=selected
                command(UP,delay=2)
                selected,_=status()
                if not stage_selection_ok(old,selected):
                    raise RuntimeError(f"Lower beach toggle failed: {old} -> {selected}")
            print(f"Confirmed lower Beach preview: {selected}",flush=True)
            command(photo=1)
            command(A,delay=.5)
            until=time.monotonic()+45
            while time.monotonic()<until:
                check=live()
                if check[1] and check[1]!=(9,9):
                    raise RuntimeError(f"Not Sparring: {check}")
                if fight_ok(*check, legacy_no_mode=a.legacy_no_mode):
                    break
                time.sleep(.25)
            else:
                command(photo=1)
                raise RuntimeError(f"Did not verify active Sparring beach Alpha mirror {check}")
            print(f"Verified active beach Sparring: {check}",flush=True)
            command(photo=1)
            offset=log.stat().st_size
            deadline=time.monotonic()+a.seconds
            while time.monotonic()<deadline:
                check=live()
                if not fight_ok(*check, legacy_no_mode=a.legacy_no_mode):
                    raise RuntimeError(f"Fixture changed: {check}")
                time.sleep(.6)
            end=log.stat().st_size
            command(photo=1)
            txt=log.read_bytes()[offset:end].decode(errors="replace")
            points=[float(f) for f in re.findall(r"MetalFrameStats swap#\d+: ([\d.]+) fps",txt)][1:]
            print("Beach Sparring fixture complete; no gameplay inputs after stage confirm.",flush=True)
            if points:
                print(f"{len(points)} complete windows, median={statistics.median(points):.1f}, min={min(points):.1f} FPS",flush=True)
        finally:
            if game.poll() is None:
                game.terminate()
                try: game.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    game.kill()
                    game.wait()

if __name__=="__main__":
    main()
