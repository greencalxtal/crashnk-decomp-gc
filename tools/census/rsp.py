"""Minimal GDB remote-serial-protocol client for Dolphin's PowerPC stub.

Only what the census needs: connect, read registers/memory, execute
breakpoints, continue and interrupt.  The Dolphin stub is started with
``-C Dolphin.General.GDBPort=<port>`` and pauses the CPU until a client
connects.
"""

import socket
import time

# GDB register numbers as implemented by Dolphin's stub (GDBStub.cpp).
REG_R0 = 0
REG_R3 = 3
REG_SP = 1
REG_PC = 0x40
REG_MSR = 0x41

MAX_READ = 4000  # stub buffer is 10000 bytes -> at most 4998 bytes per 'm'


class RSPError(RuntimeError):
    pass


class RSP:
    def __init__(self, host="127.0.0.1", port=8861, timeout=30.0, path=None):
        if path is not None:
            # Unix socket (Dolphin.General.GDBSocket): no TCP Nagle/delayed-ACK
            # stalls, which dominate the latency of the TCP stub.
            self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            self.sock.settimeout(timeout)
            self.sock.connect(path)
        else:
            self.sock = socket.create_connection((host, port), timeout=timeout)
            self.sock.settimeout(timeout)
        self.buf = b""
        from collections import deque
        self.trace = deque(maxlen=40)   # last packets, for error reports
        self.last_stop = None

    # -- low level -----------------------------------------------------
    def close(self):
        try:
            self.sock.close()
        except OSError:
            pass

    def _recv_packet(self, timeout=None):
        """Read one ``$...#xx`` packet, ack it and return its payload."""
        self.sock.settimeout(30.0 if timeout is None else timeout)
        while True:
            i = self.buf.find(b"$")
            if i >= 0:
                j = self.buf.find(b"#", i)
                if j >= 0 and len(self.buf) >= j + 3:
                    data = self.buf[i + 1:j]
                    self.buf = self.buf[j + 3:]
                    self.sock.sendall(b"+")
                    self.trace.append(b"< " + data[:40])
                    return data
            try:
                chunk = self.sock.recv(65536)
            except socket.timeout:
                raise TimeoutError("no reply from GDB stub (pending: %r; last: %s)"
                                   % (self.buf, b" | ".join(self.trace).decode("latin-1")))
            if not chunk:
                raise RSPError("GDB stub closed the connection")
            self.buf += chunk

    def cmd(self, payload, wait=True, timeout=None, skip_stops=False):
        if isinstance(payload, str):
            payload = payload.encode()
        chk = sum(payload) & 0xFF
        self.sock.sendall(b"$" + payload + b"#" + ("%02x" % chk).encode())
        self.trace.append(b"> " + payload[:40])
        if not wait:
            return None
        while True:
            pkt = self._recv_packet(timeout)
            if skip_stops and pkt and pkt[:1] in (b"T", b"S"):
                # For register/memory reads the stub may emit an unsolicited
                # stop reply first (it signals every time it re-enters the CPU
                # stepping wait).  The CPU is already halted: drop it.
                continue
            if not pkt:
                continue
            return pkt

    # -- operations ----------------------------------------------------
    def stop_info(self, timeout=None):
        """Query the current stop reason (the initial handshake)."""
        return self.cmd("?", timeout=timeout)

    def interrupt(self):
        self.sock.sendall(b"\x03")
        self.trace.append(b"> ^C")

    def cont(self):
        self.cmd("c", wait=False)

    def _drain_pc(self, timeout=None):
        """Send a p40 probe and drain queued stop packets until its reply."""
        self.cmd("p40", wait=False)
        while True:
            pkt = self._recv_packet(timeout)
            if not pkt or pkt[:1] in (b"T", b"S"):
                continue
            if pkt[:1] == b"E" and len(pkt) == 3:
                raise RSPError("cannot read PC: %r" % pkt)
            return int(pkt, 16)

    def pause_pc(self, timeout=None):
        """Interrupt the running CPU and return the exact PC of the pause."""
        self.interrupt()
        return self._drain_pc(timeout)

    def wait_stop(self, timeout):
        """Return the next stop packet, or None if none arrives in time."""
        end = time.time() + timeout
        while True:
            left = end - time.time()
            if left <= 0:
                return None
            try:
                pkt = self._recv_packet(left)
            except TimeoutError:
                return None
            if pkt[:1] in (b"T", b"S"):
                return pkt

    def wait_hit(self, timeout=None):
        """Wait for the next breakpoint stop and return its PC."""
        while True:
            pkt = self._recv_packet(timeout)
            if not pkt:
                continue
            if pkt[:1] in (b"T", b"S"):
                break
        return self._drain_pc(timeout)

    def reg(self, n):
        reply = self.cmd("p%x" % n, skip_stops=True)
        if not reply or (reply[:1] == b"E" and len(reply) == 3):
            raise RSPError("cannot read register %x: %r" % (n, reply))
        return int(reply, 16)

    def mem(self, addr, length):
        out = bytearray()
        while length > 0:
            n = min(length, MAX_READ)
            reply = self.cmd("m%x,%x" % (addr, n), skip_stops=True)
            if not reply or (reply[:1] == b"E" and len(reply) == 3):
                raise RSPError("cannot read %#x bytes at %#x: %r" % (n, addr, reply))
            out += bytes.fromhex(reply.decode("latin-1"))
            addr += n
            length -= n
        return bytes(out)

    def u32(self, addr):
        return int.from_bytes(self.mem(addr, 4), "big")

    def set_bp(self, addr):
        reply = self.cmd("Z0,%x,4" % addr, skip_stops=True)
        if reply != b"OK":
            raise RSPError("cannot set breakpoint at %#x: %r" % (addr, reply))

    def del_bp(self, addr):
        reply = self.cmd("z0,%x,4" % addr, skip_stops=True)
        if reply != b"OK":
            raise RSPError("cannot remove breakpoint at %#x: %r" % (addr, reply))


def stop_pc(pkt, rsp=None):
    """PC out of a stop reply, falling back to register 0x40."""
    if pkt:
        body = pkt[1:]           # drop 'T'
        body = body[2:]         # drop the two signal hex digits
        for field in body.split(";"):
            if ":" in field:
                key, value = field.split(":", 1)
                if key == "40":
                    return int(value, 16)
    if rsp is not None:
        return rsp.reg(REG_PC)
    return None


def handshake(rsp, timeout=60.0):
    """Wait for the stub's initial stop reply.

    The first ``?`` can arrive before the CPU thread is ready to answer, so it
    is retried until a stop reply shows up.
    """
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            reply = rsp.cmd("?", timeout=2.0)
        except TimeoutError:
            continue
        if reply and reply[:1] in (b"T", b"S"):
            return reply.decode("latin-1")
    raise RSPError("GDB stub did not answer the initial handshake")


def connect_stub(host="127.0.0.1", port=8861, timeout=120.0, path=None):
    """Retry until the stub is up and return the (single) client connection.

    Never probe the port with a throw-away connection: Dolphin's stub accepts
    exactly one client, so a connect/close probe would kill the session.
    """
    deadline = time.time() + timeout
    last = None
    target = path if path is not None else "%s:%s" % (host, port)
    while time.time() < deadline:
        try:
            return RSP(host, port, path=path)
        except OSError as exc:
            last = exc
            time.sleep(0.5)
    raise RSPError("GDB stub did not come up on %s (%s)" % (target, last))
