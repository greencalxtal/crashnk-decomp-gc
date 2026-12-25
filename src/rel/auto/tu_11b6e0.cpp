// REL unit .text 0x11B6E0-0x11C754: post-race screen update and label alignment.
#include "postrace_inl.h"

extern "C" {
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_11C764(void* o, s32 n);
void* fn_1_11C7B0(void* owner, void* text, void* font);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
u8 fn_1_4B5BC(void* a, s32 b);
void fn_1_6C3A8(void* stream, void* vec);
void* fn_1_6C4B4(void* stream);
void* fn_1_9F9C(void* a, void* b);
void fn_8005BAB8(void* list, s32 newCount);
void fn_800A6EE0(void* m, void* v);
void fn_800A70F4(f32* m, const f32* s);
void fn_800AAE38(f32* q, f32 ax, f32 ay, f32 az);
void fn_8011318C(void* a, void* b);
}

extern char lbl_1_data_16DB0[];
extern void* lbl_1_bss_C50C;
extern signed char lbl_1_bss_4821C, lbl_1_bss_48224, lbl_1_bss_4822C;
extern signed char lbl_1_bss_48234, lbl_1_bss_4823C, lbl_1_bss_48244;
extern f32 lbl_1_bss_48218, lbl_1_bss_48220, lbl_1_bss_48228;   // angles, degrees
extern f32 lbl_1_bss_48230, lbl_1_bss_48238, lbl_1_bss_48240;   // degrees per second
extern f32 lbl_1_rodata_16008;   // 0.5
extern f32 lbl_1_rodata_1600C;   // 20.0
extern f32 lbl_1_rodata_16040;   // 640.0
extern f32 lbl_1_rodata_16048;   // 320.0
extern f32 lbl_1_rodata_16074;   // 135.0
extern f32 lbl_1_rodata_16078;   // 60.0
extern f32 lbl_1_rodata_1607C;   // 90.0
extern f32 lbl_1_rodata_16080;   // 360.0
extern f32 lbl_1_rodata_16084;   // pi/180

static inline void init_once(signed char& guard, f32& value, f32 init) {
    if (!guard) {
        value = init;
        guard = 1;
    }
}

static inline void spin(f32& angle, f32 speed, f32 dts) {
    angle = speed * dts + angle;
    if (angle > lbl_1_rodata_16080) {
        angle = angle - lbl_1_rodata_16080;
    }
}

static inline void update_child(void* child, s32 dt) {
    if (child) {
        TCALL(FnObjInt, child, 4, 0x18)(child, dt);
    }
}

static inline void attach_child(char* self, void* child) {
    void* parent = FLD(void*, self, 0x34);
    fn_80112E94(parent, TCALL(FnRetPtr, child, 4, 0x14)(child));
}

static inline void remove_child(char* self) {
    void* child = FLD(void*, self, 0x60);
    void* parent = FLD(void*, self, 0x34);
    fn_8011318C(parent, TCALL(FnRetPtr, child, 4, 0x14)(child));
    child = FLD(void*, self, 0x60);
    TCALL(FnObjInt, child, 4, 0x8)(child, -1);
    void* mgr = *(void**)child;
    VCALL(FnObjPtr, mgr, 0x2C)(mgr, child);
    FLD(void*, self, 0x60) = 0;
}

// Runs the layout's slot 0x1C on child with the rect at layout+off.
static inline void place_child(char* self, void* child, s32 off) {
    char* lay = FLD(char*, self, 0x38);
    TCALL(FnSelfIntPtrF, child, 4, 0x1C)(child, FLD(s32, lay, 0x198), lay + off, FLD(f32, lay, 0x19C));
}

static inline void color_child(char* self, s32 slot) {
    char* lay = FLD(char*, self, 0x38);
    fn_1_119C44(FLD(void*, self, slot), lay + 0xC0, lay + 0xD0);
    lay = FLD(char*, self, 0x38);
    char* child = FLD(char*, self, slot);
    FLD(f32, child, 0x40) = FLD(f32, lay, 0xC0);
    FLD(f32, child, 0x44) = FLD(f32, lay, 0xC4);
    FLD(f32, child, 0x48) = FLD(f32, lay, 0xC8);
    FLD(f32, child, 0x4C) = FLD(f32, lay, 0xCC);
    FLD(f32, child, 0x50) = FLD(f32, lay, 0xD0);
    FLD(f32, child, 0x54) = FLD(f32, lay, 0xD4);
    FLD(f32, child, 0x58) = FLD(f32, lay, 0xD8);
    FLD(f32, child, 0x5C) = FLD(f32, lay, 0xDC);
    fn_1_11C764(child, 0x3C);
}

// Creates the announcement label named by data+nameOff into self+slot.
static inline void announce(char* self, s32 slot, s32 nameOff) {
    char* data = lbl_1_data_16DB0;
    u8 text[0x40];
    fn_1_13A2DC(text, 0x40, data + 0x108, fn_1_9F9C(data + 0x120, data + nameOff));
    FLD(void*, self, slot) = fn_1_11C7B0(FLD(void*, self, 0), text, data + 0x138);
    FLD(s32, FLD(void*, self, slot), 0x6C) = 1;
    char* child = FLD(char*, self, slot);
    f32* pos = (f32*)(FLD(char*, self, 0x38) + 0x1AC);
    fn_800A6EE0(FLD(char*, child, 0x30) + 0x20, pos);
    FLD(f32, child, 0x34) = pos[0];
    FLD(f32, child, 0x38) = pos[1];
    FLD(f32, child, 0x3C) = pos[2];
    place_child(self, FLD(void*, self, slot), 0x1A0);
    color_child(self, slot);
    attach_child(self, FLD(void*, self, slot));
}

static inline void set_item(void* item, char* text) {
    char line[0x80];
    set_label_text(item, text, line);
    fn_1_1E4284(FLD(void*, item, 0x28), text, 0, lbl_1_rodata_16054);
    fn_8005BAB8(FLD(void*, FLD(void*, item, 0x2C), 0x20), 0);
    reset_item_lists(item);
}

extern "C" void fn_1_11B6E0(char* self, s32 dt) {
    char* data = lbl_1_data_16DB0;
    tick_timer(self, dt);
    if (FLD(u8, self, 0x10)) {
        steer(self, dt);
    }
    update_child(FLD(void*, self, 0x40), dt);
    update_child(FLD(void*, self, 0x44), dt);
    update_child(FLD(void*, self, 0x48), dt);
    update_child(FLD(void*, self, 0x4C), dt);
    update_child(FLD(void*, self, 0x50), dt);
    update_child(FLD(void*, self, 0x54), dt);
    update_child(FLD(void*, self, 0x58), dt);
    update_child(FLD(void*, self, 0x5C), dt);
    update_child(FLD(void*, self, 0x60), dt);

    if (FLD(void*, self, 0x54)) {
        init_once(lbl_1_bss_4821C, lbl_1_bss_48218, lbl_1_rodata_16074);
        init_once(lbl_1_bss_48224, lbl_1_bss_48220, lbl_1_rodata_16078);
        init_once(lbl_1_bss_4822C, lbl_1_bss_48228, lbl_1_rodata_1607C);
        init_once(lbl_1_bss_48234, lbl_1_bss_48230, lbl_1_rodata_16018);
        init_once(lbl_1_bss_4823C, lbl_1_bss_48238, lbl_1_rodata_16018);
        init_once(lbl_1_bss_48244, lbl_1_bss_48240, lbl_1_rodata_16018);
        f32 dts = lbl_1_rodata_16058 * (f32)dt;
        spin(lbl_1_bss_48218, lbl_1_bss_48230, dts);
        spin(lbl_1_bss_48220, lbl_1_bss_48238, dts);
        spin(lbl_1_bss_48228, lbl_1_bss_48240, dts);
        f32 q[4];
        fn_800AAE38(q, lbl_1_rodata_16084 * lbl_1_bss_48218, lbl_1_rodata_16084 * lbl_1_bss_48220,
                    lbl_1_rodata_16084 * lbl_1_bss_48228);
        fn_1_6C3A8(FLD(void*, FLD(void*, self, 0x54), 0x38), q);
        f32 scale[3];
        scale[0] = scale[1] = scale[2] = lbl_1_rodata_1600C;
        fn_800A70F4((f32*)fn_1_6C4B4(FLD(void*, FLD(void*, self, 0x54), 0x38)), scale);
    }

    if (FLD(s32, self, 0x64) > 0) {
        if (fn_1_4B5BC(data + 0x10C, 0)) {
            FLD(s32, self, 0x64) -= dt;
            if (FLD(s32, self, 0x64) <= 0) {
                announce(self, 0x48, 0x12C);
                FLD(s32, self, 0x64) = 0;
                FLD(s32, self, 0x68) = FLD(s32, FLD(void*, self, 0x38), 0x228);
                void* other = FLD(void*, self, 0x4C);
                if (other) {
                    FLD(s32, other, 0x6C) = 0;
                    place_child(self, FLD(void*, self, 0x4C), 0x1B8);
                }
            }
        } else {
            FLD(s32, self, 0x64) = 0;
            FLD(s32, self, 0x68) = FLD(s32, FLD(void*, self, 0x38), 0x228);
        }
    }

    if (FLD(s32, self, 0x68) > 0) {
        FLD(s32, self, 0x68) -= dt;
        if (FLD(s32, self, 0x68) <= 0) {
            void* race = FLD(void*, self, 0x3C);
            if (FLD(s32, race, 0x10) == FLD(s32, race, 0x14)) {
                announce(self, 0x5C, 0x144);
                FLD(s32, self, 0x68) = 0;
                if (FLD(void*, self, 0x48)) {
                    FLD(s32, FLD(void*, self, 0x48), 0x6C) = 0;
                    place_child(self, FLD(void*, self, 0x48), 0x1B8);
                } else if (FLD(void*, self, 0x4C)) {
                    FLD(s32, FLD(void*, self, 0x4C), 0x6C) = 0;
                    place_child(self, FLD(void*, self, 0x4C), 0x1B8);
                }
            }
        }
    }

    if (FLD(s32, self, 0x70) >= 0 && FLD(void*, self, 0x5C) && FLD(s32, FLD(void*, self, 0x5C), 0x8) <= 0) {
        FLD(s32, self, 0x6C) -= dt;
        if (FLD(s32, self, 0x6C) < 0) {
            FLD(s32, self, 0x6C) = FLD(s32, FLD(void*, self, 0x38), 0x22C);
            u32 ms = FLD(u32, lbl_1_bss_C50C, 0x60C) + FLD(s32, self, 0x70) * 1000;
            u8 time[0x40];
            fn_1_13A2DC(time, 0x40, data + 0x154, ms / 60000, ms / 1000 % 60, ms / 10 % 100);
            u8 text[0x40];
            fn_1_13A2DC(text, 0x40, data + 0x164, fn_1_9F9C(data + 0x120, data + 0x16C), time);
            if (FLD(s32, self, 0x70) > 0) {
                if (!FLD(void*, self, 0x60)) {
                    FLD(void*, self, 0x60) = fn_1_11C7B0(FLD(void*, self, 0), data + 0x17C, data + 0x138);
                    color_child(self, 0x60);
                    attach_child(self, FLD(void*, self, 0x60));
                    void* ref = FLD(void*, self, 0x44);
                    f32* p = (f32*)TCALL(FnRetPtr, ref, 4, 0x10)(ref);
                    f32 v[3];
                    v[0] = p[0];
                    v[1] = p[1];
                    v[2] = p[2];
                    v[0] = v[0] + FLD(f32, FLD(void*, self, 0x44), 0x70);
                    void* child = FLD(void*, self, 0x60);
                    TCALL(FnObjPtr, child, 4, 0xC)(child, v);
                }
                u8 count[0x10];
                fn_1_13A2DC(count, 0x10, data + 0x180, -FLD(s32, self, 0x70));
                set_item(FLD(void*, self, 0x60), (char*)count);
            } else if (FLD(s32, self, 0x70) != 0) {
                remove_child(self);
            }
            FLD(s32, self, 0x70)--;
            set_item(FLD(void*, self, 0x44), (char*)text);
        }
    } else if (FLD(void*, self, 0x60)) {
        remove_child(self);
    }
}

// Aligns the label horizontally by its mode (self+0x6C) and width (self+0x70).
extern "C" void fn_1_11C650(char* self, f32* pos) {
    f32 v[3];
    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    if (!FLD(u8, self, 0x24)) {
        switch (FLD(s32, self, 0x6C)) {
        case 1:
            v[0] = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, self, 0x70));
            break;
        case 2:
        case 3:
            v[0] = lbl_1_rodata_16008 * (lbl_1_rodata_16048 - FLD(f32, self, 0x70));
            break;
        case 4:
        case 5:
            v[0] = lbl_1_rodata_16008 * (lbl_1_rodata_16048 - FLD(f32, self, 0x70)) + lbl_1_rodata_16048;
            break;
        }
    }
    fn_800A6EE0(FLD(char*, self, 0x30) + 0x20, v);
    FLD(f32, self, 0x34) = v[0];
    FLD(f32, self, 0x38) = v[1];
    FLD(f32, self, 0x3C) = v[2];
}
