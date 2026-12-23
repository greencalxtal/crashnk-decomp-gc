#!/usr/bin/env python3
"""Boot a built main.dol + main.rel in Dolphin and drive it to a race.

The build is put on a copy of the extracted disc (hard links to an
extracted retail tree, with sys/main.dol and files/main.rel replaced), and
Dolphin boots that directory with its own user directory, a private Xvfb
display and pad 1 on a Pipe input device (tools/census).  Through the GDB
stub the run watches for:

* crash: a breakpoint on __OSUnhandledException (MMU emulation is on, so a
  bad access raises a DSI as on hardware), OSPanic and PPCHalt.  The
  exception context, a stack backtrace and the units of every frame are
  recorded;
* hang: a heartbeat breakpoint on VISetNextFrameBuffer is armed every few
  seconds; no game frame for --hang-secs is a hang (the PCs it spins on are
  sampled);
* progress: milestone functions (REL linked, main menu, track loaded, race
  running) and, with --coverage, every function entered (one-shot entry
  breakpoints), so the Equivalent units exercised by a passing run are known.

    tools/runtest/run.py --build build/GCNE7D --out /var/tmp/cnk-rv/runs/x

Writes <out>/result.json (verdict pass / crash / hang / stuck / error),
<out>/log.txt, <out>/entered.txt (with --coverage) and screenshots in
<out>/shots (OGL backend only).
"""

import signal
import argparse
import json
import os
import random
import shutil
import struct
import subprocess
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "census"))
sys.path.insert(0, str(HERE))

from rsp import RSPError, connect_stub, handshake  # noqa: E402
from census import (PadPipe, detect_dolphin, hide_debugger_widgets,  # noqa: E402
                    start_xvfb)
from buildsyms import BuiltSpace  # noqa: E402

REPO = HERE.parent.parent
DEFAULT_DISC = "/var/tmp/cnk-rv/disc-retail"

CRASH_FUNCS = ("__OSUnhandledException", "OSPanic", "PPCHalt")
FRAME_MARKER = "VISetNextFrameBuffer"
RETRACE_COUNT = "lbl_802976A4"   # VI.c retraceCount
LINK = "Link"

# Milestones, in order.  `rel:` = retail REL .text offset (see docs/CENSUS.md).
MILESTONES = [
    ("rel_linked", LINK),
    ("booted", "rel:48A88"),      # late boot, after meta registration
    ("main_menu", "rel:1C7A6C"),      # MyMenu* function, main menu shown
    ("track", "rel:9F0C0"),           # kart physics: the race scene runs (intro, countdown)
    ("race", "rel:247BC"),            # player kart input: the race has started
]
# Pad script up to the race: A until the main menu, then Single Player ->
# Quick Race -> Easy -> first track -> first character (tools/census).
SCRIPT = "UNTIL:main_menu D_DOWN A A A A A"


def make_disc(disc_src, dol, rel, dest):
    """Hard-link copy of the extracted disc with our main.dol / main.rel.
    The replaced files are unlinked first, so the source tree is never
    written through a hard link."""
    dest = Path(dest)
    if dest.exists():
        shutil.rmtree(dest)
    subprocess.run(["cp", "-al", str(disc_src), str(dest)], check=True)
    for src, rel_path in ((dol, "sys/main.dol"), (rel, "files/main.rel")):
        target = dest / rel_path
        target.unlink()
        shutil.copyfile(src, target)
    return dest


def write_logger_ini(user_dir):
    cfg = Path(user_dir) / "Config"
    cfg.mkdir(parents=True, exist_ok=True)
    (cfg / "Logger.ini").write_text(
        "[Options]\nVerbosity = 2\nWriteToFile = True\nWriteToConsole = False\n"
        "WriteToWindow = False\n[Logs]\nOSREPORT = True\nOSREPORT_HLE = True\n"
        "MI = True\nPOWERPC = True\nCORE = True\nDVD = True\nBOOT = True\n")


class Runner:
    def __init__(self, args, space, rsp, proc, out_dir, log):
        self.args = args
        self.space = space
        self.rsp = rsp
        self.proc = proc
        self.out_dir = out_dir
        self.log = log
        self.t0 = time.time()
        self.bps = set()
        self.pending = set()      # one-shot coverage breakpoints
        self.entered = set()
        self.entered_t = {}
        self.last_new = time.time()
        self.crash_bps = {}
        self.milestones = {}      # name -> time
        self.milestone_addr = {}  # addr -> name (resolved once the REL is in)
        self.hb_addr = space.symbol(FRAME_MARKER)
        self.hb_armed = False
        self.hb_armed_at = 0.0
        self.hb_armed_vi = 0
        self.vi_addr = None       # VI retrace counter: emulated time
        self.hb_next = 0.0
        self.last_periodic = 0.0
        self.last_status = time.time()
        self.last_frame = None
        self.frames = 0
        self.verdict = None
        self.detail = {}
        self.race_t = None
        self.rel_linked = False
        self.lock = threading.Lock()

    def el(self):
        return time.time() - self.t0

    def say(self, msg):
        line = "[%7.1fs] %s" % (self.el(), msg)
        print(line, flush=True)
        self.log.write(line + "\n")
        self.log.flush()

    # -- breakpoints -----------------------------------------------------
    def bp_on(self, addr):
        if addr not in self.bps:
            self.rsp.set_bp(addr)
            self.bps.add(addr)

    def bp_off(self, addr):
        if addr in self.bps:
            self.rsp.del_bp(addr)
            self.bps.discard(addr)

    def arm(self, funcs):
        n = 0
        for f in funcs:
            if f.addr not in self.entered and f.addr not in self.bps:
                self.bp_on(f.addr)
                self.pending.add(f.addr)
                n += 1
        return n

    def resolve_milestones(self):
        for name, spec in MILESTONES:
            if name in self.milestones:
                continue
            if spec.startswith("rel:") and not self.rel_linked:
                continue
            addr = self.space.resolve(spec)
            if addr is None:
                self.say("milestone %s: %s not found" % (name, spec))
                continue
            if addr not in self.milestone_addr:
                self.milestone_addr[addr] = name
                if addr in self.entered:
                    self.hit_milestone(name)
                else:
                    self.bp_on(addr)

    def hit_milestone(self, name):
        if name not in self.milestones:
            self.milestones[name] = round(self.el(), 1)
            self.say("milestone %s" % name)
            self.screenshot(name)

    # -- crash -----------------------------------------------------------
    def read_cstr(self, addr, limit=200):
        try:
            data = self.rsp.mem(addr, limit)
        except (RSPError, ValueError):
            return None
        return data.split(b"\0", 1)[0].decode("latin-1")

    def backtrace(self, sp, first=()):
        pcs = list(first)
        for _ in range(24):
            if not (0x80000000 <= sp < 0x81800000):
                break
            try:
                back, = struct.unpack(">I", self.rsp.mem(sp, 4))
                if not (0x80000000 <= back < 0x81800000) or back <= sp:
                    break
                lr, = struct.unpack(">I", self.rsp.mem(back + 4, 4))
            except (RSPError, ValueError):
                break
            pcs.append(lr)
            sp = back
        return pcs

    def on_crash(self, pc, name):
        d = {"hook": name}
        try:
            regs = {r: self.rsp.reg(r) for r in (1, 3, 4, 5, 6)}
        except RSPError:
            regs = {}
        if name == "__OSUnhandledException" and 4 in regs:
            d["exception"] = regs[3] & 0xFF
            ctx = regs[4]
            try:
                raw = self.rsp.mem(ctx, 0x1A0)
                gpr = struct.unpack(">32I", raw[:0x80])
                lr, ctr = struct.unpack(">2I", raw[0x84:0x8C])
                srr0, srr1 = struct.unpack(">2I", raw[0x198:0x1A0])
                d["srr0"] = self.space.describe(srr0)
                d["lr"] = self.space.describe(lr)
                d["gpr"] = ["%08x" % g for g in gpr]
                bt = self.backtrace(gpr[1], (srr0, lr))
            except (RSPError, ValueError) as exc:
                d["error"] = str(exc)
                bt = []
        else:
            if name == "OSPanic" and 3 in regs:
                d["file"] = self.read_cstr(regs[3])
                d["line"] = regs[4]
                d["fmt"] = self.read_cstr(regs[5])
            bt = self.backtrace(regs.get(1, 0), (pc,))
        d["backtrace"] = [self.space.describe(p) for p in bt]
        units = []
        for p in bt:
            u = self.space.unit_of(self.space.function_at(p))
            if u in self.space.ours and u not in units:
                units.append(u)
        d["ours_in_backtrace"] = units
        self.verdict = "crash"
        self.detail = d
        self.say("CRASH in %s: %s" % (name, json.dumps(d, indent=1)))
        self.screenshot("crash")

    # -- hang ------------------------------------------------------------
    def sample_spin(self, n=40):
        """Where the CPU is while no frame comes: a PC histogram."""
        hist = {}
        for _ in range(n):
            self.rsp.cont()
            time.sleep(0.05)
            pc = self.halt_pc(False)
            f = self.space.function_at(pc)
            key = "%s (%s)" % (f.name, self.space.unit_of(f)) if f else "%08x" % pc
            hist[key] = hist.get(key, 0) + 1
        return sorted(hist.items(), key=lambda kv: -kv[1])[:10]

    def halt_pc(self, stopped, timeout=10):
        if stopped:
            try:
                return self.rsp._drain_pc(1.0)
            except TimeoutError:
                pass
        self.rsp.interrupt()
        return self.rsp._drain_pc(timeout)

    # -- screenshots -----------------------------------------------------
    def screenshot(self, name):
        if not self.args.shots:
            return
        shots = self.out_dir / "shots"
        shots.mkdir(exist_ok=True)
        subprocess.run(["ffmpeg", "-loglevel", "error", "-f", "x11grab",
                        "-video_size", "1280x720", "-i", self.args.display,
                        "-frames:v", "1", "-y",
                        str(shots / ("%06.1f-%s.png" % (self.el(), name)))],
                       capture_output=True)

    # -- main loop -------------------------------------------------------
    def run(self):
        args, rsp, space = self.args, self.rsp, self.space
        for name in CRASH_FUNCS:
            a = space.symbol(name)
            if a is not None:
                self.crash_bps[a] = name
                self.bp_on(a)
        self.link_addr = space.symbol(LINK)
        if self.link_addr:
            self.bp_on(self.link_addr)
        self.resolve_milestones()
        if args.coverage:
            n = self.arm(space.dol_funcs)
            self.say("armed %d DOL entry breakpoints" % n)
        end = self.t0 + args.timeout
        self.last_frame = time.time()
        rsp.cont()
        while self.verdict is None:
            now = time.time()
            if self.proc.poll() is not None:
                self.verdict, self.detail = "error", {"why": "Dolphin exited"}
                break
            if now > end:
                self.verdict = "stuck"
                self.detail = {"why": "timeout before the end of the scenario",
                               "last_milestone": max(self.milestones, key=self.milestones.get)
                               if self.milestones else None}
                break
            if args.goal != "race" and args.goal in self.milestones:
                self.verdict = "pass"
                break
            if self.race_t is not None and now - self.race_t >= args.race_secs:
                self.verdict = "pass"
                break
            stopped = rsp.wait_stop(timeout=0.25) is not None
            pc = self.halt_pc(stopped)
            if stopped:
                self.on_stop(pc)
            # Periodic work, with the CPU halted, also while breakpoints
            # keep stopping it (a boot hits thousands of entries).
            if self.verdict is None and time.time() - self.last_periodic >= 0.5:
                self.last_periodic = time.time()
                self.periodic(pc)
            if self.verdict is None:
                rsp.cont()

    def on_stop(self, pc):
        if pc in self.crash_bps:
            self.on_crash(pc, self.crash_bps[pc])
            return
        if pc == self.hb_addr and self.hb_armed:
            self.hb_armed = False
            self.frames += 1
            self.last_frame = time.time()
            if pc not in self.pending and pc not in self.milestone_addr:
                self.bp_off(pc)
        if pc in self.pending:
            self.pending.discard(pc)
            self.bp_off(pc)
            if pc not in self.entered:
                self.entered.add(pc)
                self.entered_t[pc] = round(self.el(), 2)
                self.last_new = time.time()
        if pc == self.link_addr and not self.rel_linked:
            base = self.rsp.reg(3)
            self.space.set_rel_base(base)
            self.rel_linked = True
            self.bp_off(pc)
            self.say("REL at %08x" % base)
            self.hit_milestone("rel_linked")
            self.resolve_milestones()
            if self.args.coverage:
                self.say("armed %d REL entry breakpoints" % self.arm(self.space.rel_funcs))
        if pc in self.milestone_addr:
            name = self.milestone_addr[pc]
            if pc not in self.pending:
                self.bp_off(pc)
            self.entered.add(pc)
            self.last_new = time.time()
            self.hit_milestone(name)

    def retraces(self):
        """VI retrace count (60 per emulated second), or None."""
        if self.vi_addr is None:
            # retraceCount (VI.c), lbl_802976A4 in retail; read in
            # VIWaitForRetrace.  Its address in this build comes from the ELF.
            self.vi_addr = self.space.dol_data.get(RETRACE_COUNT)
            if self.vi_addr is None:
                return None
        try:
            return self.rsp.u32(self.vi_addr)
        except (RSPError, ValueError):
            return None

    def periodic(self, pc):
        now = time.time()
        vi = self.retraces()
        if now - self.last_status >= 30:
            self.last_status = now
            self.say("status: frames=%d entered=%d vi=%s" % (self.frames, len(self.entered), vi))
        if self.hb_addr and not self.hb_armed and now >= self.hb_next:
            self.bp_on(self.hb_addr)
            self.hb_armed = True
            self.hb_armed_at = now
            self.hb_armed_vi = vi
            self.hb_next = now + 2.0
        # The heartbeat is armed every 2 s and disarmed by the next game
        # frame.  Armed and not hit for --hang-secs of emulated time (VI
        # retraces, so a loaded host does not count) is a hang; so is
        # --hang-wall seconds of wall time (no retrace either: interrupts off).
        if not self.hb_armed:
            return
        if self.hb_armed_vi is None:
            self.hb_armed_vi = vi
        emu = None
        if vi is not None and self.hb_armed_vi is not None:
            emu = (vi - self.hb_armed_vi) / 59.94
            if not 0 <= emu < 3600:
                emu = None
        if (emu is not None and emu > self.args.hang_secs) or \
                now - self.hb_armed_at > self.args.hang_wall:
            spin = self.sample_spin()
            self.verdict = "hang"
            self.detail = {"why": "no VISetNextFrameBuffer for %.0f s emulated, %.0f s wall"
                           % (emu or 0, now - self.hb_armed_at),
                           "spin": spin,
                           "last_milestone": max(self.milestones, key=self.milestones.get)
                           if self.milestones else None}
            self.say("HANG: %s" % json.dumps(self.detail, indent=1))
            self.screenshot("hang")


def input_thread(args, stop, runner, pad):
    """Pad script (tools/census input_thread, simplified)."""
    if stop.wait(args.key_start):
        return

    def wait_quiet(quiet=args.key_quiet, max_wait=40.0):
        waited = 0.0
        while time.time() - runner.last_new < quiet and waited < max_wait:
            if stop.wait(0.25):
                return False
            waited += 0.25
        return True

    for button in SCRIPT.split():
        if button.startswith("UNTIL:"):
            target = button[6:]
            for _ in range(30):
                if target in runner.milestones or not wait_quiet():
                    break
                if target in runner.milestones:
                    break
                runner.screenshot("A")
                pad.tap("A")
                runner.say("pad A (until %s)" % target)
                if stop.wait(args.key_delay):
                    return
                pressed = time.time()
                while (runner.last_new < pressed and target not in runner.milestones
                       and time.time() - pressed < 12):
                    if stop.wait(0.25):
                        return
            # The screen reached by UNTIL fades in; let it settle.
            if stop.wait(args.key_quiet):
                return
            continue
        if not wait_quiet():
            return
        for attempt in range(4 if button == "A" else 1):
            runner.screenshot(button)
            pressed = time.time()
            pad.tap(button)
            runner.say("pad %s%s" % (button, "" if attempt == 0 else " (again)"))
            if stop.wait(args.key_delay):
                return
            while runner.last_new < pressed and time.time() - pressed < 12:
                if stop.wait(0.25):
                    return
            if runner.last_new >= pressed:
                break
    # Hold A until the race milestone, then drive.
    pad.send("PRESS A")
    while "race" not in runner.milestones:
        if stop.wait(0.5):
            return
    runner.race_t = time.time()
    runner.say("driving")
    rng = random.Random(1)
    actions = ("left", "right", "left", "right", "hop", "X", "Y", "L", "B")
    next_shot = time.time() + 10
    while not stop.wait(1.5):
        if time.time() >= next_shot:
            next_shot += 20
            runner.screenshot("race")
        act = rng.choice(actions)
        if act in ("left", "right"):
            pad.stick(0.0 if act == "left" else 1.0)
            stop.wait(0.4 + rng.random())
            pad.stick(0.5)
        elif act == "hop":
            pad.stick(rng.choice((0.0, 1.0)))
            pad.send("PRESS R")
            stop.wait(1.0)
            pad.send("RELEASE R")
            pad.stick(0.5)
        elif act == "B":
            pad.send("RELEASE A")
            pad.send("PRESS B")
            pad.stick(rng.choice((0.0, 1.0)))
            stop.wait(1.0)
            pad.send("RELEASE B")
            pad.stick(0.5)
            pad.send("PRESS A")
        else:
            pad.tap(act)


def launch(args, disc, user_dir, out_dir, socket_path):
    cmd = detect_dolphin(str(Path(disc) / "sys" / "main.dol"), user_dir, out_dir)
    if cmd[:2] == ["flatpak", "run"]:
        cmd = cmd[:2] + ["--filesystem=%s" % Path(disc).resolve()] + cmd[2:]
        # This Dolphin build has no Null audio backend (Cubeb/Pulse
        # only), so silence it by pointing Pulse/PipeWire/ALSA at
        # nonexistent endpoints inside the sandbox.
        cmd = cmd[:2] + [
            "--env=PULSE_SERVER=/nonexistent-pulse-socket",
            "--env=PIPEWIRE_REMOTE=/nonexistent",
            "--env=ALSA_CONFIG_PATH=/dev/null",
            "--env=SDL_AUDIODRIVER=dummy",
        ] + cmd[2:]
    cmd += [
        "-u", str(user_dir),
        "-e", str(Path(disc) / "sys" / "main.dol"),
        "-v", args.backend,
        "-C", "Dolphin.Interface.SkipNKitWarning=True",
        "-C", "Dolphin.Analytics.PermissionAsked=True",
        "-C", "Dolphin.Interface.ConfirmStop=False",
        "-C", "Dolphin.Interface.UsePanicHandlers=False",
        "-C", "Dolphin.Audio.AudioBackend=Null",
        "-C", "Dolphin.Audio.Mute=True",
        "-C", "Dolphin.Core.MMU=%s" % ("True" if args.mmu else "False"),
        "-C", "Dolphin.General.GDBSocket=%s" % socket_path,
        "-C", "Dolphin.Input.BackgroundInput=True",
        "-C", "Dolphin.Interface.DebugModeEnabled=True",
    ]
    hide_debugger_widgets(Path(user_dir) / "Config" / "Qt.ini")
    env = dict(os.environ)
    env["DISPLAY"] = args.display
    env["PULSE_SERVER"] = "/nonexistent-pulse-socket"
    env["PIPEWIRE_REMOTE"] = "/nonexistent"
    env["ALSA_CONFIG_PATH"] = "/dev/null"
    env["SDL_AUDIODRIVER"] = "dummy"
    return subprocess.Popen(cmd, env=env, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL), cmd


def run_build(args):
    out_dir = Path(args.out).resolve()
    if out_dir.exists() and args.clean:
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    build = Path(args.build)
    equiv_retail = []
    if args.all_retail:
        equiv_retail = sorted(BuiltSpace(args.repo, build).equiv_units)
    elif args.equiv_retail:
        equiv_retail = [l.split("#")[0].strip() for l in
                        Path(args.equiv_retail).read_text().splitlines()]
        equiv_retail = [l for l in equiv_retail if l]
    space = BuiltSpace(args.repo, build, equiv_retail)
    disc = make_disc(args.disc, build / "main.dol",
                     build / "main_rel" / "main_rel.rel", out_dir / "disc")
    user_dir = out_dir / "dolphin-user"
    if user_dir.exists():
        shutil.rmtree(user_dir)
    user_dir.mkdir()
    write_logger_ini(user_dir)
    PadPipe.write_config(user_dir)
    pad = PadPipe(user_dir)
    xvfb = None
    if not args.display:
        args.display, xvfb = start_xvfb()
    socket_path = out_dir / "gdb.sock"
    if socket_path.exists():
        socket_path.unlink()
    log = open(out_dir / "log.txt", "w")
    proc, cmd = launch(args, disc, user_dir, out_dir, str(socket_path))
    log.write("launch: %s\n" % " ".join(cmd))
    stop = threading.Event()
    runner = None
    try:
        rsp = connect_stub(path=str(socket_path), timeout=180)
        handshake(rsp)
        runner = Runner(args, space, rsp, proc, out_dir, log)
        runner.say("connected; %d Equivalent units linked from source" % len(space.ours))
        threading.Thread(target=input_thread, args=(args, stop, runner, pad),
                         daemon=True).start()
        try:
            runner.run()
        except (RSPError, TimeoutError, OSError) as exc:
            runner.verdict = runner.verdict or "error"
            runner.detail = runner.detail or {"why": "stub: %s" % exc}
        rsp.close()
    finally:
        stop.set()
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(10)
            except subprocess.TimeoutExpired:
                proc.kill()
        subprocess.run(["pkill", "-f", "-u", str(os.getuid()),
                        "dolphin-emu.*-u %s" % user_dir], capture_output=True)
        if xvfb is not None:
            xvfb.terminate()
        pad.close()
        log.close()
        shutil.rmtree(disc, ignore_errors=True)

    result = {"verdict": runner.verdict if runner else "error",
              "detail": runner.detail if runner else {"why": "no stub connection"},
              "milestones": runner.milestones if runner else {},
              "frames": runner.frames if runner else 0,
              "ours": len(space.ours), "equiv_retail": len(equiv_retail)}
    if runner and args.coverage:
        units = {}
        lines = []
        for pc in sorted(runner.entered):
            f = space.function_at(pc)
            u = space.unit_of(f)
            lines.append("%s\t%s\t%s\t%s" % (runner.entered_t.get(pc, ""),
                                             f.name if f else "%08x" % pc, u or "-",
                                             "ours" if u in space.ours else ""))
            if u in space.ours:
                units.setdefault(u, []).append(f.name)
        (out_dir / "entered.txt").write_text("\n".join(lines) + "\n")
        result["ours_entered_units"] = sorted(units)
        result["ours_entered_functions"] = sum(len(v) for v in units.values())
    (out_dir / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    print("verdict: %s  milestones: %s" % (result["verdict"], result["milestones"]))
    return result


def add_args(ap):
    ap.add_argument("--repo", default=str(REPO))
    ap.add_argument("--disc", default=DEFAULT_DISC,
                    help="extracted retail disc (sys/, files/); never written")
    ap.add_argument("--backend", default="OGL")
    ap.add_argument("--display", default=None)
    ap.add_argument("--shots", action="store_true")
    ap.add_argument("--no-mmu", dest="mmu", action="store_false")
    ap.add_argument("--no-coverage", dest="coverage", action="store_false",
                    help="no entry breakpoints (the pad script then cannot wait "
                    "for screens and is unreliable)")
    ap.add_argument("--timeout", type=float, default=900.0)
    ap.add_argument("--goal", default="race",
                    help="milestone that ends a passing run (race: --race-secs of driving)")
    ap.add_argument("--race-secs", type=float, default=60.0)
    ap.add_argument("--hang-secs", type=float, default=30.0,
                    help="emulated seconds without a game frame that count as a hang")
    ap.add_argument("--hang-wall", type=float, default=600.0,
                    help="wall seconds without a game frame that count as a hang")
    ap.add_argument("--key-start", type=float, default=10.0)
    ap.add_argument("--key-delay", type=float, default=2.0)
    ap.add_argument("--key-quiet", type=float, default=3.0)


def main():
    # A SIGTERM/SIGHUP unwinds like an exception, so the finally blocks stop
    # Dolphin and Xvfb (subprocess.run kills its child on the way out).
    for sig in (signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, lambda n, f: sys.exit(128 + n))
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default=str(REPO / "build" / "GCNE7D"))
    ap.add_argument("--equiv-retail", default=None,
                    help="units linked from retail in this build (for reporting)")
    ap.add_argument("--all-retail", action="store_true",
                    help="the build is the matching one (no unit is ours)")
    ap.add_argument("--out", required=True)
    ap.add_argument("--clean", action="store_true")
    add_args(ap)
    args = ap.parse_args()
    r = run_build(args)
    sys.exit(0 if r["verdict"] == "pass" else 1)


if __name__ == "__main__":
    main()
