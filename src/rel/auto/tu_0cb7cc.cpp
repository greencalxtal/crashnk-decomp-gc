// REL unit .text 0xCB7CC..0xCBBD4 (weapons: item state update, called with
// the item's +0x3C slot index and a flag; the per-frame driver fn_1_CBCD4 is
// in rel_cbcd4.cpp).
//
// Names are retail symbols; offsets and call targets are from the retail asm
// of fn_1_CB7CC. Every call's arguments were traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

struct ItemCB7 {
    u8 pad0[0x3C];
    s32 f3C;  // 0x3C
    s32 f40;  // 0x40
    u8 pad44[0x94 - 0x44];
    s32 f94;  // 0x94
    s32 f98;  // 0x98
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;   // 0xA8
    u8 padA9[0xAC - 0xA9];
    s32 fAC;  // 0xAC
    u8 padB0[0xB4 - 0xB0];
    u8 bB4;   // 0xB4
};

extern "C" {
void fn_1_57984(s32 a, s32 b, s32 c);
u8 fn_1_7FF08(void* mgr, s32 a, s32 b);
s32 fn_1_7FEC0(void* mgr, s32 a, s32 b);
u8 fn_1_8020C(void* mgr, s32 a, s32 b);
s32 fn_1_801E8(void* mgr, s32 a, s32 b);
void fn_1_80888(void* mgr, s32 a);
void fn_1_7F734(void* mgr, void* entry, s32 a);
u8 fn_1_7FF74(void* mgr, s32 a);
u8 fn_1_7FF98(void* mgr, s32 a);

extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_27C0;
extern u8 lbl_1_rodata_180[];
}

// Table entry at mgr->0x34->0x8, stride 0x2C.
static char* entryBase(void* mgr, s32 idx) {
    char* e = *(char**)((char*)mgr + 0x34);
    return *(char**)(e + 8) + idx * 0x2C;
}

static u8 rodataFlag(void) {
    return lbl_1_rodata_180[*(s32*)((char*)lbl_1_bss_27C0 + 0x124)];
}

static void orMgrFlags(void* mgr, u32 bits) {
    *(u32*)((char*)mgr + 0x1D8) |= bits;
}

extern "C" void fn_1_CB7CC(ItemCB7* self, s32 a, s32 flag) {
    void* mgr = lbl_1_bss_1ED2C;
    u8 v30;

    if (self->bB4 != 0 && self->fAC == 0) {
        fn_1_57984(a, 0, self->f3C);
    } else {
        fn_1_57984(a, flag, self->f3C);
    }

    if ((u8)flag != 0 && self->fAC == 1 && rodataFlag() != 0) {
        if (self->bA8 != 0) {
            orMgrFlags(mgr, 8);
        } else if (fn_1_7FF08(mgr, self->f3C, 1)) {
            if (fn_1_8020C(mgr, self->f40, 1)) {
                orMgrFlags(mgr, 8);
            } else if (fn_1_7FEC0(mgr, self->f3C, 1) == 1) {
                orMgrFlags(mgr, 1);
            }
        } else if (fn_1_7FF08(mgr, self->f3C, 4)) {
            orMgrFlags(mgr, 1);
        } else if (fn_1_7FF08(mgr, self->f3C, 5)) {
            orMgrFlags(mgr, 8);
        } else if (fn_1_7FF08(mgr, self->f3C, 3)) {
            orMgrFlags(mgr, 4);
        }
    }

    if ((u8)flag == 0 || self->fAC == 0 || self->fAC == 2) {
        if (self->fAC != 0 || (u8)flag == 0 || rodataFlag() == 0) {
            return;
        }
        void* msg;
        if (fn_1_7FF08(mgr, self->f3C, 1) && fn_1_8020C(mgr, self->f40, 1)) {
            msg = *(void**)(entryBase(mgr, self->f3C) + 0x1C);
        } else {
            msg = *(void**)(entryBase(mgr, self->f3C) + 0x18);
        }
        fn_1_7F734(mgr, msg, 0);
        return;
    }

    if (fn_1_7FF08(mgr, self->f3C, 3)) {
        s32 r = fn_1_801E8(mgr, self->f40, 3);
        s32 st = -1;
        switch (r) {
        case 11:
            st = 3;
            break;
        case 12:
            st = 1;
            break;
        case 13:
            st = 0;
            break;
        case 14:
            st = 2;
            break;
        }
        fn_1_80888(mgr, st);
    }

    v30 = 0;
    if ((fn_1_7FF08(mgr, self->f3C, 1) && fn_1_8020C(mgr, self->f40, 1)) ||
        (fn_1_7FF08(mgr, self->f3C, 4) && fn_1_8020C(mgr, self->f40, 4))) {
        v30 = 1;
    }

    if ((v30 == 0 || self->bA8 != 0) && !fn_1_7FF74(mgr, self->f3C)) {
        if (self->f94 == 0) {
            self->f94 = -1;
        }
        return;
    }

    if (v30 != 0 || self->bA8 != 0) {
        if (fn_1_7FF98(mgr, self->f3C) != 0) {
            return;
        }
        if (self->f98 != 0 || self->bA8 != 0) {
            return;
        }
        self->f98 = -1;
    }
}
