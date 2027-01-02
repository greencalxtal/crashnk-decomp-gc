// port/src/gx_host.cpp - the hardware behind the game's own GX library.
//
// The library (compiled by gen_port.py's GX_UNITS) writes its command stream
// through port_fifo.h. This file owns that stream, feeds it to the VGX renderer
// (PORT_VGX) and raises the pixel engine's interrupts. Without VGX the stream is
// dropped and every draw-done completes at once.
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef PORT_VGX
#include "vgx_cmd.h"
#include "vgx_common.h"
#include "vgx_fesplit.h"
#include "vgx_state.h"
#endif

extern "C" {
uint8_t *port_fifo_ptr, *port_fifo_end;
uint32_t port_gx_regs[5][64]; // CP, PE, -, PI, MEM: what GXInit takes for 0x0C00x000
}

static uint8_t g_main[4 << 20]; // the GP's FIFO
static uint8_t g_trash[64];     // where an overflowing display list goes
static uint8_t* g_main_ptr;     // the GP FIFO's write pointer while a list is open
static uint8_t *g_list, *g_list_end; // the display list being written, or null
static bool g_overflow;
static bool g_finish, g_token;  // interrupts raised and not delivered yet

typedef void (*InterruptHandler)(int16_t interrupt, void* context);
static InterruptHandler g_handlers[32];
enum { INT_PE_TOKEN = 18, INT_PE_FINISH = 19 };

#ifdef PORT_VGX
extern "C" char __executable_start;
extern "C" char _end;

// GX registers keep 29 bits of an address. The game's memory is all below that
// (the image is linked low and use_low_heap keeps malloc on the brk heap).
static uintptr_t g_heap;
// shortcut: identity mapping, Linux only; the Vita needs its 0x80000000 put back.
static const uint8_t* resolve(uint32_t addr, uint32_t* to_end)
{
    uintptr_t end = (uintptr_t)sbrk(0), p = addr < end ? addr : addr & 0x1FFFFFFF;
    // shortcut: a truncated address above 512 MB gets its bit back; ambiguous
    // only if image plus heap ever span more than that.
    while (p < (uintptr_t)&__executable_start && p + 0x20000000 < end)
        p += 0x20000000;
    // The brk heap starts some way past the image: nothing is mapped in between.
    if (p >= (uintptr_t)&__executable_start && p < end && (p < (uintptr_t)&_end || p >= g_heap)) {
        *to_end = end - p;
        return (const uint8_t*)p;
    }
    static bool told;
    if (!told)
        fprintf(stderr, "port: GX address 0x%08x is outside the game's memory, brk %p (further ones not listed)\n", addr, (void*)end);
    told = true;
    *to_end = 0;
    return nullptr;
}

__attribute__((constructor)) static void use_low_heap()
{
    mallopt(M_MMAP_MAX, 0);
    g_heap = (uintptr_t)sbrk(0);
}

static void pe_finish() { g_finish = true; }

static void pe_token(uint16_t token, bool interrupt)
{
    ((volatile uint16_t*)port_gx_regs[1])[7] = token;
    g_token |= interrupt;
}

// PORT_GX_DUMP=<prefix>: every PORT_GX_DUMP_EVERY-th picture (60 by default) goes
// to <prefix>NNNNN.ppm. The null back end has none to give. A picture is taken at
// the retrace, not at each display copy: the game also copies only to clear.
static const char* g_dump = getenv("PORT_GX_DUMP");

static void dump_picture()
{
    static unsigned n;
    static const char* every = getenv("PORT_GX_DUMP_EVERY");
    static const unsigned step = every && atoi(every) > 0 ? atoi(every) : 60;
    if (n++ % step)
        return;
    int w = 0, h = 0;
    const std::vector<uint8_t>& px = vgx::backend::LastDisplayCopy(w, h);
    if (w <= 0 || h <= 0 || px.size() < (size_t)w * h * 4)
        return;
    char path[1024];
    snprintf(path, sizeof path, "%s%05u.ppm", g_dump, n - 1);
    FILE* f = fopen(path, "wb");
    if (!f) {
        perror(path);
        return;
    }
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (size_t i = 0; i < (size_t)w * h; i++)
        fwrite(&px[i * 4], 1, 3, f);
    fclose(f);
}

static void display_copy()
{
    vgx::split::FinishFrame(vgx::Pending());
    vgx::FrontPresent(false, nullptr);
}

static void frame_sink(vgx::CmdBuf& buf) { vgx::backend::Execute(buf); }

namespace vgx {
bool LogEnabled()
{
    static const bool on = getenv("PORT_GX_LOG") != nullptr;
    return on;
}
void SubmitToBackend(CmdBuf&) {} // frames arrive through the frame sink
}

static void renderer_init()
{
    if (!vgx::host::CreateContext() || !vgx::backend::Init(0, 0)) {
        fprintf(stderr, "port: the renderer did not start\n");
        abort();
    }
    if (g_dump)
        vgx::backend::RequestCapture(true);
    vgx::ResetState();
    vgx::GuestHooks hooks;
    hooks.resolve = resolve;
    hooks.peFinish = pe_finish;
    hooks.peToken = pe_token;
    hooks.displayCopy = display_copy;
    vgx::SetGuestHooks(hooks);
    vgx::SetFrameSink(frame_sink);
    vgx::g.efbW = 640;
    vgx::g.efbH = 480;
    vgx::QueueSetTarget();
}
#endif

// Runs the GP over what the game has written. Never calls the game back: the
// SDK flushes in the middle of its own updates (GXSetDrawDone).
static void drain()
{
    uint8_t*& ptr = g_list ? g_main_ptr : port_fifo_ptr;
    if (!ptr || ptr == g_main)
        return;
#ifdef PORT_VGX
    static bool started;
    if (!started)
        renderer_init();
    started = true;
    uint32_t used = vgx::ProcessStream(g_main, ptr - g_main, false);
#else
    uint32_t used = ptr - g_main;
    g_finish = true;
#endif
    uint32_t rest = ptr - g_main - used; // a command still being written
    memmove(g_main, g_main + used, rest);
    ptr = g_main + rest;
}

static void deliver(bool& raised, int interrupt)
{
    if (!raised)
        return;
    raised = false;
    if (g_handlers[interrupt])
        g_handlers[interrupt](interrupt, nullptr);
}

extern "C" void port_gx_poll()
{
    drain();
    deliver(g_token, INT_PE_TOKEN);
    deliver(g_finish, INT_PE_FINISH);
}

extern "C" void port_fifo_more()
{
    if (g_list) { // the hardware wraps; what matters is the bit GXEndDisplayList reads
        g_overflow = true;
        port_gx_regs[3][5] |= 1u << 26;
        port_fifo_ptr = g_trash;
        port_fifo_end = g_trash + sizeof g_trash;
        return;
    }
    if (!port_fifo_ptr) {
        port_fifo_ptr = g_main;
        port_fifo_end = g_main + sizeof g_main;
        return;
    }
    drain();
    if (port_fifo_end - port_fifo_ptr < 64) {
        fprintf(stderr, "port: one GX command is larger than the FIFO\n");
        abort();
    }
}

// GXSetCPUFifo: a FIFO of its own is a display list in the game's memory;
// base 0 goes back to the GP's.
extern "C" void port_fifo_target(void* base, uint32_t size, void* wrptr)
{
    if (!g_list)
        g_main_ptr = port_fifo_ptr;
    g_list = (uint8_t*)base;
    g_list_end = g_list + size;
    g_overflow = false;
    port_fifo_ptr = base ? (uint8_t*)wrptr : g_main_ptr;
    // still null before the first command: port_fifo_more sets it up
    port_fifo_end = base ? g_list_end : port_fifo_ptr ? g_main + sizeof g_main : nullptr;
}

// The write pointer as the PI register shows it: whole 32-byte bursts only.
extern "C" void* port_fifo_wrptr(void* gp)
{
    if (!g_list)
        return gp;
    return g_overflow ? g_list_end : g_list + ((port_fifo_ptr - g_list) & ~31);
}

// --- the OS and VI calls of the GX library and the display -------------------

extern "C" InterruptHandler __OSSetInterruptHandler(int16_t interrupt, InterruptHandler handler)
{
    InterruptHandler old = g_handlers[interrupt];
    g_handlers[interrupt] = handler;
    return old;
}

// The one thread can only be woken by the GP, which works when asked to.
extern "C" void OSSleepThread(void*)
{
    drain();
    if (!g_finish && !g_token) {
        fprintf(stderr, "port: OSSleepThread would block forever (one thread, no GX interrupt pending)\n");
        abort();
    }
    port_gx_poll();
}

extern "C" void PPCSync() { drain(); }

// No interrupt ever preempts the game here.
extern "C" int OSDisableInterrupts() { return 1; }
extern "C" int OSRestoreInterrupts(int) { return 1; }
extern "C" int OSDisableScheduler() { return 0; }
extern "C" int OSEnableScheduler() { return 0; }
extern "C" void OSInitThreadQueue(void* queue) { memset(queue, 0, 8); }
extern "C" void OSWakeupThread(void*) {}
extern "C" void OSClearContext(void*) {}
extern "C" void OSSetCurrentContext(void*) {}
extern "C" uint32_t __OSUnmaskInterrupts(uint32_t) { return 0; }
extern "C" void OSRegisterVersion(const char*) {}

// shortcut: frames end at the display copy and nothing waits for a field; pace
// them here once there is a window.
extern "C" void VIInit() {}
extern "C" void VIConfigure(const void*) {}
extern "C" void VIFlush() {}
extern "C" void VISetNextFrameBuffer(void*) {}
extern "C" void VISetBlack(int) {}
extern "C" uint32_t VIGetTvFormat() { return 0; } // VI_NTSC

// Self-check (stage of main.cpp): byte order of the stream, the hand-over to a
// display list and back, and its overflow.
extern "C" int port_gx_self_check()
{
    alignas(32) static uint8_t list[64];
    port_fifo_u8(0);
    ptrdiff_t before = port_fifo_ptr - g_main;
    port_fifo_target(list, sizeof list, list);
    port_fifo_u16(0x1234);
    port_fifo_f32(1.0f);
    bool ok = !memcmp(list, "\x12\x34\x3f\x80\x00\x00", 6) && port_fifo_wrptr(0) == list;
    for (int i = 0; i < 8; i++)
        port_fifo_u32(i);
    ok &= port_fifo_wrptr(0) == list + 32;
    for (int i = 0; i < 8; i++)
        port_fifo_u32(i);
    ok &= port_fifo_wrptr(0) == list + 64 && (port_gx_regs[3][5] >> 26 & 1);
    port_fifo_target(0, 0, 0);
    port_gx_regs[3][5] = 0;
    return ok && port_fifo_ptr - g_main == before;
}

extern "C" void port_gx_picture()
{
#ifdef PORT_VGX
    if (g_dump)
        dump_picture();
#endif
}
