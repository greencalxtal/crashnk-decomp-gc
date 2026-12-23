// REL unit .text 0x186EB0..0x187028: accessors of a host with flags at +0x48
// (bit 4: table at +0xC of 16-byte vectors, bit 8: table at +0x10 of 12-byte
// records and its count at +8) and a 64-bit span (hi/lo at +0x58/+0x5C) built
// from the first and last 8-byte entries of the table at +0x38.
// Names are placeholders: offsets, the rodata constant and calls are retail.
#include "rel/meta_reg.h"

extern "C" {
extern float lbl_1_rodata_17000;
void fn_1_186EB0(void* self, u32 index, float* src);
}

static inline u8 flags48(void* s) { return *((u8*)s + 0x48); }
static inline void* ptr(void* s, u32 off) { return *(void**)((u8*)s + off); }
static inline u32 word(void* s, u32 off) { return *(u32*)((u8*)s + off); }
static inline void put(void* s, u32 off, u32 v) { *(u32*)((u8*)s + off) = v; }

extern "C" void fn_1_186EB0(void* self, u32 index, float* src) {
    if (!(flags48(self) & 4)) return;
    float* e = (float*)((u8*)ptr(ptr(self, 0xC), 0x10) + index * 16);
    e[0] = src[0];
    e[1] = src[1];
    e[2] = src[2];
    e[3] = lbl_1_rodata_17000;
}

extern "C" void* fn_1_186EF4(void* self, u32 index) {
    if (!(flags48(self) & 4)) return 0;
    return (u8*)ptr(ptr(self, 0xC), 0x10) + index * 16;
}

extern "C" void fn_1_186F1C(void* self, s32 index, float* src) {
    if (!(flags48(self) & 8)) return;
    void* t = ptr(self, 0x10);
    s32 count = (s32)word(t, 8);
    if (count == 0 || index < 0 || index >= count) return;
    float* e = (float*)((u8*)ptr(t, 0x10) + index * 12);
    e[0] = src[0];
    e[1] = src[1];
    e[2] = src[2];
}

extern "C" void* fn_1_186F70(void* self, s32 index) {
    if (!(flags48(self) & 8)) return 0;
    return (u8*)ptr(ptr(self, 0x10), 0x10) + index * 12;
}

extern "C" s32 fn_1_186F98(void* self) {
    if (!(flags48(self) & 8)) return 0;
    return (s32)word(ptr(self, 0x10), 8);
}

extern "C" void fn_1_186FB8(void* self, u32 /* r4, unused */, u32 hi, u32 lo) {
    put(self, 0x50, hi);
    put(self, 0x54, lo);
}

extern "C" void fn_1_186FC4(void* self, u32 /* r4, unused */, u32 hi, u32 lo) {
    put(self, 0x58, hi);
    put(self, 0x5C, lo);
}

// Span (last - first) of the 64-bit entries, stored only while the span is unset (-1).
extern "C" void fn_1_186FD0(void* self) {
    if (word(self, 0x58) != 0xFFFFFFFFu || word(self, 0x5C) != 0xFFFFFFFFu) return;
    void* t = ptr(self, 0x38);
    u32 n = word(t, 8);
    u32* d = (u32*)ptr(t, 0x10);
    u32* last = d + (n - 1) * 2;
    u32 lo = last[1] - d[1];
    u32 borrow = last[1] < d[1];
    u32 hi = last[0] - d[0] - borrow;
    put(self, 0x58, hi);
    put(self, 0x5C, lo);
}
