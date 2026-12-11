// REL unit .text 0xCBCD4..0xCC1FC (weapons: item state machine and its
// per-frame driver, both hot census functions; tail of auto unit tu_0cb7cc,
// the rest stays auto).
//
// fn_1_CBCD4: when +0x94 or +0x98 is live the state is 2, or 3 when +0xA8 is
// set and the rodata_180 table at state+0x124 is zero; otherwise it scans
// slots 0..6 of the +0x3C entry through the fn_1_7FF08 / fn_1_7F6F0 /
// fn_1_8020C / fn_1_7FF50 family and writes the +0xAC state (0 none, 1 one
// shot, 3 idle).
// fn_1_CBEFC: sets +0x24, runs fn_1_CBCD4, raises +0xC when the state changed,
// runs fn_1_CB200 when +0xA8 is set, then ticks the two +0x94/+0x98 timers by
// the frame delta (creating them at 0x3A5 once, 0x3E8 when the table entry is
// set) and runs the per-timer end actions (fn_1_944E4 on the +0x78 object,
// fn_1_7FFBC / fn_1_7FFE0 on the +0x3C entry).
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cb7cc.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

struct SelfCB7 {
    u8 pad0[0xC];
    u8 b0C;   // 0x0C
    u8 padD[0x24 - 0xD];
    u8 b24;   // 0x24
    u8 pad25[0x3C - 0x25];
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
    u8 bB4;  // 0xB4
};

struct SubCB7 {
    u8 pad0[0x78];
    void* f78;  // 0x78
};

struct ObjCB7 {
    u8 pad0[0x3E0];
    s32 f3E0;  // 0x3E0
};

extern "C" {

extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_84C0;
extern char lbl_1_rodata_180[];

void fn_1_CBCD4(SelfCB7* self);
void fn_1_CB200(SelfCB7* self);
u8 fn_1_7FF08(void* mgr, s32 a, s32 b);
u8 fn_1_7F6F0(void* mgr, s32 a, s32 b, s32 c);
u8 fn_1_8020C(void* mgr, s32 a, s32 b);
u32 fn_1_7FF50(void* mgr, s32 a);
u8 fn_1_7FF74(void* mgr, s32 a);
u8 fn_1_7FF98(void* mgr, s32 a);
u8 fn_1_7F734(void* mgr, void* entry, s32 a);
void fn_1_7FFBC(void* mgr, s32 a);
void fn_1_7FFE0(void* mgr, s32 a);
void* fn_1_2D83C(void* list, s32 a);
void fn_1_944E4(void* obj, s32 a);

static void* entryOf(void* mgr, s32 idx, s32 off) {
    char* e = *(char**)((char*)mgr + 0x34);
    e = *(char**)(e + 8) + idx * 0x2C;
    return *(void**)(e + off);
}

void fn_1_CBCD4(SelfCB7* self) {
    void* mgr = *(void**)&lbl_1_bss_1ED2C;
    u8 flag;
    int i;
    int saved;

    if (self->f94 != 0 || self->f98 != 0) {
        if (self->bA8 != 0 &&
            lbl_1_rodata_180[*(u32*)((char*)*(void**)&lbl_1_bss_27C0 + 0x124)] ==
                0) {
            self->fAC = 3;
        } else {
            self->fAC = 2;
        }
        return;
    }
    flag = self->bA8;
    saved = 0;
    for (i = 0; i <= 6; i++) {
        saved = i;
        if (!fn_1_7FF08(mgr, self->f3C, i)) {
            continue;
        }
        if (!fn_1_7F6F0(mgr, self->f3C, 0, i)) {
            flag = 0;
            break;
        }
        if (self->bA8 != 0) {
            continue;
        }
        if (i == 1 && fn_1_8020C(mgr, self->f40, i)) {
            continue;
        }
        if (i == 6 && self->f40 == 0x14) {
            u32 a = fn_1_7FF50(mgr, 0xD);
            u32 b = fn_1_7FF50(mgr, 0xB);
            u32 c = fn_1_7FF50(mgr, 0xC);
            u32 d = fn_1_7FF50(mgr, 0xE);
            if (a + b + c + d != 4) {
                continue;
            }
            flag = 1;
            break;
        }
        flag = 1;
        break;
    }
    if (!flag) {
        self->fAC = 0;
        return;
    }
    if (!fn_1_7FF74(mgr, self->f3C)) {
        self->fAC = 1;
        return;
    }
    if (self->bB4 == 0 && self->f40 != 0x14 && self->bA8 == 0 &&
        saved != 1 && saved != 4 && saved != 3 && saved != 5) {
        if (!fn_1_7FF98(mgr, self->f3C)) {
            self->fAC = 1;
            return;
        }
    }
    self->fAC = 3;
}

s32 fn_1_CBEFC(SelfCB7* self) {
    void* mgr = *(void**)&lbl_1_bss_1ED2C;
    s32 old;
    u32 frame;
    int done;

    self->b24 = 1;
    old = self->fAC;
    fn_1_CBCD4(self);
    if (self->fAC != old) {
        self->b0C = 1;
    }
    if (self->bA8 != 0) {
        fn_1_CB200(self);
    }
    frame = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 4) + 8);
    done = 0;
    if (self->f94 != 0) {
        if (self->f94 != -1) {
            self->f94 -= frame;
        } else {
            if (self->bA8 == 0) {
                if (fn_1_7F734(mgr, entryOf(mgr, self->f3C, 0x10), 0)) {
                    SubCB7* s = (SubCB7*)fn_1_2D83C(
                        *(void**)&lbl_1_bss_967C, 0);
                    fn_1_944E4(s->f78, 1);
                }
                self->f94 = 0x3A5;
            } else {
                if (lbl_1_rodata_180[*(u32*)((char*)*(void**)&lbl_1_bss_27C0 +
                                             0x124)] != 0) {
                    SubCB7* s = (SubCB7*)fn_1_2D83C(
                        *(void**)&lbl_1_bss_967C, 0);
                    fn_1_944E4(s->f78, 1);
                    self->f94 = 0x3E8;
                } else {
                    self->f94 = 0;
                }
            }
            if (self->f94 == -1) {
                self->f94 = 0;
                done = 1;
            }
        }
        if (!done && self->f94 <= 0) {
            SubCB7* s = (SubCB7*)fn_1_2D83C(*(void**)&lbl_1_bss_967C, 0);
            if (((ObjCB7*)s->f78)->f3E0 == 0xE) {
                fn_1_944E4(s->f78, 0);
            }
            self->f94 = 0;
            if (self->f94 == -1) {
                self->f94 = 0;
            } else if (self->f94 <= 0) {
                fn_1_7FFBC(mgr, self->f3C);
            }
        }
    }
    if (self->f98 != 0) {
        if (self->f98 != -1) {
            self->f98 -= frame;
        } else {
            if (fn_1_7F734(mgr, entryOf(mgr, self->f3C, 0x14), 0)) {
                SubCB7* s = (SubCB7*)fn_1_2D83C(*(void**)&lbl_1_bss_967C, 0);
                fn_1_944E4(s->f78, 1);
            }
            self->f98 = 0x3A5;
            if (self->f98 == -1) {
                self->f98 = 0;
                done = 1;
            }
        }
        if (!done && self->f98 <= 0) {
            SubCB7* s = (SubCB7*)fn_1_2D83C(*(void**)&lbl_1_bss_967C, 0);
            if (((ObjCB7*)s->f78)->f3E0 == 0xE) {
                fn_1_944E4(s->f78, 0);
            }
            self->f98 = self->bA8 != 0 ? -1 : 0;
            if (self->f98 == -1) {
                self->f98 = 0;
            } else if (self->f98 <= 0) {
                fn_1_7FFE0(mgr, self->f3C);
            }
        }
    }
    return 0;
}

}  // extern "C"
