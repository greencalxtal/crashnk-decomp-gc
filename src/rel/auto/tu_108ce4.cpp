// REL unit .text 0x108CE4..0x109280 (game audio): the sound-part string
// setter (fn_1_108CE4), the per-frame update of a part (fn_1_108E60) and the
// part re-init (fn_1_109218).
//
// Names are local placeholders; offsets, calls and arguments are from retail.
// Virtual calls go through the vptr at object+4 (slot offset as in retail).

#include "rel/sound_entry.h"

extern "C" {
s32 fn_8003D81C(void* a, void* b);
void fn_1_EA2F4(void* self, const char* name, const char* value);
void fn_1_EA3EC(const char* value, f32* out);
void fn_1_ED0E8(void* obj, void* vec);
void* fn_1_EE418(void* self, void* mgr);
void fn_1_EFAD4(void* obj, s32 flag);
void* fn_1_4EDC8(void* list, s32 idx);
void* fn_1_4EDD8(void* list, s32 idx);
void* fn_1_E8238(void* mgr, const char* name, s32 player);

extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_3AEC0;
extern f32 lbl_1_bss_448C0;
extern signed char lbl_1_bss_448C4;
extern const f32 lbl_1_rodata_15E98;
extern const f32 lbl_1_rodata_15E9C;
extern const f32 lbl_1_rodata_15EA0;
extern const f32 lbl_1_rodata_15EA4;
extern const f32 lbl_1_rodata_15EA8;
extern const char lbl_1_data_15FB0[];
extern const char lbl_1_data_160E4[];
extern const char lbl_1_data_160F0[];
extern const char lbl_1_data_160F8[];
}

// Sound part: string setter target, update target and the two sub-objects.
struct SndPart {
    void* p0;      // 0x00
    void* vptr;    // 0x04
    u8 pad08[0x14];
    s32 s1C;       // 0x1C
    s32 s20;       // 0x20
    void* o24;     // 0x24
    void* o28;     // 0x28
    f32 f2C;       // 0x2C
    u8 pad30[0x48];
    u8 flag78;     // 0x78
};

static inline void vcall2(void* obj, s32 off, void* a) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, void*))vt[off / 4])(obj, a);
}

static inline void vcall3(void* obj, s32 off, void* a, void* b) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, void*, void*))vt[off / 4])(obj, a, b);
}

extern "C" {
void fn_1_108CE4(SndPart* self, const char* key, const char* val) {
    const char* s = lbl_1_data_15FB0;
    fn_1_EA2F4(self, key, val);
    if (strcmp(key, s + 0xE4) == 0) {
        fn_1_EA3EC(val, &self->f2C);
    } else if (strcmp(key, s + 0xEC) == 0) {
        if (strcmp(val, s + 0xF4) == 0) {
            self->s20 = 1;
        } else if (strcmp(val, s + 0xFC) == 0) {
            self->s20 = 0;
        } else if (strcmp(val, s + 0x104) == 0) {
            self->s20 = 2;
        } else if (fn_8003D81C((void*)val, (void*)(s + 0x10C)) == 0) {
            self->s20 = 3;
        } else if (fn_8003D81C((void*)val, (void*)(s + 0x11C)) == 0) {
            self->s20 = 4;
        }
    } else if (strcmp(key, s + 0x128) == 0 || strcmp(key, s + 0x12C) == 0) {
        vcall3(self->o24, 0xC, (void*)key, (void*)val);
        vcall3(self->o28, 0xC, (void*)key, (void*)val);
    }
}

void fn_1_108E60(SndPart* self) {
    void* reg = lbl_1_bss_12C5C;
    void* ent0 = fn_1_4EDD8(reg, self->s1C);
    s32 lim = *(s32*)((u8*)lbl_1_bss_28B0 + 0x194);
    void* e = fn_1_4EDC8(reg, self->s1C);
    u8 on = 0;

    if (e != 0) {
        s32 mode = self->s20;
        if (mode == 1) {
            s32 v = *(s32*)((u8*)e + 0xC70);
            u32 fl = *(u32*)(*(u8**)((u8*)ent0 + 0x40) + 4);
            on = (u8)(v >= lim && fl != 0);
        } else if (mode == 2) {
            s32 v = *(s32*)((u8*)e + 0xC70);
            on = (u8)((v >> 31) + ((u32)lim >> 31) + ((u32)v >= (u32)lim));
            if (on != 0) {
                void* o = fn_1_E8238(lbl_1_bss_3AEC0, lbl_1_data_160E4, self->s1C);
                if (o == 0) {
                    o = fn_1_E8238(lbl_1_bss_3AEC0, lbl_1_data_160F0, self->s1C);
                }
                on = (u8)(o != 0 && *((u8*)o + 0x44) != 0);
            }
        } else if (mode == 3) {
            on = 0;
        } else if (mode == 4) {
            u8* p8 = *(u8**)((u8*)e + 8);
            u8* p88 = *(u8**)(p8 + 0x88);
            u32 fl = *(u32*)(p88 + 4);
            f32 fv = *(f32*)(p8 + 0xBC);
            on = (u8)(lbl_1_rodata_15E9C == fv || ((fl >> 9) & 1) != 0);
        } else {
            s32 v = *(s32*)((u8*)e + 0xC70);
            on = (u8)((v >> 31) + ((u32)lim >> 31) + ((u32)v >= (u32)lim));
        }
    }

    if (on != 0) {
        f32 v3[3];
        if (lbl_1_bss_448C4 == 0) {
            lbl_1_bss_448C4 = 1;
            lbl_1_bss_448C0 = lbl_1_rodata_15EA0;
        }
        v3[0] = *(f32*)((u8*)self->o24 + 0x30);
        v3[1] = *(f32*)((u8*)self->o24 + 0x34);
        v3[2] = lbl_1_bss_448C0;
        fn_1_ED0E8(self->o24, v3);
        v3[0] = *(f32*)((u8*)self->o28 + 0x30);
        v3[1] = *(f32*)((u8*)self->o28 + 0x34);
        v3[2] = lbl_1_bss_448C0;
        fn_1_ED0E8(self->o28, v3);

        void* p = lbl_1_bss_84C0;
        void* q = *(void**)((u8*)p + 0x10);
        u32 r8 = *(u32*)((u8*)q + 0xC);
        f32 f5 = lbl_1_rodata_15EA4 * (f32)r8 / self->f2C;
        f32 frac = f5 - (f32)(s32)f5;
        f32 f1 = lbl_1_rodata_15E9C - lbl_1_rodata_15E98 * frac;
        if (f1 < lbl_1_rodata_15EA8) {
            f1 = -f1;
        }
        f32 v4[4] = {lbl_1_rodata_15E9C, lbl_1_rodata_15E9C, lbl_1_rodata_15E9C, f1};
        if (self->s20 == 4) {
            u8* p8 = *(u8**)((u8*)e + 8);
            u32 fl = *(u32*)(*(u8**)(p8 + 0x88) + 4);
            if ((fl & 0x200) != 0) {
                v4[0] = lbl_1_rodata_15EA8;
                v4[1] = lbl_1_rodata_15EA8;
                v4[2] = lbl_1_rodata_15E9C;
                v4[3] = f1;
            }
        }
        vcall2(self->o28, 0x28, v4);
        vcall2(self->o24, 0x2C, (void*)1);
        vcall2(self->o28, 0x2C, (void*)1);
    } else {
        vcall2(self->o24, 0x2C, (void*)0);
        vcall2(self->o28, 0x2C, (void*)0);
    }
}

SndPart* fn_1_109218(SndPart* self, void* arg) {
    fn_1_EE418(self, arg);
    self->vptr = (void*)lbl_1_data_160F8;
    self->flag78 = 1;
    fn_1_EFAD4(self, 1);
    vcall2(self, 0x2C, (void*)0);
    return self;
}
}
