// REL unit .text 0x5F8B8..0x5FDA8 (hot census functions, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the HUD speed-slot driver
// (fn_1_5FB4C) and the speed-class icon selector (fn_1_5F8B8). Offsets, calls
// and arguments from the retail disassembly (tu_05d6c8.s). fn_1_106270 takes
// (object, enable, pos, b, scale) and hands the last three to fn_1_1031B8
// when it creates the widget: fn_1_5FB4C passes its own third and fourth
// arguments and the speed factor; in fn_1_5F8B8 retail leaves them as
// whatever the caller had in r5/r6/f1, written here as 0.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_106270(void*, s32, void*, s32, f32);
void* fn_1_4EDD8(void*, s32);
void fn_1_1035B0(void*, void*, s32, s32);
void fn_1_1031B8(void*, void*, void*, s32, s32, f32, f32);
}

extern void* lbl_1_bss_12C5C;
extern u8 lbl_1_data_B318[];

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

// Widget mode byte -> HUD slot id (retail jump table at .data 0xC984).
static s32 mode_id(u8 m) {
    switch (m) {
    case 1: return 0;
    case 2: return 2;
    case 3: return 3;
    case 14: return 1;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 13: return 7;
    case 10: return 8;
    case 11: return 9;
    case 12: return 0xA;
    case 15: return 0xB;
    case 7: return 0xC;
    case 8: return 0xD;
    case 9: return 0xE;
    case 16: return 0xF;
    case 17: return 0x10;
    case 18: return 0x11;
    case 19: return 0x12;
    case 20: return 0x13;
    case 21: return 0x14;
    case 22: return 0x15;
    case 23: return 0x16;
    case 24: return 0x17;
    case 25: return 0x18;
    case 26: return 0x19;
    default: return 0;
    }
}

static s32 is(void* self, s32 cls, s32 id) {
    return *(s32*)B(self, 0xCDC) == 1 && cls == id;
}

// Speed slots: clamped speed factor, one slot enabled per speed class.
extern "C" void fn_1_5FB4C(void* self, s32, void* pos, s32 b) {
    void* scene = *(void**)B(self, 8);
    f32 x = *(f32*)B(scene, 0x6C) / 24.0f;
    if (x >= 1.0f) x = 1.0f;
    f32 t = 0.0f;
    if (x > 0.0f) {
        t = *(f32*)B(scene, 0x6C) / 24.0f;
        if (t >= 1.0f) t = 1.0f;
    }
    s32 cls = 0;
    if (*(s32*)B(self, 0x8B0) != -1 && 0.1f < t) cls = *(s32*)B(scene, 0x2C);

    fn_1_106270(B(self, 0xA88), is(self, cls, 0xF), pos, b, t);
    fn_1_106270(B(self, 0xAAC), is(self, cls, 0x10), pos, b, t);
    fn_1_106270(B(self, 0xAD0), is(self, cls, 0x11), pos, b, t);
    fn_1_106270(B(self, 0xAF4), is(self, cls, 0x14) || is(self, cls, 0x12), pos, b, t);
    fn_1_106270(B(self, 0xB18), is(self, cls, 0x13), pos, b, t);
    fn_1_106270(B(self, 0xB3C), is(self, cls, 0x15), pos, b, t);
    fn_1_106270(B(self, 0xB60), is(self, cls, 0x16), pos, b, t);
    fn_1_106270(B(self, 0xB84), is(self, cls, 0x5), pos, b, t);
}

// Speed-class icon: picks the icon string for the current class/state.
extern "C" void fn_1_5F8B8(void* self, void* ui) {
    u8* data = lbl_1_data_B318;
    s32 en = 0;
    if (*(s32*)B(self, 0xCDC) == 1 && *(u8*)B(*(void**)B(self, 8), 0x38) != 0) en = 1;
    fn_1_106270(B(self, 0x9D4), en, 0, 0, 0.0f);

    u8* icon = 0;
    s32 idx = *(s32*)B(self, 0x8B0);
    if (idx != -1) {
        void* ent = (void*)fn_1_4EDD8(lbl_1_bss_12C5C, idx);
        void* p4 = *(void**)B(ent, 4);
        f32 f = *(f32*)B(p4, 0x4C8);
        if (f > 0.0f && *(u32*)B(self, 0xC60) != *(u32*)B(ent, 0x18)) {
            if (*(u32*)B(ent, 0x18) == 3) {
                fn_1_1035B0(ui, B(self, 0x58), mode_id(*(u8*)B(self, 0xC)), 2);
            }
            s32 st = *(s32*)B(p4, 0x4C0);
            if (st == 6 || st == 9 || st == 10) {
                icon = B(data, 0x162C);
            } else if ((st >= 0 && st <= 5) || st == 7 || st == 11) {
                icon = *(u8*)B(*(void**)B(self, 8), 0x30) != 0 ? B(data, 0x163C)
                                                              : B(data, 0x1654);
            }
        }
        *(u32*)B(self, 0xC60) = *(u32*)B(ent, 0x18);
    } else if (*(s32*)B(self, 0xCDC) == 1 && *(s32*)B(self, 0x9F0) == 2) {
        icon = *(u8*)B(*(void**)B(self, 8), 0x30) != 0 ? B(data, 0x163C) : B(data, 0x1654);
    }
    if (icon != 0) {
        fn_1_1031B8(ui, icon, B(self, 0x58), 0, 0, 0.0f, 1.0f);
    }
}
