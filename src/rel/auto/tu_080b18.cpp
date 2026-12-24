// REL unit .text 0x80B18..0x80DD0: fills the random event order table at +0x40
// (two per group, without repeats) and shuffles it.

#include "dolphin/types.h"

struct Slot {
    s32 id;
};

struct Mgr {
    u8 pad0[0x154];
    s32 count;
};

struct Rng {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual s32 get(s32 n); // 0x14
};

struct RngOwner {
    u8 pad0[0x98];
    Rng rng;
};

struct Counts {
    s32 v[4];
};

struct Order {
    u8 pad0[0x40];
    s32 order[0x1C];
};

extern "C" {
extern Mgr* lbl_1_bss_B834;
extern RngOwner* lbl_1_bss_730;
extern const s32 lbl_1_rodata_14A38[4][4];
extern const Counts lbl_1_rodata_14A78; // zeros
Slot* fn_1_392DC(void* base, u32 index);
s32 fn_1_59B08(s32 id);

void fn_1_80B18(Order* self) {
    Counts counts = lbl_1_rodata_14A78;
    u32 used = 0;
    s32 n = 0;
    s32 i;
    Mgr* mgr = lbl_1_bss_B834;
    for (i = 0; i < mgr->count; i++) {
        Slot* slot = fn_1_392DC(mgr, i);
        s32 group = fn_1_59B08(slot->id);
        counts.v[group]++;
        used |= 1 << (slot->id - 1);
    }
    for (i = 0; i < 4; i++) {
        used |= 1 << (lbl_1_rodata_14A38[i][3] - 1);
    }
    for (i = 0; i <= 3; i++) {
        while (counts.v[i] < 2) {
            s32 skip = lbl_1_bss_730->rng.get(4);
            s32 pick = lbl_1_bss_730->rng.get(3);
            do {
                skip--;
                pick = (u32)(pick + 1) % 4;
            } while (skip > 0 || (used & (1 << (lbl_1_rodata_14A38[i][pick] - 1))));
            self->order[n] = lbl_1_rodata_14A38[i][pick];
            counts.v[i]++;
            used |= 1 << (self->order[n] - 1);
            n++;
        }
    }
    for (i = 0; i < 0x40; i++) {
        s32 a = lbl_1_bss_730->rng.get(n);
        s32 b = lbl_1_bss_730->rng.get(n);
        s32 t = self->order[a];
        self->order[a] = self->order[b];
        self->order[b] = t;
    }
}

s32 fn_1_80D60(Order* self, s32 i) {
    return self->order[i];
}

void fn_1_80D70(Order* self, s32 i, s32 value) {
    self->order[i] = value;
}

u8 fn_1_80D80(void* self, s32 mode, s32 type) {
    if (mode == 0 && type == 3) {
        return 1;
    }
    if (mode == 3 && type == 10) {
        return 1;
    }
    if (mode == 2 && type == 10) {
        return 1;
    }
    return 0;
}
}
