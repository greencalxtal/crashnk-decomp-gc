// REL unit .text 0xE7BF0..0xE7E2C (inside auto/tu_0e7bf0): fn_1_E7BF0,
// the PVS readout pass over the HUD element list.
//
// Retail flow (build/GCNE7D/main_rel/asm/auto/tu_0e7bf0.s):
//  1. fn_1_E7EA4(self). Only r3 = self is an argument: the lis that
//     precedes the call loads the data base into r4 for later addi use.
//  2. For i < lbl_1_bss_B834->+0x154: p = fn_1_20900(lbl_1_bss_7178, i).
//     When p is non-null and p->slot+0x34(p, 0x1F) > 0 (signed, r3 only),
//     fn_1_E8644(self, i). The stw of r4 at 0x14(r1) is a dead spill.
//  3. For i < self->+0x334 (re-read each pass): e = self->+0x14[i].
//     e->vt4->slot+0x20(e) runs first. If fn_8003D81C(e+8, "PVSInfo") == 0:
//       - lbl_1_bss_3AEC4 != 0: pvs = fn_1_1D8044(); the text is
//         "PVS disabled" when pvs == -1, else "Current PVS: %3d" (pvs).
//         The list handle comes from fn_1_1D7D48(&h, fn_1_1D8044()) (a
//         second call, after the first sprintf). h is refcounted: +0x4
//         count (low 23 bits, released through fn_800590E4 at zero) and
//         the +0x8 count of ids at +0x10. While pvs != -1 each id adds
//         " %2d" with strcat. Then fn_1_EDD8C(e, text) and the handle is
//         released again.
//       - lbl_1_bss_3AEC4 == 0: fn_1_EDD8C(e, " ").
//
// Strings are in lbl_1_data_13340 (retail address = lbl_1_data_127D0 + the
// offsets used by the code): "PVSInfo" at +0xC, "PVS disabled" at +0x14,
// "Current PVS: %3d" at +0x24, " %2d" at +0x38, " " at +0x40.
//
// Names are local placeholders: only offsets, call targets and argument
// order are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef long long s64;

typedef void (*VoidSlotFn)(void*);
typedef s64 (*Slot34Fn)(void*, s32);

struct Obj {
    void** vtable;                  // 0x00; slot +0x34 is vtable[13]
};

struct HudElem {
    u32 unk00;                      // 0x00
    void** vt4;                     // 0x04: vtable; slot +0x20 is vt4[8]
    // 0x08: name bytes, passed to fn_8003D81C as (char*)elem + 8
};

struct Hud {
    unsigned char pad00[0x14];
    HudElem* elems[200];            // 0x14: element pointers
    s32 elemCount;                  // 0x334
};

struct SceneCtx {
    unsigned char pad00[0x154];
    s32 count154;                   // 0x154
};

struct PvsList {
    u32 unk00;                      // 0x00
    s32 refs;                       // 0x04: low 23 bits are the count
    s32 count;                      // 0x08
    u32 unk0C;                      // 0x0C
    s32* ids;                       // 0x10
};

extern "C" {
extern s32 lbl_1_bss_7178;          // first word is passed by value
extern void* lbl_1_bss_B834;
extern u8 lbl_1_bss_3AEC4;
extern char lbl_1_data_127D0[];   // string block: retail base for +0xB7C..+0xBB0

void fn_1_E7EA4(Hud* self);
void* fn_1_20900(s32 table, s32 index);
void fn_1_E8644(Hud* self, s32 index);
s32 fn_8003D81C(void* a, const char* b);
s32 fn_1_1D8044(void);
void fn_1_1D7D48(PvsList** out, s32 id);
void fn_800590E4(void* obj);
void fn_1_EDD8C(HudElem* e, const char* text);
int sprintf(char*, const char*, ...);
char* strcat(char*, const char*);

void fn_1_E7BF0(Hud* self);
}

extern "C" void fn_1_E7BF0(Hud* self) {
    s32 i;
    char* base = lbl_1_data_127D0;

    fn_1_E7EA4(self);

    for (i = 0; i < ((SceneCtx*)lbl_1_bss_B834)->count154; i++) {
        Obj* p = (Obj*)fn_1_20900(lbl_1_bss_7178, i);
        if (p != 0) {
            s64 r = ((Slot34Fn)p->vtable[13])(p, 0x1F);
            if ((s32)(r >> 32) > 0) {
                fn_1_E8644(self, i);
            }
        }
    }

    for (i = 0; i < self->elemCount; i++) {
        HudElem* e = self->elems[i];

        ((VoidSlotFn)e->vt4[8])(e);

        if (fn_8003D81C((char*)e + 8, base + 0xB7C) == 0) {
            if (lbl_1_bss_3AEC4 != 0) {
                char buf98[0x80];
                char buf18[0x80];
                PvsList* h;
                PvsList* list;
                s32 pvs = fn_1_1D8044();
                s32 n;

                if (pvs == -1) {
                    sprintf(buf98, base + 0xB84, pvs);
                } else {
                    sprintf(buf98, base + 0xB94, pvs);
                }

                h = 0;
                fn_1_1D7D48(&h, fn_1_1D8044());
                list = h;
                if (list != 0) {
                    list->refs += 1;
                }
                if (list != 0) {
                    list->refs -= 1;
                    if ((list->refs & 0x7FFFFF) == 0) {
                        fn_800590E4(list);
                    }
                }

                n = 0;
                while (pvs != -1 && list != 0 && n < list->count) {
                    sprintf(buf18, base + 0xBA8, list->ids[n]);
                    strcat(buf98, buf18);
                    n++;
                }

                fn_1_EDD8C(e, buf98);

                if (list != 0) {
                    list->refs -= 1;
                    if ((list->refs & 0x7FFFFF) == 0) {
                        fn_800590E4(list);
                    }
                }
            } else {
                fn_1_EDD8C(e, base + 0xBB0);
            }
        }
    }
}
