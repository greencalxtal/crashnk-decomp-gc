// REL unit .text 0x109300..0x1094D8 (game audio): per-frame update of a sound
// part. The flag-dependent float block of retail is dead (its r30 flag is
// always 0), so only the live path is written.
//
// Names are local placeholders; offsets, calls and arguments are from retail.

#include "rel/sound_entry.h"

extern "C" {
void fn_1_ED0E8(void* obj, void* vec);
void* fn_1_4EDC8(void* list, s32 idx);
extern void* lbl_1_bss_12C5C;
extern f32 lbl_1_bss_448C8;
extern signed char lbl_1_bss_448CC;
extern const f32 lbl_1_rodata_15EA0;
}

struct SndPart {
    void* p0;      // 0x00
    void* vptr;    // 0x04
    u8 pad08[0x14];
    s32 s1C;       // 0x1C
    u8 pad20[0x10];
    f32 v30[3];    // 0x30
    u8 pad3C[0x3C];
    u8 flag78;     // 0x78
};

static inline void vcall2(void* obj, s32 off, void* a) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, void*))vt[off / 4])(obj, a);
}

extern "C" {
void fn_1_109300(SndPart* self) {
    if (self->flag78 != 0) {
        if (lbl_1_bss_448CC == 0) {
            lbl_1_bss_448CC = 1;
            lbl_1_bss_448C8 = lbl_1_rodata_15EA0;
        }
        f32 v3[3];
        v3[0] = self->v30[0];
        v3[1] = self->v30[1];
        v3[2] = lbl_1_bss_448C8;
        fn_1_ED0E8(self, v3);
        self->flag78 = 0;
    }
    fn_1_4EDC8(lbl_1_bss_12C5C, self->s1C);
    vcall2(self, 0x2C, (void*)0);
}
}
