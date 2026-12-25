// main_rel unit .text 0x11C764-0x11D5F0: post-race label objects.
#include "postrace_inl.h"

extern "C" {
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_184708(void* self, void* arg);
void* fn_1_1E20F8(void* a);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
void fn_1_1E4350(void* a, void* b);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, void* vec);
void* fn_1_6C4B4(void* stream);
void* fn_1_F765C(void* a);
void fn_8005BAB8(void* list, s32 newCount);
void fn_800A70D8(f32* out, const f32* s);
void fn_800A70F4(f32* m, const f32* s);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void fn_800AAE38(f32* q, f32 ax, f32 ay, f32 az);
void* fn_800F5AD0(void* a);
void* fn_80134B3C(void* a);
}

extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern signed char lbl_1_bss_48209;
extern f32 lbl_1_bss_4820C[3];
extern char lbl_1_data_16E6C[];   // "defaultfont"
extern char lbl_1_data_179CC[];
extern char lbl_1_data_17A2C[];
extern f32 lbl_1_rodata_16008;   // 0.5
extern f32 lbl_1_rodata_16028;   // 40.0
extern f32 lbl_1_rodata_1607C;   // 90.0
extern f32 lbl_1_rodata_16080;   // 360.0
extern f32 lbl_1_rodata_16084;   // pi/180
extern f32 lbl_1_rodata_16088;   // pi/2
extern f32 lbl_1_rodata_1608C;   // 0.85
extern f32 lbl_1_rodata_16090;   // 0.65

extern "C" void* fn_1_11C81C(void* mem, void* owner, char* text, char* font);

// Owner's allocator: alloc sits at vtable offset 0x1C.
struct Alloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);
};

// Sets the fade time; zero applies the colour pair at +0x40/+0x50 at once.
extern "C" void fn_1_11C764(void* o, s32 n) {
    FLD(s32, o, 0x68) = n;
    if (FLD(s32, o, 0x68)) {
        FLD(s32, o, 0x64) = -1;
    } else {
        FLD(s32, o, 0x64) = 0;
        fn_1_119C44(o, (char*)o + 0x40, (char*)o + 0x50);
    }
}

extern "C" void* fn_1_11C7B0(void* owner, char* text, char* font) {
    void* entry = ((Alloc*)owner)->alloc(0x78);
    if (entry != 0) {
        entry = fn_1_11C81C(entry, owner, text, font);
    }
    return entry;
}

extern "C" void* fn_1_11C81C(void* mem, void* owner, char* text, char* font) {
    char* o = (char*)mem;
    FLD(void*, o, 0x0) = owner;
    FLD(void*, o, 0x4) = lbl_1_data_17A2C;
    FLD(s32, o, 0x8) = 0;
    FLD(f32, o, 0xC) = lbl_1_rodata_16054;
    FLD(u8, o, 0x10) = 0;
    FLD(f32, o, 0x14) = lbl_1_rodata_16018;
    FLD(f32, o, 0x18) = lbl_1_rodata_16018;
    FLD(f32, o, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, o, 0x20) = 0;
    FLD(u8, o, 0x24) = 0;
    FLD(void*, o, 0x4) = lbl_1_data_179CC;
    FLD(void*, o, 0x28) = 0;
    FLD(void*, o, 0x2C) = 0;
    FLD(void*, o, 0x30) = 0;
    FLD(f32, o, 0x34) = lbl_1_rodata_16018;
    FLD(f32, o, 0x38) = lbl_1_rodata_16018;
    FLD(f32, o, 0x3C) = lbl_1_rodata_16018;
    FLD(s32, o, 0x64) = 0;
    FLD(s32, o, 0x68) = 0;
    FLD(s32, o, 0x6C) = 0;
    FLD(f32, o, 0x70) = lbl_1_rodata_16018;
    FLD(f32, o, 0x40) = lbl_1_rodata_16054;
    FLD(f32, o, 0x44) = lbl_1_rodata_16054;
    FLD(f32, o, 0x48) = lbl_1_rodata_16054;
    FLD(f32, o, 0x4C) = lbl_1_rodata_16054;
    FLD(f32, o, 0x50) = lbl_1_rodata_16054;
    FLD(f32, o, 0x54) = lbl_1_rodata_16054;
    FLD(f32, o, 0x58) = lbl_1_rodata_16054;
    FLD(f32, o, 0x5C) = lbl_1_rodata_16054;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, o, 0x28));
    FLD(void*, o, 0x28) = fn_1_1E20F8(pool);
    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, o, 0x30));
    FLD(void*, o, 0x30) = fn_80134B3C(pool);
    FLD(void*, o, 0x74) = fn_1_F765C(font ? font : lbl_1_data_16E6C);
    fn_1_1E4350(FLD(void*, o, 0x28), FLD(void*, o, 0x74));

    char line[0x80];
    set_label_text(o, text, line);
    fn_1_1E4284(FLD(void*, o, 0x28), text, 0, lbl_1_rodata_16054);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, o, 0x2C));
    FLD(void*, o, 0x2C) = fn_800F5AD0(pool);
    fn_80112E94(FLD(void*, o, 0x30), FLD(void*, o, 0x2C));
    fn_8005BAB8(FLD(void*, FLD(void*, o, 0x2C), 0x20), 0);
    reset_item_lists(o);
    return o;
}

extern "C" void fn_1_11CB88(char* self, s32 dt) {
    tick_timer(self, dt);
    if (FLD(u8, self, 0x10)) {
        steer(self, dt);
    }

    f32 dts = lbl_1_rodata_16058 * (f32)dt;
    FLD(f32, self, 0x50) = lbl_1_rodata_1607C * dts + FLD(f32, self, 0x50);
    if (FLD(f32, self, 0x50) > lbl_1_rodata_16080) {
        FLD(f32, self, 0x50) = FLD(f32, self, 0x50) - lbl_1_rodata_16080;
    }

    for (s32 i = 0; i < 3; i++) {
        if (FLD(u8, self, 0x48) && FLD(s32, self, 0x8) <= 0) {
            if (FLD(f32, self, 0x4C) < FLD(f32, FLD(void*, self, 0x44), 0x148)) {
                FLD(f32, self, 0x4C) = FLD(f32, self, 0x4C) + FLD(f32, FLD(void*, self, 0x44), 0x14C) * dts;
                if (FLD(f32, self, 0x4C) >= FLD(f32, FLD(void*, self, 0x44), 0x148)) {
                    FLD(f32, self, 0x4C) = FLD(f32, FLD(void*, self, 0x44), 0x148);
                }
            }
            TCALL(FnObjPtr, self, 4, 0xC)(self, self + 0x28);
        }

        s32 slot = 0x38 + i * 4;
        f32 q[4];
        if (FLD(u8*, self, 0x54)[i]) {
            fn_800AAE38(q, lbl_1_rodata_16088, lbl_1_rodata_16084 * FLD(f32, self, 0x50), lbl_1_rodata_16018);
            fn_1_6C3A8(FLD(void*, FLD(void*, self, slot), 0x38), q);
            void* node = *FLD(void**, FLD(void*, self, slot), 0x38);
            FLD(u32, node, 0x24) &= ~2;
        } else {
            fn_800AAE38(q, lbl_1_rodata_16088, lbl_1_rodata_16018, lbl_1_rodata_16018);
            fn_1_6C3A8(FLD(void*, FLD(void*, self, slot), 0x38), q);
            void* node = *FLD(void**, FLD(void*, self, slot), 0x38);
            FLD(u32, node, 0x24) |= 2;
        }

        f32 scale[3];
        scale[0] = scale[1] = scale[2] = FLD(f32, self, 0x4C);
        fn_800A70F4((f32*)fn_1_6C4B4(FLD(void*, FLD(void*, self, slot), 0x38)), scale);
        FLD(u8, *FLD(void**, FLD(void*, self, slot), 0x38), 0xF8) = 1;

        if (!lbl_1_bss_48209) {
            lbl_1_bss_48209 = 1;
            lbl_1_bss_4820C[0] = lbl_1_bss_4820C[1] = lbl_1_bss_4820C[2] = lbl_1_rodata_16054;
        }
        void* node = *FLD(void**, FLD(void*, self, slot), 0x38);
        FLD(f32, node, 0xEC) = lbl_1_bss_4820C[0];
        FLD(f32, node, 0xF0) = lbl_1_bss_4820C[1];
        FLD(f32, node, 0xF4) = lbl_1_bss_4820C[2];
        fn_1_184708(FLD(void*, node, 0x1C), node);

        void* child = FLD(void*, self, slot);
        TCALL(FnObjInt, child, 4, 0x18)(child, dt);
    }
}

// Lays out the three children along x, spaced by the current scale.
extern "C" void fn_1_11D078(char* self, f32* pos) {
    void* cfg = FLD(void*, self, 0x44);
    f32 t = (FLD(f32, self, 0x4C) - lbl_1_rodata_16028) / (FLD(f32, cfg, 0x148) - lbl_1_rodata_16028);
    f32 lo = FLD(f32, cfg, 0x150);
    f32 step = t * (FLD(f32, cfg, 0x154) - lo) + lo;
    f32 v[3];
    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    void* c0 = FLD(void*, self, 0x38);
    TCALL(FnObjPtr, c0, 4, 0xC)(c0, v);
    v[0] = v[0] + step;
    void* c1 = FLD(void*, self, 0x3C);
    TCALL(FnObjPtr, c1, 4, 0xC)(c1, v);
    v[0] = v[0] + step;
    void* c2 = FLD(void*, self, 0x40);
    TCALL(FnObjPtr, c2, 4, 0xC)(c2, v);
    FLD(f32, self, 0x28) = pos[0];
    FLD(f32, self, 0x2C) = pos[1];
    FLD(f32, self, 0x30) = pos[2];
}

extern "C" void fn_1_11D17C(char* self, f32* pos) {
    f32 v[3];
    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    fn_1_6C33C(FLD(void*, self, 0x38), v);
    FLD(f32, self, 0x2C) = pos[0];
    FLD(f32, self, 0x30) = pos[1];
    FLD(f32, self, 0x34) = pos[2];
}

// Bouncing model: velocity at +0x40, angles at +0x4C, limits at +0x58.
extern "C" void fn_1_11D1EC(char* self, s32 dt) {
    tick_timer(self, dt);
    if (FLD(u8, self, 0x10)) {
        steer(self, dt);
    }
    void* child = FLD(void*, self, 0x70);
    TCALL(FnObjInt, child, 4, 0x18)(child, dt);

    f32 ms = (f32)dt;
    FLD(f32, self, 0x4C) = FLD(f32, self, 0x4C) + FLD(f32, self, 0x40) * ms;
    FLD(f32, self, 0x50) = FLD(f32, self, 0x50) + FLD(f32, self, 0x44) * ms;
    FLD(f32, self, 0x54) = FLD(f32, self, 0x54) + FLD(f32, self, 0x48) * ms;
    for (s32 i = 0; i < 3; i++) {
        char* p = self + i * 4;
        if ((FLD(f32, p, 0x40) < lbl_1_rodata_16018) != (FLD(f32, p, 0x4C) >= FLD(f32, p, 0x58))) {
            FLD(f32, p, 0x4C) = FLD(f32, p, 0x58);
            FLD(f32, p, 0x40) = -FLD(f32, p, 0x40);
            FLD(f32, p, 0x58) = -FLD(f32, p, 0x58);
        }
    }
    fn_800A7450(FLD(char*, self, 0x34) + 0x20, FLD(f32, self, 0x4C), FLD(f32, self, 0x50), FLD(f32, self, 0x54));

    f32 s[3];
    if (FLD(s32, lbl_1_bss_28B0, 0x4C) > 2) {
        s[0] = lbl_1_rodata_1608C;
        s[1] = lbl_1_rodata_16008;
        s[2] = lbl_1_rodata_16054;
        fn_800A70D8((f32*)(FLD(char*, self, 0x34) + 0x20), s);
    } else {
        s[0] = lbl_1_rodata_16054;
        s[1] = lbl_1_rodata_16090;
        s[2] = lbl_1_rodata_16054;
        fn_800A70D8((f32*)(FLD(char*, self, 0x34) + 0x20), s);
    }
}
