// REL unit .text 0xE870..0xEB08 (auto unit tu_00e870).
//
// Record table of the big track buffer (see rel_e768.cpp): records of 12 bytes
// {delta, size, offset} start at +4; the count sits at +0x11944 and the
//   cursor (bytes used) at +0x11960, the limit at +0x11964, the base at +0x1195C.
//
//   fn_1_E870: reserve `size` bytes (padded to 4) in the buffer and append a
//              record; returns the old cursor, 0 on overflow or when the delta
//              repeats the previous record (the overflow flag +0x11958 is set).
//   fn_1_E9D8: first record: size out, base + offset back.
//   fn_1_E9F4: find the record covering the current position (+0x11950 index,
//              +0x11954 base), write its size and the in-record delta, return
//              base + record offset. Marks the shell flag at lbl_34B8+0x1D on
//              the last record.
//
// Only offsets and call targets are verified against retail; names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))
#define RD32(p, off) (*(u32*)((u8*)(p) + (off)))
#define RD8(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_84C0;     // track-list owner: +4 and +0x10 entries
extern void* lbl_1_bss_28B0;     // game state: +0x24C index into lbl_1_rodata_178
extern void* lbl_1_bss_34B8;     // current track record (flag at +0x1D)
extern u8 lbl_1_rodata_178[];    // per-index table, zero means "no record"
void fn_1_EB38(char* self);
}

// E870: reserve `size` bytes in the buffer and append the record (see above).
extern "C" u32 fn_1_E870(void* self, u32 size) {
    u32 low = size & 3;
    u32 pad = low ? 4 - low : 0;
    u32 span = size + pad;
    u32 count = RD32(self, 0x11944);

    bool ok = false;
    if (count + 1 <= 0x1770) {
        u32 used = RD32(self, 0x11960) + span;
        if (used <= RD32(self, 0x11964)) {
            ok = true;
        }
    }
    if (!ok) {
        RD8(self, 0x11958) = 1;
        return 0;
    }

    void* a = lbl_1_bss_84C0;
    void* z = RDP(a, 4);
    u32 zc = RD32(z, 0xc);
    if (count == 0) {
        RD32(self, 0x11954) = zc;
    }
    u32 base = RD32(self, 0x11954);
    u32 delta = zc - base;
    if (count >= 1 && delta == RD32(self, 12 * count - 8)) {
        return 0;
    }

    void* g = lbl_1_bss_28B0;
    u32 idx = RD32(g, 0x24c);
    if (lbl_1_rodata_178[idx] == 0) {
        if (idx == 3) {
            fn_1_EB38((char*)self);
        }
        return 0;
    }

    u32 rec = 4 + 12 * count;
    RD32(self, rec) = delta;
    RD32(self, rec + 4) = size;
    u32 v = RD32(self, 0x1195c);
    u32 cur = RD32(self, 0x11960);
    RD32(self, rec + 8) = cur - v;
    RD32(self, 0x11960) = cur + span;
    RD32(self, 0x11944) = count + 1;
    return cur;
}

// E9D8: first record of the buffer: size out, and base + offset back.
extern "C" void* fn_1_E9D8(void* self, u32* size_out) {
    *size_out = RD32(self, 8);
    return (u8*)RDP(self, 0x1195c) + RD32(self, 0xc);
}

// E9F4: locate the record for the current position (see above).
extern "C" void* fn_1_E9F4(void* self, u32* size_out, u32* delta_out) {
    u32 count = RD32(self, 0x11944);
    if (count == 0) {
        return 0;
    }
    void* a = lbl_1_bss_84C0;
    void* z = RDP(a, 0x10);
    if (RD32(z, 8) == 0) {
        return 0;
    }
    u32 p = RD32(z, 0xc);
    if (RD32(self, 0x11950) == 0xFFFFFFFF) {
        RD32(self, 0x11950) = 0;
        RD32(self, 0x11954) = p;
    }

    count = RD32(self, 0x11944);
    u32 idx = RD32(self, 0x11950);
    u32 base = RD32(self, 0x11954);
    u32 rel = p - base;
    if (idx == count - 1) {
        RD8(lbl_1_bss_34B8, 0x1d) = 1;
    }

    u32 newidx = count - 1;
    u32 off = 12 * idx;
    if (idx < count) {
        for (u32 n = count - idx; n != 0; n--) {
            if (RD32(self, off + 4) > rel) {
                newidx = idx - 1;
                break;
            }
            idx++;
            off += 12;
        }
    }

    RD32(self, 0x11950) = newidx;
    u32 ri = RD32(self, 0x11950);
    u8* rec = (u8*)self + 4 + 12 * ri;
    *size_out = RD32(rec, 4);
    *delta_out = rel - RD32(rec, 0);
    return (u8*)RDP(self, 0x1195c) + RD32(rec, 8);
}
