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
