// port/src/msl_heap.cpp - the MSL heap, replaced by the host libc.
//
// The retail heap sits in the DOL unit 0x800731B0..0x800741??: fn_80073644 is
// malloc (0x480 bytes, free list at lbl_80233D68), `free` is at 0x80073AC4 and
// fn_80073C2C initialises the heap. The port replaces the CodeWarrior runtime
// and MSL C with the host libc (port/README.md, "Replaced, not linked"), so the
// heap entry points the decompiled code still calls by their retail fn_ names
// resolve here instead of a trap stub. `free` is already the host symbol.
//
// The decompiled callers keep their retail source: fn_8001EC48 forwards to
// fn_80073644 and fn_8001EC68 calls free, so allocation and release stay a
// matching pair.
#include <stddef.h>
#include <stdlib.h>

extern "C" void* fn_80073644(size_t size)
{
    return malloc(size);
}

// fn_8006F920: lazy heap setup. It calls fn_8003DA40 when lbl_80233B78 is
// still null; that function marks the heap initialised and points
// lbl_80233B78 at the 4-byte system-allocator object lbl_80233074. The host
// libc needs no heap setup, but the allocator object is still the one the
// decompiled arena code calls through its vtable, so the port constructs it
// with its retail constructor (fn_8003D9A4, a twin unit installing the
// vtable lbl_801F6A00) instead of leaving lbl_80233B78 null.
extern "C" char lbl_80233074[];
extern "C" void* lbl_80233B78;
extern "C" void fn_8003D9A4(void* object);

extern "C" void fn_8006F920()
{
    if (lbl_80233B78 == 0) {
        fn_8003D9A4(lbl_80233074);
        lbl_80233B78 = lbl_80233074;
    }
}

// fn_8006F950: the destroy side of the lazy heap setup (calls fn_8003DA98
// when lbl_80233B78 is set). The host libc owns the heap, so it is a no-op,
// like fn_8006F920 above.
extern "C" void fn_8006F950()
{
}

// fn_80006E00: the release side of the MSL heap (0x4C bytes: it calls free
// inside an exception frame). The host libc owns the heap, so it is free.
// Some callers pass a second size argument; it is ignored, as in retail.
extern "C" void fn_80006E00(void* p)
{
    free(p);
}

// fn_80006E4C: the malloc entry the engine uses (0x8C bytes: it rounds a zero
// size up to 4, retries through the out-of-memory handler and reports when
// there is none). The host libc replaces the retail heap, so it is malloc.
// (The 0x140 the previous report mentioned is the size fn_8001CE00 asks for,
// not this function's size.)
extern "C" void* fn_80006E4C(size_t size)
{
    return malloc(size ? size : 4);
}
