// REL unit .text 0xCFE74..0xD0128 (weapons): item destructor and item update.
// Carved from auto/tu_0cfe74.cpp (the 1520-byte update after it stays auto).
//
// fn_1_CFE74 is the item/effect destructor: swap the vtable pair to the base,
// release the handle stored at +0x40 through the manager, then the base
// destructor chain and delete when the size flag is positive.
// fn_1_CFF2C is the per-frame item update: arm the 0x24 flag, handle the
// mode-6 early out (returns f88 == 1), count the 0x88 timer down (returning 1
// when it expires), probe two effect lists for a live entry when the 0x80
// timer expires, count 0x84 down, and run fn_1_D0BB0.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0cfe74.s); every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed short s16;
typedef signed long s32;

extern "C" {
extern char lbl_1_data_11E3C[];
extern char lbl_1_data_B2F0[];
extern void* lbl_1_bss_36990;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_967C;
extern float lbl_1_rodata_155DC;
extern float lbl_1_rodata_155E0;

void fn_1_D5C0C(void* mgr, void* handle);
void fn_1_AE80C(void* p, s32 z);
void fn_1_169CFC(void* p, s32 z);
void fn_80006E00(void* p);
s32 fn_1_2DD7C(void* mgr, void** out, s32 max, float* center, unsigned int mask, u8 type, float radius);
void fn_1_D0BB0(void* self);
}

struct Sub84C0 {
    u8 pad0[8];
    s32 delta;  // 0x8
};

struct Mgr84C0 {
    u8 pad0[4];
    Sub84C0* sub;  // 0x4
};

struct StateMgr {
    u8 pad0[0x54];
    s32 mode;  // 0x54
};

struct ItemCFE74 {
    u8 pad0[4];
    void* vt4;      // 0x4
    u8 pad8[0x28];
    void* vt30;     // 0x30
    u8 pad34[0xC];
    void* handle40; // 0x40
    u8 pad44[0xBC];
    void* elfC0;
};

struct ItemCFF2C {
    u8 pad0[0xC];
    u8 bC;          // 0xC
    u8 padD[3];
    u8 ctx10[0x14]; // 0x10..0x23
    u8 b24;         // 0x24
    u8 pad25[0x5B];
    s32 f80;        // 0x80
    s32 f84;        // 0x84
    s32 f88;        // 0x88
};

extern "C" {

void* fn_1_CFE74(ItemCFE74* self, s16 flag) {
    if (self != 0) {
        self->vt4 = lbl_1_data_11E3C;
        self->vt30 = lbl_1_data_11E3C + 0x10;
        if (self->handle40) {
            fn_1_D5C0C(*(void**)&lbl_1_bss_36990, self->handle40);
            self->handle40 = 0;
        }
        self->vt4 = lbl_1_data_B2F0;
        self->vt30 = lbl_1_data_B2F0 + 0x10;
        fn_1_AE80C(&self->vt30, 0);
        fn_1_169CFC(self, 0);
    }
    if (flag > 0) fn_80006E00(self);
    return self;
}

s32 fn_1_CFF2C(ItemCFF2C* self) {
    self->b24 = 1;
    StateMgr* sm = *(StateMgr**)&lbl_1_bss_27C0;
    if (sm->mode == 6) return self->f88 == 1;

    s32 delta = (*(Mgr84C0**)&lbl_1_bss_84C0)->sub->delta;

    if (self->f88 > 0) {
        bool wasHigh = self->f88 > 1000;
        self->f88 -= delta;
        if (self->f88 <= 0) return 1;
        if (self->f88 < 1000 && wasHigh) self->bC = 1;
    }

    if (self->f80 > 0) {
        void* list = *(void**)&lbl_1_bss_967C;
        void* entries[32];
        self->f80 -= delta;
        if (self->f80 < 0) {
            if (fn_1_2DD7C(list, entries, 1, (float*)self->ctx10, 4, 0xFF, lbl_1_rodata_155DC) != 0) {
                self->f80 = 1;
            } else {
                s32 n = fn_1_2DD7C(list, entries, 0x20, (float*)self->ctx10, 0x10, 0xFF,
                                  lbl_1_rodata_155E0);
                bool alive = false;
                for (s32 i = 0; i < n; i++) {
                    if (*(s32*)((u8*)entries[i] + 0x3C) != 0) {
                        alive = true;
                        break;
                    }
                }
                if (!alive) {
                    self->f80 = 0;
                    self->bC = 1;
                } else {
                    self->f80 = 1;
                }
            }
        }
    }

    self->f84 -= delta;
    if (self->f84 < 0) self->f84 = 0;
    fn_1_D0BB0(self);
    return 0;
}

}  // extern "C"
