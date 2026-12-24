// main_rel unit .text 0xAE06C-0xAE514
// fn_1_AE06C: lazily creates the global objects in lbl_*_bss slots, picks a
// config entry through fn_1_6EE4 and swaps the owner's held item (refcounted at +4).
// fn_1_AE338: releases the owner's item and the global objects, optionally frees.
#include "global.h"

struct Item {
    u8 pad0[4];
    s32 refs;
};

struct Cfg {
    u8 pad0[4];
    s32 refs;
    s32 count;
    u8 pad1[4];
    Item** entries;
};

struct Owner {
    void* ctx;
    Item* cur;
};

typedef void* (*VFn)(void*, s32);

static void* vcall(void* obj, s32 off, s32 arg) {
    VFn f = (VFn)(*(void***)obj)[off / 4];
    return f(obj, arg);
}

extern u8 lbl_1_data_10AA8[];
extern void* lbl_1_bss_B130;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_3ECF0;
extern void* lbl_1_bss_2B3D4;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_4A250;

extern "C" void* fn_1_364E4(void* t, void* ctx);
extern "C" void* fn_1_F87C8(void* t, void* ctx);
extern "C" void fn_1_F92E0(void* v);
extern "C" void* fn_1_FB1E4(void* t, void* ctx);
extern "C" void fn_1_FB294(void* v);
extern "C" void* fn_1_A9FC4(void* t, void* ctx);
extern "C" char* fn_1_AE5EC(s32 idx);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);
extern "C" void* fn_1_AA070(void* self, s16 arg);
extern "C" void* fn_1_FB1EC(void* self, s16 arg);
extern "C" void* fn_1_F8DB4(void* self, s16 arg);
extern "C" void* fn_1_36B70(void* self, s16 arg);

extern "C" Owner* fn_1_AE06C(Owner* self, void* ctx) {
    u8* base = lbl_1_data_10AA8;
    u8* sel;
    u8* x;
    char* d;
    u8 buf[0x100];
    Cfg* cfg;
    s32 i;

    self->ctx = ctx;
    self->cur = 0;

    if (lbl_1_bss_B130 == 0) {
        void* t = vcall(ctx, 0x1C, 0x3C);
        void* r = 0;
        if (t) {
            r = fn_1_364E4(t, ctx);
        }
        lbl_1_bss_B130 = r;
    }
    if (lbl_1_bss_3ECE4 == 0) {
        void* t = vcall(ctx, 0x1C, 0x528);
        void* r = 0;
        if (t) {
            r = fn_1_F87C8(t, ctx);
        }
        lbl_1_bss_3ECE4 = r;
    }
    fn_1_F92E0(lbl_1_bss_3ECE4);
    if (lbl_1_bss_3ECF0 == 0) {
        void* t = vcall(ctx, 0x1C, 0x98);
        void* r = 0;
        if (t) {
            r = fn_1_FB1E4(t, ctx);
        }
        lbl_1_bss_3ECF0 = r;
    }
    fn_1_FB294(lbl_1_bss_3ECF0);
    if (lbl_1_bss_2B3D4 == 0) {
        void* t = vcall(ctx, 0x1C, 0x14);
        void* r = 0;
        if (t) {
            r = fn_1_A9FC4(t, ctx);
        }
        lbl_1_bss_2B3D4 = r;
    }

    sel = base + 0x340;
    x = (u8*)lbl_1_bss_28B0;
    if (*(s32*)(x + 0x180) == 0) {
        if (*(s32*)(x + 0x184) == 4) {
            sel = base + 0x344;
        } else if (*(s32*)(x + 0x184) == 5) {
            sel = base + 0x34C;
        }
    }
    d = fn_1_AE5EC(*(s32*)(x + 0x17C));
    fn_1_13A2DC(buf, 0x100, (const char*)(base + 0x354), sel, d);

    cfg = (Cfg*)fn_1_6EE4(lbl_1_bss_E78, (char*)buf);
    if (cfg != 0) {
        for (i = 0; i < cfg->count; i++) {
            Item* e = cfg->entries[i];
            Item* old;
            if (e != 0 && fn_8005A5AC(e, lbl_1_bss_4A250) == 0) {
                e = 0;
            }
            if (e != 0) {
                e->refs += 1;
            }
            old = self->cur;
            if (old != 0) {
                old->refs -= 1;
                if (!(old->refs & 0x7FFFFF)) {
                    fn_800590E4(old);
                }
            }
            self->cur = e;
            if (self->cur != 0) {
                break;
            }
        }
        cfg->refs -= 1;
        if (!(cfg->refs & 0x7FFFFF)) {
            fn_800590E4(cfg);
        }
    }
    return self;
}

extern "C" Owner* fn_1_AE338(Owner* self, s32 flags) {
    void* v;
    Item* cur;

    if (self == 0) {
        return self;
    }
    cur = self->cur;
    if (cur != 0) {
        cur->refs -= 1;
        if (!(cur->refs & 0x7FFFFF)) {
            fn_800590E4(cur);
        }
    }
    self->cur = 0;

    v = lbl_1_bss_2B3D4;
    if (v != 0) {
        void* obj = *(void**)v;
        fn_1_AA070(v, -1);
        vcall(obj, 0x2C, (s32)lbl_1_bss_2B3D4);
        lbl_1_bss_2B3D4 = 0;
    }
    v = lbl_1_bss_3ECF0;
    if (v != 0) {
        void* obj = *(void**)v;
        fn_1_FB1EC(v, -1);
        vcall(obj, 0x2C, (s32)lbl_1_bss_3ECF0);
        lbl_1_bss_3ECF0 = 0;
    }
    v = lbl_1_bss_3ECE4;
    if (v != 0) {
        void* obj = *(void**)v;
        fn_1_F8DB4(v, -1);
        vcall(obj, 0x2C, (s32)lbl_1_bss_3ECE4);
        lbl_1_bss_3ECE4 = 0;
    }
    v = lbl_1_bss_B130;
    if (v != 0) {
        void* obj = *(void**)v;
        fn_1_36B70(v, -1);
        vcall(obj, 0x2C, (s32)lbl_1_bss_B130);
        lbl_1_bss_B130 = 0;
    }

    cur = self->cur;
    if (cur != 0) {
        cur->refs -= 1;
        if (!(cur->refs & 0x7FFFFF)) {
            fn_800590E4(cur);
        }
    }
    if ((s16)flags > 0) {
        fn_80006E00(self);
    }
    return self;
}
