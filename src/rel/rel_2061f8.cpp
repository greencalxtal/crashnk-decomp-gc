// REL unit .text 0x2061F8..0x206398.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame effect timing update. When bit 0 of +0x100 is set, the elapsed
// time from arg1's vtable slot 0x5C (a 64-bit counter) divided by 1,000,000 is
// converted to seconds (x 0.001). lbl_1_data_2DBE8 keeps the last timestamp;
// when it changes the lbl_1_bss_5BE20 / lbl_1_bss_5BE24 frame counters reset.
// idx is lbl_1_bss_56B98->0x60 (or -1 with no session). The +0xFC clock is
// seeded when negative, then a per-idx delta ((now - clock) clamped to
// [0, 0.1]) is stored at +0x114, or reused when the idx is unchanged and not
// -1. Deltas at or below 5e-7 return immediately; otherwise vtable slot 0xAC
// runs with the idx and +0x110 records it. Slot 0x84 always runs at the end
// and the function returns 0.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef signed int s32;
typedef float f32;

extern "C" {
u64 __div2i(u64 a, u64 b);
f32 __cvt_sll_flt(s64 v);
extern u64 lbl_1_data_2DBE8;
extern s32 lbl_1_bss_5BE20;
extern s32 lbl_1_bss_5BE24;
extern void* lbl_1_bss_56B98;
extern f32 lbl_1_rodata_17618;
extern f32 lbl_1_rodata_17648;
extern f32 lbl_1_rodata_1764C;
extern f32 lbl_1_rodata_17650;
}

struct Vt1 {
    u8 pad00[0x5C];
    u64 (*m5C)(void* self);  // 0x5C
};

struct Arg1 {
    Vt1* vt;  // 0x00
};

struct Vt0 {
    u8 pad00[0x84];
    void (*m84)(void* self, void* arg1);            // 0x84
    u8 pad88[0x24];
    void (*mAC)(void* self, void* arg1, s32 idx);    // 0xAC
};

struct Obj {
    Vt0* vt;        // 0x00
    u8 pad04[0xF8];
    f32 fFC;        // 0xFC
    u32 flags100;   // 0x100
    u8 pad104[0xC];
    s32 idx110;     // 0x110
    f32 f114;       // 0x114
};

extern "C" s32 fn_1_2061F8(Obj* self, Arg1* arg1) {
    if (self->flags100 & 1) {
        u64 now = __div2i(arg1->vt->m5C(arg1), 1000000);
        f32 secs = __cvt_sll_flt((s64)now) * lbl_1_rodata_17648;
        if (now != lbl_1_data_2DBE8) {
            lbl_1_data_2DBE8 = now;
            lbl_1_bss_5BE20 = 0;
            lbl_1_bss_5BE24 = 0;
        }
        s32 idx = -1;
        if (lbl_1_bss_56B98 != 0) {
            idx = *(s32*)((u8*)lbl_1_bss_56B98 + 0x60);
        }
        if (self->fFC < lbl_1_rodata_17618) {
            self->fFC = secs;
        }
        f32 dt;
        if (self->idx110 != idx || idx == -1) {
            dt = secs - self->fFC;
            if (dt >= lbl_1_rodata_1764C) {
                dt = lbl_1_rodata_1764C;
            }
            if (!(dt > lbl_1_rodata_17618)) {
                dt = lbl_1_rodata_17618;
            }
            self->f114 = dt;
            self->fFC = secs;
        } else {
            dt = self->f114;
        }
        if (!(dt > lbl_1_rodata_17650)) {
            return 0;
        }
        self->vt->mAC(self, arg1, idx);
        self->idx110 = idx;
    }
    self->vt->m84(self, arg1);
    return 0;
}
