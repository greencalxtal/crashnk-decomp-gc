// main_rel unit .text 0xDE44C-0xDE898

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define AT(T, p, off) (*(T*)((u8*)(p) + (off)))

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

struct BitWriter {
    u32 pad0;
    u8* data;    // 0x04
    u32 limit;   // 0x08
    u32 padC;
    u32 pos;     // 0x10
};

typedef void* (*VFnAlloc)(void*, s32);

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_48F78;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_3748[];
extern f32 lbl_1_rodata_157C4;

void fn_1_D0128(void* self, void* stream);
void fn_1_AA38(void* stream, u32 value, s32 bits);
void fn_1_DE898(f32* out, const f32* in);
void* fn_1_136A10(void* alloc, s32 a);
void fn_1_E0280(void* self, void* a2, f32 radius);
void fn_1_1698D0(void* manager, void* object);
}

static inline void writeFlag(BitWriter* s, u8 v) {
    u32 pos = s->pos;
    if (pos + 1 > s->limit) {
        return;
    }
    s->pos = pos + 1;
    if (v != 0) {
        s->data[pos >> 3] |= 1 << (pos & 7);
    } else {
        s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

// Serialiser: base item, the four kind flags and the state.
extern "C" void fn_1_DE44C(void* self, BitWriter* s) {
    fn_1_D0128(self, s);
    writeFlag(s, AT(u8, self, 0xE8));
    writeFlag(s, AT(u8, self, 0xE9));
    writeFlag(s, AT(u8, self, 0xEA));
    writeFlag(s, AT(u8, self, 0xEB));
    writeFlag(s, AT(s32, self, 0xE4) == 1);
    if (AT(s32, self, 0xE4) == 1) {
        fn_1_AA38(s, AT(u16, AT(void*, self, 0xD0), 0xA), 0x10);
    }
    writeFlag(s, AT(s32, self, 0xE4) == 2);
}

// Leaves the follow-up object behind when a plain item ends.
extern "C" void fn_1_DE72C(void* self) {
    if (AT(u8, self, 0xE8) != 0 || AT(u8, self, 0xEA) != 0 || AT(u8, self, 0xEB) != 0 ||
        AT(u8, self, 0xE9) != 0) {
        return;
    }
    void* owner = AT(void*, self, 0xEC);
    Vec4 dir;
    fn_1_DE898(&dir.x, (const f32*)((u8*)self + 0x60));

    void* a = fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    char* item = (char*)AT(VFnAlloc, AT(void*, a, 0), 0x1C)(a, 0x34);
    if (item != 0) {
        AT(void*, item, 0x0) = a;
        AT(void*, item, 0x4) = lbl_1_data_1D70;
        AT(u16, item, 0x8) = 0xB;
        AT(void*, item, 0x4) = lbl_1_data_1E1B0;
        AT(f32, item, 0xC) = AT(f32, self, 0x10);
        AT(f32, item, 0x10) = AT(f32, self, 0x14);
        AT(f32, item, 0x14) = AT(f32, self, 0x18);
        AT(f32, item, 0x18) = lbl_1_rodata_157C4;
        AT(void*, item, 0x4) = lbl_1_data_12588;
        AT(void*, item, 0x1C) = owner;
        AT(f32, item, 0x20) = dir.x;
        AT(f32, item, 0x24) = dir.y;
        AT(f32, item, 0x28) = dir.z;
        AT(f32, item, 0x2C) = dir.w;
        AT(u8, item, 0x30) = 0;
        AT(void*, item, 0x4) = lbl_1_data_3748;
    }
    fn_1_E0280(item, AT(void*, self, 0xD0), AT(f32, lbl_1_bss_3ECE4, 0xC4));
    fn_1_1698D0(lbl_1_bss_48F78, item);
}
