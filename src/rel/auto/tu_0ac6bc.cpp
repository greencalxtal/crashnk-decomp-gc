// main_rel unit .text 0xAC6BC-0xACF34
#include "global.h"

// Scene holder passed to fn_1_AC6BC / fn_1_ACB98 / fn_1_AC914.
struct SceneHolder {
    void* a;    // 0x00 refcounted object
    void* b;    // 0x04 refcounted object
    u8 b8;      // 0x08
    s32 w0C;    // 0x0C
    s32 w10;    // 0x10
    s32 w14;    // 0x14
    s32 w18;    // 0x18
    f32 f1C;    // 0x1C
    u8 b20;     // 0x20
};

// Block of 0x20 bytes handed to the vcall at +0xAC of the render object.
struct SceneInfo {
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    f32 f2C;
};

// Stack parameter block for the vcall at +0x3E4.
struct SceneParams {
    u8 a;       // 0x30
    u8 b;       // 0x31
    u8 pad[2];
    s32 w34;    // 2
    s32 w38;    // 1
    f32 f3C;    // 59.94f
    u32 w40;    // object +0xC0
    s32 w44;    // -1
};

extern "C" {
extern void* lbl_1_bss_730;          // game object; +0x7C is the scene manager
extern char lbl_1_bss_2B9C8[];       // scene globals: object slots at +0x644, +0x758, +0x7CC
extern f32 lbl_1_rodata_15030;       // 1.0f
extern f32 lbl_1_rodata_15034;       // 0.0f
extern f32 lbl_1_rodata_15038;       // 59.94f
extern f32 lbl_1_bss_460C;
extern u8 lbl_1_bss_4610;
extern u32 lbl_802333A8;             // string-table pool handle
extern void* lbl_80233850;
extern void* lbl_802429E0;           // render object
extern char GXPal528IntDf[];
extern char lbl_1_data_10A50[];      // "_dispatcher"
extern char lbl_1_data_10A5C[];      // "overlays2"
extern char lbl_1_data_10A68[];      // "Scenes done"
extern char lbl_1_data_10A74[];      // "Crash Nitro Kart"

void fn_800590E4(void* p);
void fn_80006E00(void* p);
void* fn_80006E4C(u32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
u32 fn_80046988(s32 size);
void* fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005D484(void* self, void* data, void* value);
void fn_8006BD54(void* block, void* header);
void fn_800B33CC(void* self, s32 arg);
void fn_801666DC(s32 a, void* b);
void fn_80166744(s32 a, void* b);
void fn_80166BF0(void* a, void* b, void* c);
void* fn_1_1E9C8C(void* g);
void* fn_1_1E9FFC(void* g);
void* fn_1_19EE48(void* g);
void* fn_1_22C61C(void* g);
void* fn_8016797C(void* g);
void* fn_800A1190(void* g);
void* fn_800E0B34(s32 arg);
void* fn_8016A864(void* mem);
void fn_1_AC6B0(void* value);
}

#define VT(o, slot) (*(void**)((u8*)*(void**)(o) + (slot)))
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))
#define G_SLOT(off) (*(void**)(lbl_1_bss_2B9C8 + (off)))

struct RefObj {
    void* vt;
    u32 refs;
};

// Drops one reference (refs at +4) and frees the object at zero.
static inline void Release(void* p) {
    if (p != 0) {
        if ((--((RefObj*)p)->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Drops one reference to a count-prefixed block: count at p-4, block pointer at p-8.
static inline void ReleasePrefixed(void* p) {
    if (p != 0) {
        u32 n = FLD(p, -4, u32) - 1;
        FLD(p, -4, u32) = n;
        if (n == 0) {
            fn_8006BD54(FLD(p, -8, void*), (u8*)p - 8);
        }
    }
}

static void* PoolText(const char* text) {
    if (lbl_802333A8 == 0) {
        u32 h = fn_80046988(0x10);
        if (h != 0) {
            h = (u32)fn_8004679C((void*)h);
        }
        lbl_802333A8 = h;
    }
    return fn_800468DC((void*)lbl_802333A8, text);
}

extern "C" void fn_1_ACB98(void* self_) {
    SceneHolder* self = (SceneHolder*)self_;
    void* mgr = *(void**)((u8*)lbl_1_bss_730 + 0x7C);

    Release(self->b);
    self->b = fn_800A1190(mgr);

    void* spC = fn_800E0B34(0);
    ((void (*)(void*, s32))VT(spC, 0x11C))(spC, 0);

    if (lbl_802429E0 == 0) {
        void* m = fn_80006E4C(0xF0);
        if (m != 0) {
            m = fn_8016A864(m);
        }
        lbl_802429E0 = m;
    }
    u8* obj = (u8*)lbl_802429E0;
    FLD(obj, 0xE8, s32) += 1;
    u32 c0 = FLD(obj, 0xC0, u32);

    SceneParams sp30;
    sp30.a = 1;
    sp30.b = 1;
    sp30.w34 = 2;
    sp30.w38 = 1;
    sp30.f3C = lbl_1_rodata_15038;
    sp30.w40 = c0;
    sp30.w44 = -1;
    void* sp8;
    ((void (*)(void*, void*, void*, s32, u32, s32, s32, void*, f32))VT(spC, 0x3E4))(
        &sp8, spC, &sp30, 2, c0, 1, 0, (void*)&lbl_802429E0, lbl_1_rodata_15034);

    self->w14 = 1;
    self->w18 = 1;
    lbl_1_bss_460C = lbl_1_rodata_15030;
    lbl_1_bss_4610 = 0;
    FLD(obj, 0xB8, s32) = 0x280;
    FLD(obj, 0xBC, s32) = 0x1E0;
    if (FLD(obj, 0xB6, u8) != 0) {
        *(s16*)(GXPal528IntDf + 6) = 0x1E0;
        *(s16*)(GXPal528IntDf + 0xC) = 0x20;
    }
    self->w0C = FLD(obj, 0xB8, s32);
    self->w10 = FLD(obj, 0xBC, s32);

    SceneInfo info;
    info.w10 = 1;
    info.w14 = FLD(obj, 0xB8, s32);
    info.w18 = FLD(obj, 0xBC, s32);
    info.w1C = FLD(obj, 0xC4, s32);
    info.w20 = FLD(obj, 0xC8, s32);
    info.w24 = FLD(obj, 0xCC, s32);
    info.w28 = FLD(obj, 0xD0, s32);
    info.f2C = lbl_1_rodata_15030;

    if (lbl_802429E0 != 0) {
        void* o = lbl_802429E0;
        s32 n = FLD(o, 0xE8, s32) - 1;
        FLD(o, 0xE8, s32) = n;
        if (n <= 0) {
            ReleasePrefixed(FLD(o, 0xEC, void*));
            ReleasePrefixed(FLD(o, 0, void*));
            fn_80006E00(o);
            lbl_802429E0 = 0;
        }
    }

    ((void (*)(void*, void*))VT(spC, 0xAC))(spC, &info);
    ((void (*)(void*, void*))VT(self->b, 0x90))(self->b, spC);
    ((void (*)(void*, const char*, s32, s32))VT(self->b, 0x54))(
        self->b, lbl_1_data_10A74, self->w0C, self->w10);
    ((void (*)(void*, s32))VT(spC, 0x2B8))(spC, 0);
    ((void (*)(void*, s32))VT(spC, 0xF8))(spC, -1);
    ((void (*)(void*, s32))VT(spC, 0x394))(spC, 1);
    void* r = ((void* (*)(void*))VT(self->b, 0x8C))(self->b);
    ((void (*)(void*, s32))VT(r, 0x234))(r, 1);
    Release(spC);
}

extern "C" void* fn_1_AC6BC(void* self_) {
    SceneHolder* self = (SceneHolder*)self_;
    self->a = 0;
    self->b = 0;
    self->b8 = 0;
    self->f1C = lbl_1_rodata_15030;
    self->b20 = 0;
    void* mgr = *(void**)((u8*)lbl_1_bss_730 + 0x7C);

    fn_1_ACB98(self_);

    Release(self->a);
    self->a = fn_8016797C(mgr);
    void* objA = self->a;
    void* objB = self->b;
    if (objB != 0) {
        ((RefObj*)objB)->refs += 1;
    }
    Release(FLD(objA, 0x14, void*));
    FLD(objA, 0x14, void*) = objB;

    void* ret = ((void* (*)(void*))VT(self->b, 0x8C))(self->b);
    fn_800B33CC(ret, 0);

    Release(G_SLOT(0x7CC));
    G_SLOT(0x7CC) = fn_1_22C61C(mgr);
    fn_801666DC((s32)self->a, G_SLOT(0x7CC));

    Release(G_SLOT(0x644));
    void* o644 = fn_1_1E9FFC(mgr);
    G_SLOT(0x644) = o644;
    FLD(o644, 0x260, void*) = (void*)fn_1_AC6B0;

    Release(G_SLOT(0x758));
    G_SLOT(0x758) = fn_1_19EE48(mgr);
    fn_801666DC((s32)self->a, G_SLOT(0x758));

    void* a = self->a;
    void* meta = ((void* (*)(void*))VT(a, 0x4C))(a);
    void* obj = fn_80056688(meta, lbl_1_data_10A50);
    if (obj != 0 && fn_8005A5AC(obj, lbl_80233850) == 0) {
        obj = 0;
    }

    void* ctx = fn_1_1E9C8C(mgr);
    fn_8005D484(obj, self->a, ctx);
    Release(ctx);
    return self_;
}

extern "C" void* fn_1_AC914(void* self_, s16 flag) {
    SceneHolder* self = (SceneHolder*)self_;
    if (self == 0) {
        return 0;
    }
    fn_80166744((s32)self->a, G_SLOT(0x7CC));
    Release(G_SLOT(0x7CC));
    G_SLOT(0x7CC) = 0;
    fn_80166744((s32)self->a, G_SLOT(0x644));
    Release(G_SLOT(0x644));
    G_SLOT(0x644) = 0;
    fn_80166744((s32)self->a, G_SLOT(0x758));
    Release(G_SLOT(0x758));
    G_SLOT(0x758) = 0;

    void* overlays = PoolText(lbl_1_data_10A5C);
    void* scenes = PoolText(lbl_1_data_10A68);
    fn_80166BF0(self->a, overlays, scenes);
    ReleasePrefixed(scenes);
    ReleasePrefixed(overlays);
    Release(self->b);
    Release(self->a);
    if (flag > 0) {
        fn_80006E00(self);
    }
    return self_;
}
