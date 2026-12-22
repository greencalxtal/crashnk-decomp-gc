// REL unit .text 0x10023C..0x1002E8 (HUD): anchor position helpers.
// The reverse definition order gives the retail address order.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Anchor {
    u8 pad00[0x1C];
    s32 player;     // 0x1C
    u8 pad20[0xCC - 0x20];
    f32 height;     // 0xCC
};

struct Kart {
    u8 pad00[0x58];
    Vec3 pos;       // 0x58
};

struct Holder {
    u8 pad00[0xEC];
    u8* obj;        // 0xEC
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" const f32 lbl_1_rodata_15DA4; // 0.0f

extern "C" Kart* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_E84B4(s32 player, Vec3* in, Vec3* out);

extern "C" void fn_1_1002C8(Holder* self, Vec3* out) {
    *out = *(Vec3*)(self->obj + 0x30);
}

extern "C" void fn_1_10023C(Anchor* self, Vec3* out) {
    *out = fn_1_4EDC8(lbl_1_bss_12C5C, self->player)->pos;
    out->z += self->height;
    fn_1_E84B4(self->player, out, out);
    out->z = lbl_1_rodata_15DA4;
}
