#!/usr/bin/env python3
"""Execution census for Crash Nitro Kart (GCNE7D).

Finds which functions actually run in Dolphin, through Dolphin's GDB stub:

* entry coverage: a one-shot execute breakpoint on every function entry of
  main.dol from the first instruction, and of main.rel as soon as it is
  linked, so every function entered during the session is recorded once;
* PC sampling: between breakpoint hits the CPU is interrupted every few
  milliseconds, which weights functions by CPU time;
* frame windows: every few seconds the functions entered so far are armed
  again and the ones entered within one whole game frame (counted on
  VISetNextFrameBuffer) are recorded.  A function entered in every frame
  window is "hot" (runs every frame).

Two modes:

  --auto   scripted input on a private Xvfb display: boot, menus, race.
  --play   a human plays; runs until the Dolphin window is closed and logs
           every newly entered function live.

Raw records go to <out>/samples.jsonl, the summary to <out>/report.md
(tools/census/report.py rebuilds it from samples.jsonl).

One command, play yourself:
  tools/census/census.py --play --image "/path/to/Crash Nitro Kart (USA).nkit.iso"
"""

import argparse
import json
import os
import shlex
import shutil
import subprocess
import sys
import threading
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from rsp import RSPError, REG_R3, connect_stub, handshake  # noqa: E402
from symbols import AddressSpace  # noqa: E402

# Auto mode drives pad 1 through Dolphin's "Pipe" input device: a FIFO in
# <user>/Pipes that takes lines like "PRESS A" / "RELEASE A" / "SET MAIN x y".
# It needs no window focus.
#
# How many presses the logos, title, intro and "save options" screen take
# depends on timing, so the script first presses A until a function of the
# main menu runs (UNTIL:<function>; rel:1C7A6C is a MyMenu function first
# entered when the main menu appears; A on the save screen saves).  Then
# D_DOWN A = Single Player, A = Quick Race, A = Easy, A = first track,
# A = first character; then A is held (accelerate).
DEFAULT_SCRIPT = "UNTIL:rel:1C7A6C D_DOWN A A A A A"
PIPE_BUTTONS = ("A", "B", "X", "Y", "Z", "START", "L", "R",
                "D_UP", "D_DOWN", "D_LEFT", "D_RIGHT")
FRAME_MARKER = "VISetNextFrameBuffer"
LINK = "Link"          # OSLink / OSLinkFixed -> Link(module header in r3, ...)


class Census:
    def __init__(self, rsp, space, out_path, args, proc=None):
        self.rsp = rsp
        self.space = space
        self.args = args
        self.proc = proc
        self.out = open(out_path, "w")
        self.out_dir = Path(out_path).parent
        self.out_lock = threading.Lock()
        self.t0 = time.time()
        self.samples = 0
        self.rounds = 0
        self.bps = set()        # addresses with a breakpoint in Dolphin
        self.pending = set()    # entry breakpoints not hit yet (coverage)
        self.entered = set()    # function entries known to have run
        self.logged = set()
        self.last_log = 0.0
        self.last_scan = 0.0
        self.last_new = time.time()   # last time a new function was entered
        self.rel_base = None
        self.race_t = None      # --auto: when the race (driving) started
        self.vi_addr = None     # VI retrace counter (60 per second at full speed)
        self.last_vi = 0.0
        self.vi_hist = []
        self.vi_errors = 0
        self.link = space.dol_symbol(LINK)
        self.marker = space.dol_symbol(FRAME_MARKER)

    # -- output --------------------------------------------------------
    def emit(self, kind, pc=None, **extra):
        rec = {"kind": kind, "t": round(time.time() - self.t0, 3)}
        if pc is not None:
            rec["pc"] = "0x%08x" % pc
        rec.update(extra)
        with self.out_lock:
            self.out.write(json.dumps(rec) + "\n")
            if kind != "sample":
                self.out.flush()

    def close(self):
        self.out.close()

    def _status(self, force=False):
        now = time.time()
        if force or now - self.last_log >= 10:
            self.last_log = now
            speed = "-"
            recent = [v for v in self.vi_hist if v[0] >= now - 10.5]
            if len(recent) >= 2 and recent[-1][0] > recent[0][0]:
                speed = "%.0f%%" % (100.0 * (recent[-1][1] - recent[0][1])
                                    / (recent[-1][0] - recent[0][0]) / 59.94)
            print("[%7.1fs] samples=%d (%.0f/s) entered=%d rounds=%d speed=%s rel_base=%s"
                  % (now - self.t0, self.samples,
                     self.samples / max(now - self.t0, 1e-9),
                     len(self.entered), self.rounds, speed,
                     "-" if self.rel_base is None else "%08x" % self.rel_base),
                  flush=True)

    def _log_new(self, addr):
        self.last_new = time.time()
        if not self.args.play or addr in self.logged:
            return
        self.logged.add(addr)
        fn = self.space.function_at(addr)
        unit = self.space.unit_at(addr)
        print("[%7.1fs] new %08x %-32s %-28s %s" % (
            time.time() - self.t0, addr, fn.name if fn else "?",
            unit or (fn.module if fn else "?"), self.space.decomp_state(unit)),
            flush=True)

    # -- breakpoints ---------------------------------------------------
    def bp_on(self, addr):
        if addr not in self.bps:
            self.rsp.set_bp(addr)
            self.bps.add(addr)

    def bp_off(self, addr):
        if addr in self.bps:
            self.rsp.del_bp(addr)
            self.bps.discard(addr)

    def arm_coverage(self, funcs):
        n = 0
        for f in funcs:
            if f.size and f.addr not in self.entered:
                self.bp_on(f.addr)
                self.pending.add(f.addr)
                n += 1
        print("census: armed %d entry breakpoints" % n, flush=True)

    def halt_pc(self, stopped, timeout=10):
        """Return the PC of the halted CPU.  `stopped`: a stop packet has
        just arrived; otherwise the running CPU is interrupted first.  The
        stub can repeat stop packets, so a stop packet that is not answered
        to the PC probe is taken as stale and the CPU interrupted."""
        if stopped:
            try:
                return self.rsp._drain_pc(1.0)
            except TimeoutError:
                pass
        self.rsp.interrupt()
        return self.rsp._drain_pc(timeout)

    def on_entry(self, pc):
        """A pending entry breakpoint was hit."""
        self.pending.discard(pc)
        self.bp_off(pc)
        if pc not in self.entered:
            self.entered.add(pc)
            self.emit("coverage", pc)
            self._log_new(pc)
        if pc == self.link and self.rel_base is None:
            base = self.rsp.reg(REG_R3)
            self.set_rel_base(base, "Link")

    def set_rel_base(self, base, how):
        try:
            # VIWaitForRetrace: lwz r30, -0x7BDC(r13) is retraceCount.
            self.vi_addr = self.rsp.reg(13) - 0x7BDC
        except RSPError:
            pass
        self.rel_base = base
        self.space.set_rel_base(base)
        self.emit("rel_base", base="0x%08x" % base, how=how)
        print("census: REL at %08x (.text %08x, via %s)"
              % (base, self.space.rel_text_start, how), flush=True)
        if not self.args.no_breakpoints:
            self.arm_coverage(self.space.rel_funcs)

    def resolve(self, spec):
        """'rel:<.text offset>', a hex address or a main.dol symbol name."""
        if spec.startswith("rel:"):
            return self.space.rel_text_start + int(spec[4:], 16)
        try:
            return int(spec, 16)
        except ValueError:
            return self.space.dol_symbol(spec)

    def on_sample(self, pc):
        self.samples += 1
        self.emit("sample", pc)
        fn = self.space.function_at(pc)
        if fn and fn.addr not in self.entered:
            self.entered.add(fn.addr)
            self._log_new(fn.addr)

    # -- REL fallback ----------------------------------------------------
    def scan_rel_base(self):
        """Find main.rel in guest RAM by its REL header (fallback when the
        Link breakpoint is not used).

        OSLink keeps the module header at the load address and rewrites
        the section-info offset and every section offset to absolute
        addresses (base + offset, bit 0 = executable).
        """
        import struct as _struct
        needle = _struct.pack(">3I", 0, 27, 3)  # name offset/size, version
        for addr in range(0x80000000, 0x81800000, 0x1000):
            data = self.rsp.mem(addr, 0x1000)
            i = data.find(needle)
            while i >= 0:
                if i >= 20 and i % 4 == 0:
                    base = addr + i - 20
                    try:
                        hdr = self.rsp.mem(base, 32)
                    except RSPError:
                        hdr = b""
                    if len(hdr) == 32:
                        mid, _n, _p, nsec, secinfo = _struct.unpack(">5I", hdr[:20])
                        if mid == 1 and nsec == 22 and secinfo - base == 0x4C:
                            text_off, text_size = _struct.unpack(
                                ">2I", self.rsp.mem(base + 0x4C + 3 * 8, 8))
                            text_off &= ~1
                            if text_off >= base:
                                text_off -= base
                            if text_off < 0x1000 and text_size:
                                self.set_rel_base(base, "scan")
                                return True
                i = data.find(needle, i + 1)
        return False

    # -- frame windows ---------------------------------------------------
    def frame_round(self):
        """Arm every function entered so far, run one whole game frame and
        record which of them were entered.  The CPU is halted on entry and
        on return."""
        if self.marker is None:
            return
        rsp = self.rsp
        a, b = self.marker, self.marker + 4
        cands = [f for f in self.entered if f not in self.bps and f not in (a, b)]
        for f in cands:
            self.bp_on(f)
        cand_set = set(cands)
        self.bp_on(a)
        hits = set()
        frames = 0
        ok = False
        start = time.time()
        rsp.cont()
        while time.time() - start < self.args.round_timeout:
            if rsp.wait_stop(timeout=0.5) is None:
                continue
            pc = self.halt_pc(True)
            was_pending = pc in self.pending
            if was_pending:
                self.on_entry(pc)
            if pc == a:
                # The marker stays armed: re-arm it from its second
                # instruction, since continuing on a breakpoint re-hits it.
                frames += 1
                self.bp_off(a)
                self.bp_on(b)
                if frames == 2:
                    ok = True
                    break
            elif pc == b:
                self.bp_off(b)
                self.bp_on(a)
            elif pc in cand_set or was_pending:
                self.bp_off(pc)
                hits.add(pc)
            rsp.cont()
        if not ok:
            self.halt_pc(False)
        for f in cand_set:
            self.bp_off(f)
        for m in (a, b):
            if m not in self.pending:
                self.bp_off(m)
        hits.add(a)
        self.rounds += 1
        self.emit("round", ok=ok, frames=frames, armed=len(cand_set) + 1,
                  secs=round(time.time() - start, 3),
                  hits=["0x%08x" % h for h in sorted(hits)])

    # -- main loop -------------------------------------------------------
    def run(self, duration):
        """Sample until `duration` seconds pass or the game exits.  The CPU
        is halted on entry (right after the stub handshake)."""
        rsp = self.rsp
        args = self.args
        if not args.no_breakpoints:
            self.arm_coverage(self.space.dol_funcs)
        end = time.time() + duration if duration else None
        # --auto: frame windows only once the race runs (they slow the game
        # down, and menu frames are not what "hot" is about).
        race_gated = args.rounds_after is None and args.auto and args.drive
        next_round = time.time() + (args.rounds_after or 0.0)
        rsp.cont()
        try:
            while end is None or time.time() < end:
                if self.proc is not None and self.proc.poll() is not None:
                    break
                stopped = rsp.wait_stop(timeout=args.interval) is not None
                pc = self.halt_pc(stopped)
                if pc in self.pending:
                    self.on_entry(pc)
                if not stopped:
                    self.on_sample(pc)
                now = time.time()
                if self.vi_addr and now - self.last_vi >= 1.0:
                    self.last_vi = now
                    try:
                        n = self.rsp.u32(self.vi_addr)
                        self.emit("vi", n=n)
                        self.vi_hist.append((now, n))
                        self.vi_errors = 0
                    except (RSPError, ValueError) as exc:
                        # The odd read fails (a stale stop reply); give up
                        # only when it keeps failing.
                        self.vi_errors += 1
                        if self.vi_errors == 1:
                            print("census: VI counter read failed: %s" % exc, flush=True)
                        if self.vi_errors >= 10:
                            self.vi_addr = None
                if (self.rel_base is None and (args.no_breakpoints or now - self.t0 > 60)
                        and now - self.last_scan > 15):
                    self.last_scan = now
                    self.scan_rel_base()
                if (not args.no_breakpoints and args.round_every > 0
                        and self.rel_base is not None and now >= next_round
                        and (not race_gated or (self.race_t is not None
                                                and now >= self.race_t + 15))):
                    self.frame_round()
                    next_round = time.time() + args.round_every
                rsp.cont()
                self._status()
        except KeyboardInterrupt:
            pass
        except (RSPError, TimeoutError, OSError) as exc:
            if self.proc is None or self.proc.poll() is None:
                import traceback
                traceback.print_exc()
                print("census: stopped: %s" % exc, flush=True)
        self._status(force=True)


def find_repo():
    p = Path(__file__).resolve()
    for parent in p.parents:
        if (parent / "configure.py").exists() and (parent / "config").exists():
            return parent
    return Path.cwd()


def detect_dolphin(iso, user_dir, out_dir):
    if os.environ.get("CENSUS_DOLPHIN"):
        return shlex.split(os.environ["CENSUS_DOLPHIN"])
    if shutil.which("flatpak"):
        app = os.environ.get("CENSUS_FLATPAK_APP", "org.DolphinEmu.dolphin-emu")
        if subprocess.run(["flatpak", "info", app], capture_output=True).returncode == 0:
            cmd = ["flatpak", "run"]
            dirs = {str(Path(iso).resolve().parent), str(Path(user_dir).resolve()),
                    str(Path(out_dir).resolve())}
            for d in sorted(dirs):
                cmd += ["--filesystem=" + d]
            return cmd + [app]
    return ["dolphin-emu"]


def start_xvfb():
    """Start a private Xvfb display; return (display, process)."""
    for n in range(90, 200):
        if not Path("/tmp/.X11-unix/X%d" % n).exists() and \
                not Path("/tmp/.X%d-lock" % n).exists():
            proc = subprocess.Popen(["Xvfb", ":%d" % n, "-screen", "0", "1280x720x24"],
                                    stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            for _ in range(50):
                if Path("/tmp/.X11-unix/X%d" % n).exists():
                    return ":%d" % n, proc
                time.sleep(0.1)
            proc.kill()
    raise SystemExit("census: could not start Xvfb")


DEBUG_WIDGETS = ("code", "registers", "threads", "watch", "breakpoints", "memory",
                 "network", "jit", "assembler")


def hide_debugger_widgets(qt_ini):
    """Set debugger/show*=false in Dolphin's Qt.ini, keeping other keys."""
    lines = qt_ini.read_text().splitlines() if qt_ini.exists() else []
    out, section = [], None
    for line in lines:
        if line.startswith("["):
            section = line.strip()
        elif section == "[debugger]" and line.startswith("show"):
            continue
        out.append(line)
    keys = ["show%s=false" % w for w in DEBUG_WIDGETS]
    if "[debugger]" in out:
        i = out.index("[debugger]") + 1
        out[i:i] = keys
    else:
        out += ["", "[debugger]"] + keys
    qt_ini.parent.mkdir(parents=True, exist_ok=True)
    qt_ini.write_text("\n".join(out) + "\n")



def launch(args, user_dir, out_dir, socket_path):
    cmd = detect_dolphin(args.image, user_dir, out_dir) + [
        "-u", str(user_dir),
        "-e", str(args.image),
        "-v", args.backend,
        "-C", "Dolphin.Interface.SkipNKitWarning=True",
        "-C", "Dolphin.Analytics.PermissionAsked=True",
        "-C", "Dolphin.Interface.ConfirmStop=False",
        "-C", "Dolphin.General.GDBSocket=%s" % socket_path,
    ]
    if args.auto:
        # The pipe pad must be read while the (hidden) window has no focus.
        cmd += ["-C", "Dolphin.Input.BackgroundInput=True"]
    if not args.no_breakpoints:
        # Without it the JIT compiles no breakpoint checks.  Debug mode also
        # shows the code widget, which refreshes on every pause: that makes
        # sampling crawl and soon deadlocks Dolphin, so hide it (this is the
        # census' own user directory).
        cmd += ["-C", "Dolphin.Interface.DebugModeEnabled=True"]
        hide_debugger_widgets(Path(user_dir) / "Config" / "Qt.ini")
    cmd += shlex.split(args.dolphin_args)
    env = dict(os.environ)
    if args.display:
        env["DISPLAY"] = args.display
    print("census: launching:", " ".join(shlex.quote(c) for c in cmd), flush=True)
    return subprocess.Popen(cmd, env=env, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL)


class PadPipe:
    """GameCube pad 1 driven through a Dolphin "Pipe" input device."""

    NAME = "census"

    def __init__(self, user_dir):
        pipes = Path(user_dir) / "Pipes"
        pipes.mkdir(parents=True, exist_ok=True)
        path = pipes / self.NAME
        if path.exists():
            path.unlink()
        os.mkfifo(path)
        # Read-write so the open does not wait for Dolphin; Dolphin reads it
        # without blocking.
        self.fd = os.open(path, os.O_RDWR | os.O_NONBLOCK)
        self.lock = threading.Lock()

    @classmethod
    def write_config(cls, user_dir):
        lines = ["[GCPad1]", "Device = Pipe/0/%s" % cls.NAME]
        for name, tok in (("Buttons/A", "A"), ("Buttons/B", "B"), ("Buttons/X", "X"),
                          ("Buttons/Y", "Y"), ("Buttons/Z", "Z"), ("Buttons/Start", "START"),
                          ("D-Pad/Up", "D_UP"), ("D-Pad/Down", "D_DOWN"),
                          ("D-Pad/Left", "D_LEFT"), ("D-Pad/Right", "D_RIGHT"),
                          ("Triggers/L", "L"), ("Triggers/R", "R")):
            lines.append("%s = `Button %s`" % (name, tok))
        lines += ["Triggers/L-Analog = `Button L`", "Triggers/R-Analog = `Button R`",
                  "Main Stick/Up = `Axis MAIN Y +`", "Main Stick/Down = `Axis MAIN Y -`",
                  "Main Stick/Left = `Axis MAIN X -`", "Main Stick/Right = `Axis MAIN X +`",
                  "Main Stick/Modifier/Range = 50.0"]
        cfg = Path(user_dir) / "Config"
        cfg.mkdir(parents=True, exist_ok=True)
        (cfg / "GCPadNew.ini").write_text("\n".join(lines) + "\n")

    def send(self, line):
        with self.lock:
            os.write(self.fd, (line + "\n").encode())

    def tap(self, button, secs=0.15):
        self.send("PRESS " + button)
        time.sleep(secs)
        self.send("RELEASE " + button)

    def stick(self, x, y=0.5):
        self.send("SET MAIN %.2f %.2f" % (x, y))

    def close(self):
        os.close(self.fd)


def copy_user_pad_config(user_dir):
    """--play: use the player's own pad mapping (read only; copied into the
    census' private user directory)."""
    for src in (Path.home() / ".var/app/org.DolphinEmu.dolphin-emu/config/dolphin-emu",
                Path(os.environ.get("XDG_CONFIG_HOME", Path.home() / ".config")) / "dolphin-emu"):
        if (src / "GCPadNew.ini").exists():
            dst = Path(user_dir) / "Config"
            dst.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src / "GCPadNew.ini", dst / "GCPadNew.ini")
            print("census: pad mapping copied from %s" % src, flush=True)
            return
    print("census: no Dolphin pad mapping found; Dolphin's keyboard defaults apply",
          flush=True)


def screenshot(args, out_dir, name):
    """Grab the private display (--shots; needs a renderer, not Null)."""
    if not args.shots:
        return
    shots = Path(out_dir) / "shots"
    shots.mkdir(exist_ok=True)
    subprocess.run(["ffmpeg", "-loglevel", "error", "-f", "x11grab",
                    "-video_size", "1280x720", "-i", args.display, "-frames:v", "1",
                    "-y", str(shots / ("%s.png" % name))],
                   capture_output=True)


def input_thread(args, stop, census, pad):
    """Scripted pad input (auto mode).

    Breakpoints slow the boot down by an amount that varies, so presses are
    not timed: each one waits until no new function has been entered for
    --key-quiet seconds (the game waits for input), and at least --key-delay
    seconds after the previous one.  A or START that gets no reaction (no
    new function within --key-retry seconds) is pressed again: screens
    ignore input while they fade in.  After the script, A is held and the
    kart is steered, hops and fires items in a fixed pseudo-random pattern
    until the run ends."""
    import random
    if stop.wait(args.key_start):
        return

    def wait_quiet():
        waited = 0.0
        while (time.time() - census.last_new < args.key_quiet
               and waited < args.key_max_wait):
            if stop.wait(0.25):
                return False
            waited += 0.25
        return True

    for button in args.script.split():
        if button.startswith("UNTIL:"):
            spec = button[6:]
            while spec.startswith("rel:") and census.rel_base is None:
                if stop.wait(0.5):
                    return
            target = census.resolve(spec)
            if target is None:
                print("census: %s: unknown function, skipped" % button, flush=True)
                continue
            for _ in range(args.until_tries):
                if target in census.entered or not wait_quiet():
                    break
                el = time.time() - census.t0
                screenshot(args, census.out_dir, "%06.1f-A" % el)
                pressed = time.time()
                pad.tap("A")
                census.emit("key", key="A", until=spec)
                print("[%7.1fs] pad A (until %s)" % (el, spec), flush=True)
                if stop.wait(args.key_delay):
                    return
                while (census.last_new < pressed and target not in census.entered
                       and time.time() - pressed < args.key_retry):
                    if stop.wait(0.25):
                        return
            if target not in census.entered:
                print("census: %s never ran; the script is lost, driving anyway"
                      % spec, flush=True)
            continue
        if button not in PIPE_BUTTONS:
            print("census: unknown pad button %r skipped" % button, flush=True)
            continue
        if not wait_quiet():
            return
        for attempt in range(args.key_tries if button in ("A", "START") else 1):
            el = time.time() - census.t0
            screenshot(args, census.out_dir, "%06.1f-%s" % (el, button))
            pressed = time.time()
            pad.tap(button)
            census.emit("key", key=button, attempt=attempt + 1)
            print("[%7.1fs] pad %s%s" % (el, button,
                                       "" if attempt == 0 else " (again)"), flush=True)
            if stop.wait(args.key_delay):
                return
            while census.last_new < pressed and time.time() - pressed < args.key_retry:
                if stop.wait(0.25):
                    return
            if census.last_new >= pressed:
                break
    if not args.drive:
        return
    census.race_t = time.time()
    census.emit("race")
    print("[%7.1fs] pad: driving (A held)" % (time.time() - census.t0), flush=True)
    pad.send("PRESS A")
    rng = random.Random(1)
    actions = ("left", "right", "left", "right", "hop", "X", "Y", "L", "B")
    next_shot = time.time()
    while not stop.wait(1.5):
        if time.time() >= next_shot:
            next_shot += 30
            screenshot(args, census.out_dir, "%06.1f-race" % (time.time() - census.t0))
        act = rng.choice(actions)
        if act in ("left", "right"):
            pad.stick(0.0 if act == "left" else 1.0)
            stop.wait(0.4 + rng.random())
            pad.stick(0.5)
        elif act == "hop":
            # Hop and power-slide.
            pad.stick(rng.choice((0.0, 1.0)))
            pad.send("PRESS R")
            stop.wait(1.0)
            pad.send("RELEASE R")
            pad.stick(0.5)
        elif act == "B":
            # Brake/reverse briefly, which also gets the kart off a wall.
            pad.send("RELEASE A")
            pad.send("PRESS B")
            pad.stick(rng.choice((0.0, 1.0)))
            stop.wait(1.0)
            pad.send("RELEASE B")
            pad.stick(0.5)
            pad.send("PRESS A")
        else:
            pad.tap(act)
    pad.send("RELEASE A")


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", required=True,
                    help="GameCube image of GCNE7D (ISO or NKit ISO)")
    ap.add_argument("--repo", default=str(find_repo()))
    ap.add_argument("--out", default="/var/tmp/cnk-census/run",
                    help="output directory (outside the repo)")
    ap.add_argument("--user-dir", default=None,
                    help="Dolphin user dir (default: <out>/dolphin-user)")
    ap.add_argument("--dolphin-args", default="", help="extra Dolphin arguments")
    ap.add_argument("--backend", default=None,
                    help="video backend (default: Null for --auto, OGL for --play)")
    ap.add_argument("--display", default=None,
                    help="X display (default: $DISPLAY for --play, a private Xvfb for --auto)")
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--play", action="store_true",
                      help="human plays; run until Dolphin is closed")
    mode.add_argument("--auto", action="store_true",
                      help="scripted pad input up to a race, on a private Xvfb")
    ap.add_argument("--duration", type=float, default=None,
                    help="seconds to run (default: until Dolphin exits; --auto: 300)")
    ap.add_argument("--interval", type=float, default=0.004,
                    help="seconds between PC samples")
    ap.add_argument("--no-breakpoints", action="store_true",
                    help="PC sampling only: no entry coverage, no frame windows")
    ap.add_argument("--round-every", type=float, default=None,
                    help="seconds between frame windows (0 = none; default 20 for "
                    "--auto, 0 for --play: a window stalls the game for seconds)")
    ap.add_argument("--rounds-after", type=float, default=None,
                    help="no frame windows before this many seconds "
                    "(default: --auto, 15 s into the race; --play, once the REL is loaded)")
    ap.add_argument("--round-timeout", type=float, default=30.0)
    ap.add_argument("--script", default=DEFAULT_SCRIPT,
                    help="pad buttons pressed in order (--auto): "
                    + " ".join(PIPE_BUTTONS) + ", or UNTIL:<function> to press A "
                    "until that function runs (rel:<.text offset>, address or DOL name)")
    ap.add_argument("--key-start", type=float, default=10.0)
    ap.add_argument("--key-delay", type=float, default=2.0,
                    help="minimum seconds between presses")
    ap.add_argument("--key-quiet", type=float, default=3.0,
                    help="press the next button once no new function ran for this long")
    ap.add_argument("--key-max-wait", type=float, default=40.0)
    ap.add_argument("--key-retry", type=float, default=12.0,
                    help="press A/START again when no new function ran for this long")
    ap.add_argument("--key-tries", type=int, default=4)
    ap.add_argument("--until-tries", type=int, default=25,
                    help="most A presses for an UNTIL:<function> step")
    ap.add_argument("--shots", action="store_true",
                    help="--auto: screenshots in <out>/shots before each press and "
                    "every 30 s of the race (use --backend OGL)")
    ap.add_argument("--no-drive", dest="drive", action="store_false",
                    help="--auto: do not drive after the script")
    ap.add_argument("--keyboard", action="store_true",
                    help="--play: keep Dolphin's keyboard defaults instead of "
                    "copying your own pad mapping")
    args = ap.parse_args()

    if args.duration is None:
        args.duration = 300.0 if args.auto else 0.0
    if args.round_every is None:
        args.round_every = 20.0 if args.auto else 0.0
    if args.backend is None:
        args.backend = "Null" if args.auto else "OGL"
    out_dir = Path(args.out).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    user_dir = Path(args.user_dir) if args.user_dir else out_dir / "dolphin-user"
    user_dir.mkdir(parents=True, exist_ok=True)

    xvfb = None
    if args.auto and not args.display:
        args.display, xvfb = start_xvfb()
        print("census: Xvfb on %s" % args.display, flush=True)

    pad = None
    if args.auto:
        PadPipe.write_config(user_dir)
        pad = PadPipe(user_dir)
    elif not args.keyboard:
        copy_user_pad_config(user_dir)
    space = AddressSpace(args.repo)
    socket_path = out_dir / "gdb.sock"
    try:
        socket_path.unlink()
    except FileNotFoundError:
        pass
    proc = launch(args, user_dir, out_dir, str(socket_path))
    stop = threading.Event()
    try:
        rsp = connect_stub(path=str(socket_path), timeout=180)
        print("census: connected to GDB stub", flush=True)
        handshake(rsp)
        census = Census(rsp, space, out_dir / "samples.jsonl", args, proc)
        census.emit("start", mode="play" if args.play else "auto",
                    backend=args.backend, interval=args.interval,
                    breakpoints=not args.no_breakpoints,
                    round_every=args.round_every)
        if args.auto:
            threading.Thread(target=input_thread, args=(args, stop, census, pad),
                             daemon=True).start()
        census.run(args.duration)
        census.emit("end", samples=census.samples, entered=len(census.entered),
                    rounds=census.rounds)
        census.close()
        rsp.close()
    finally:
        stop.set()
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(10)
            except subprocess.TimeoutExpired:
                proc.kill()
        # flatpak/bwrap do not always pass the signal on to Dolphin.
        subprocess.run(["pkill", "-f", "-u", str(os.getuid()), "dolphin-emu.*-u %s" % user_dir],
                       capture_output=True)
        if xvfb is not None:
            xvfb.terminate()
        if pad is not None:
            pad.close()

    from report import build_report
    build_report(out_dir, AddressSpace(args.repo))


if __name__ == "__main__":
    main()
