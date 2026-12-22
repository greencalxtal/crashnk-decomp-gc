// REL unit .text 0xF8784..0xF92E0 (carved from auto/tu_0f8784).
//
// A mesh point lookup, the constructor / destructor of the HUD tuning object,
// and the registration of its named resources. Owns .rodata 0x15BE8..0x15C74.
// Field names are unknown: the
// tuning block is written by offset (only offsets and values are verified from
// retail, build/GCNE7D/main_rel/asm/auto/tu_0f8784.s).

typedef long s32;
typedef unsigned long u32;

#define F32(p, off) (*(float*)((char*)(p) + (off)))
#define S32(p, off) (*(s32*)((char*)(p) + (off)))

struct Vec3_F8784 {
    float x, y, z;
};

struct Point_F8784 {
    s32 type;
    s32 vert;
    s32 value;
};

struct Mesh_F8784 {
    u32 x0;
    Vec3_F8784* verts;
    u32 x8;
    Point_F8784* points;
};

// allocator: vtable pointer at +0
struct Alloc_F8DB4 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p); // 0x2C
};

// member at +0x49C of the tuning object
struct Buffers_F8DB4 {
    Alloc_F8DB4* alloc;
    void* a;
    s32 x8;
    void* b;
};

struct Object_F8DB4 {
    char x0[0x49C];
    Buffers_F8DB4 buffers;
};

// retail loads every constant and address through its own lis
#pragma pool_data off

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_E78[];
extern char lbl_1_data_14998[];

// .rodata of this unit, defined at the end of the file
extern const float lbl_1_rodata_15BE8;
extern const float lbl_1_rodata_15BEC;
extern const float lbl_1_rodata_15BF0;
extern const float lbl_1_rodata_15BF4;
extern const float lbl_1_rodata_15BF8;
extern const float lbl_1_rodata_15BFC;
extern const float lbl_1_rodata_15C00;
extern const float lbl_1_rodata_15C04;
extern const float lbl_1_rodata_15C08;
extern const float lbl_1_rodata_15C0C;
extern const float lbl_1_rodata_15C10;
extern const float lbl_1_rodata_15C14;
extern const float lbl_1_rodata_15C18;
extern const float lbl_1_rodata_15C1C;
extern const float lbl_1_rodata_15C20;
extern const float lbl_1_rodata_15C24;
extern const float lbl_1_rodata_15C28;
extern const float lbl_1_rodata_15C2C;
extern const float lbl_1_rodata_15C30;
extern const float lbl_1_rodata_15C34;
extern const float lbl_1_rodata_15C38;
extern const float lbl_1_rodata_15C3C;
extern const float lbl_1_rodata_15C40;
extern const float lbl_1_rodata_15C44;
extern const float lbl_1_rodata_15C48;
extern const float lbl_1_rodata_15C4C;
extern const float lbl_1_rodata_15C50;
extern const float lbl_1_rodata_15C54;
extern const float lbl_1_rodata_15C58;
extern const float lbl_1_rodata_15C5C;
extern const float lbl_1_rodata_15C60;
extern const float lbl_1_rodata_15C64;
extern const float lbl_1_rodata_15C68;
extern const float lbl_1_rodata_15C6C;
extern const float lbl_1_rodata_15C70;

void* fn_1_136A10(void* heap, s32 flag);
void fn_1_6DD8(void* g, char* name, void* alloc, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
void fn_80006E00(void* p);
// __construct_array
void fn_80007024(void* array, void (*ctor)(float*), void* dtor, u32 size, u32 count);
void fn_1_F8D60(float* e);

s32 fn_1_F8784(Mesh_F8784* mesh, s32 index, Vec3_F8784* pos, s32* value) {
    Point_F8784* point = &mesh->points[index];
    Vec3_F8784* v = &mesh->verts[point->vert];
    pos->x = v->x;
    pos->y = v->y;
    pos->z = v->z;
    *value = point->value;
    return point->type;
}

void* fn_1_F87C8(void* self, Alloc_F8DB4* alloc) {
    *(Alloc_F8DB4**)self = alloc;
    F32(self, 0x004) = lbl_1_rodata_15BE8; // 2.0f
    F32(self, 0x008) = lbl_1_rodata_15BEC; // 35.0f
    F32(self, 0x00C) = lbl_1_rodata_15BF0; // 45.0f
    S32(self, 0x010) = 0x3A98;
    F32(self, 0x014) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x018) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x01C) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x020) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x024) = lbl_1_rodata_15BFC; // 225.0f
    F32(self, 0x028) = lbl_1_rodata_15C00; // 300.5f
    F32(self, 0x02C) = lbl_1_rodata_15C04; // 750.0f
    F32(self, 0x030) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x034) = lbl_1_rodata_15C0C; // 5000.0f
    F32(self, 0x038) = lbl_1_rodata_15BF8; // 0.5f
    S32(self, 0x03C) = 0x64;
    F32(self, 0x040) = lbl_1_rodata_15C10; // 0.75f
    F32(self, 0x044) = lbl_1_rodata_15C14; // 120.0f
    F32(self, 0x048) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x04C) = 3;
    S32(self, 0x050) = 3;
    F32(self, 0x054) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x058) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x05C) = lbl_1_rodata_15C1C; // 0.0125f
    F32(self, 0x060) = lbl_1_rodata_15C20; // 1.1f
    F32(self, 0x064) = lbl_1_rodata_15C24; // 0.001f
    F32(self, 0x068) = lbl_1_rodata_15BE8; // 2.0f
    F32(self, 0x06C) = lbl_1_rodata_15C28; // 0.002f
    S32(self, 0x070) = 0x1388;
    F32(self, 0x074) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x078) = lbl_1_rodata_15C2C; // 15.0f
    F32(self, 0x084) = lbl_1_rodata_15C30; // 25.0f
    F32(self, 0x088) = lbl_1_rodata_15C2C; // 15.0f
    F32(self, 0x08C) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x090) = lbl_1_rodata_15C34; // 1000.0f
    F32(self, 0x094) = lbl_1_rodata_15C38; // 0.36f
    F32(self, 0x098) = lbl_1_rodata_15C3C; // 7.5f
    F32(self, 0x09C) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x0A0) = lbl_1_rodata_15C3C; // 7.5f
    F32(self, 0x0A4) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x0A8) = lbl_1_rodata_15C40; // 0.06f
    F32(self, 0x0AC) = lbl_1_rodata_15C44; // 0.1f
    F32(self, 0x0B0) = lbl_1_rodata_15C10; // 0.75f
    F32(self, 0x0B4) = lbl_1_rodata_15C14; // 120.0f
    F32(self, 0x0B8) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x0BC) = 3;
    S32(self, 0x0C0) = 3;
    F32(self, 0x0C4) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x0C8) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x0CC) = lbl_1_rodata_15C1C; // 0.0125f
    F32(self, 0x0D0) = lbl_1_rodata_15C20; // 1.1f
    F32(self, 0x0D4) = lbl_1_rodata_15C24; // 0.001f
    F32(self, 0x0D8) = lbl_1_rodata_15BE8; // 2.0f
    F32(self, 0x0DC) = lbl_1_rodata_15C28; // 0.002f
    F32(self, 0x0E0) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x0EC) = 0x1F40;
    S32(self, 0x0F0) = 0x2EE0;
    S32(self, 0x0F4) = 0x2EE0;
    S32(self, 0x0F8) = 0x3E80;
    S32(self, 0x0FC) = 3;
    S32(self, 0x100) = 3;
    F32(self, 0x104) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x11C) = 0x1F40;
    S32(self, 0x120) = 0x2EE0;
    S32(self, 0x124) = 0x10CC;
    S32(self, 0x128) = 0x8FC;
    S32(self, 0x12C) = 0x10CC;
    S32(self, 0x130) = 3;
    S32(self, 0x134) = 3;
    F32(self, 0x138) = lbl_1_rodata_15C48; // 5.0f
    F32(self, 0x14C) = lbl_1_rodata_15BE8; // 2.0f
    F32(self, 0x150) = lbl_1_rodata_15BEC; // 35.0f
    F32(self, 0x154) = lbl_1_rodata_15BF0; // 45.0f
    F32(self, 0x158) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x15C) = 0x3A98;
    F32(self, 0x160) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x164) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x168) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x16C) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x170) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x174) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x178) = lbl_1_rodata_15C04; // 750.0f
    F32(self, 0x17C) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x180) = lbl_1_rodata_15C0C; // 5000.0f
    F32(self, 0x184) = lbl_1_rodata_15BF8; // 0.5f
    S32(self, 0x188) = 0x64;
    F32(self, 0x18C) = lbl_1_rodata_15C10; // 0.75f
    F32(self, 0x190) = lbl_1_rodata_15C14; // 120.0f
    F32(self, 0x194) = lbl_1_rodata_15C18; // 20.0f
    S32(self, 0x198) = 0x5DC;
    F32(self, 0x19C) = lbl_1_rodata_15C4C; // 30.0f
    S32(self, 0x1A0) = 0x3E8;
    S32(self, 0x1A4) = 2;
    S32(self, 0x1A8) = 2;
    F32(self, 0x1AC) = lbl_1_rodata_15C1C; // 0.0125f
    F32(self, 0x1B0) = lbl_1_rodata_15C20; // 1.1f
    F32(self, 0x1B4) = lbl_1_rodata_15C24; // 0.001f
    F32(self, 0x1B8) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x1BC) = lbl_1_rodata_15C28; // 0.002f
    F32(self, 0x1C0) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x1C4) = lbl_1_rodata_15C50; // 0.15f
    S32(self, 0x1C8) = 0x1F40;
    S32(self, 0x1CC) = 0x2EE0;
    S32(self, 0x1D8) = 0x1770;
    S32(self, 0x1DC) = 0x2710;
    F32(self, 0x1E8) = lbl_1_rodata_15C54; // 0.35f
    F32(self, 0x1EC) = lbl_1_rodata_15C54; // 0.35f
    F32(self, 0x1F0) = lbl_1_rodata_15C54; // 0.35f
    S32(self, 0x1F4) = 0xAFC8;
    S32(self, 0x1F8) = 3;
    S32(self, 0x1FC) = 3;
    F32(self, 0x200) = lbl_1_rodata_15C58; // 4.0f
    S32(self, 0x204) = 0x1F4;
    S32(self, 0x208) = 0x1388;
    S32(self, 0x20C) = 0x2EE0;
    S32(self, 0x210) = 1;
    S32(self, 0x214) = 1;
    F32(self, 0x218) = lbl_1_rodata_15C5C; // 8.0f
    F32(self, 0x21C) = lbl_1_rodata_15C08; // 1.0f
    S32(self, 0x230) = 0x1F40;
    S32(self, 0x234) = 0x2EE0;
    S32(self, 0x238) = 2;
    S32(self, 0x23C) = 3;
    F32(self, 0x240) = lbl_1_rodata_15C60; // 12.0f
    F32(self, 0x244) = lbl_1_rodata_15C60; // 12.0f
    S32(self, 0x248) = 0x1F40;
    S32(self, 0x24C) = 0x1F40;
    F32(self, 0x250) = lbl_1_rodata_15BEC; // 35.0f
    S32(self, 0x254) = 0x3A98;
    F32(self, 0x258) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x25C) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x260) = lbl_1_rodata_15BF4; // 100.0f
    F32(self, 0x264) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x268) = lbl_1_rodata_15BFC; // 225.0f
    F32(self, 0x26C) = lbl_1_rodata_15C04; // 750.0f
    F32(self, 0x270) = lbl_1_rodata_15C0C; // 5000.0f
    F32(self, 0x274) = lbl_1_rodata_15BF8; // 0.5f
    S32(self, 0x278) = 3;
    S32(self, 0x27C) = 3;
    F32(self, 0x280) = lbl_1_rodata_15C1C; // 0.0125f
    F32(self, 0x284) = lbl_1_rodata_15C20; // 1.1f
    F32(self, 0x288) = lbl_1_rodata_15C24; // 0.001f
    F32(self, 0x28C) = lbl_1_rodata_15BE8; // 2.0f
    F32(self, 0x290) = lbl_1_rodata_15C28; // 0.002f
    S32(self, 0x294) = 0x1388;
    S32(self, 0x298) = 0x7D0;
    S32(self, 0x29C) = 0x1F40;
    S32(self, 0x2A0) = 5;
    F32(self, 0x2A4) = lbl_1_rodata_15BF8; // 0.5f
    S32(self, 0x2A8) = 0x1F40;
    F32(self, 0x2AC) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x2B0) = lbl_1_rodata_15C64; // 50.0f
    F32(self, 0x2B4) = lbl_1_rodata_15C3C; // 7.5f
    F32(self, 0x2B8) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x2BC) = lbl_1_rodata_15BF8; // 0.5f
    S32(self, 0x2C0) = 0x1F40;
    F32(self, 0x2C4) = lbl_1_rodata_15C18; // 20.0f
    F32(self, 0x2CC) = lbl_1_rodata_15C64; // 50.0f
    F32(self, 0x2D4) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x2D8) = lbl_1_rodata_15C3C; // 7.5f
    F32(self, 0x2DC) = lbl_1_rodata_15BF8; // 0.5f
    F32(self, 0x304) = lbl_1_rodata_15BE8; // 2.0f
    S32(self, 0x308) = 0x78;
    S32(self, 0x30C) = 0x78;
    F32(self, 0x310) = lbl_1_rodata_15C10; // 0.75f
    F32(self, 0x314) = lbl_1_rodata_15C10; // 0.75f
    fn_80007024((char*)self + 0x334, fn_1_F8D60, 0, 0x24, 10);
    *(Alloc_F8DB4**)((char*)self + 0x49C) = alloc;
    S32(self, 0x4A0) = 0;
    S32(self, 0x4A4) = 0;
    S32(self, 0x4A8) = 0;
    S32(self, 0x4AC) = 0;
    F32(self, 0x4B0) = lbl_1_rodata_15C4C; // 30.0f
    F32(self, 0x4B4) = lbl_1_rodata_15C2C; // 15.0f
    F32(self, 0x4B8) = lbl_1_rodata_15C68; // 80.0f
    F32(self, 0x4BC) = lbl_1_rodata_15C4C; // 30.0f
    F32(self, 0x4C0) = lbl_1_rodata_15C08; // 1.0f
    F32(self, 0x4C4) = lbl_1_rodata_15C48; // 5.0f
    S32(self, 0x4DC) = 0x1F40;
    F32(self, 0x4E0) = lbl_1_rodata_15C6C; // 10.0f
    F32(self, 0x4E4) = lbl_1_rodata_15C6C; // 10.0f
    return self;
}

void fn_1_F8D60(float* e) {
    e[0] = lbl_1_rodata_15C70; // 0.0f
    e[1] = lbl_1_rodata_15BF8; // 0.5f
    e[2] = lbl_1_rodata_15C44; // 0.1f
    e[3] = lbl_1_rodata_15BF8; // 0.5f
    e[4] = lbl_1_rodata_15BF8; // 0.5f
    e[5] = lbl_1_rodata_15C08; // 1.0f
    e[6] = lbl_1_rodata_15C08; // 1.0f
    e[7] = lbl_1_rodata_15C08; // 1.0f
    e[8] = lbl_1_rodata_15C08; // 1.0f
}

void* fn_1_F8DB4(Object_F8DB4* self, short flag) {
    if (self != 0) {
        if (&self->buffers != 0) {
            if (self->buffers.a != 0) {
                self->buffers.alloc->release(self->buffers.a);
            }
            if (self->buffers.b != 0) {
                self->buffers.alloc->release(self->buffers.b);
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

// keeps the string table base in a register
#pragma opt_propagation off

#define REG(off) fn_1_6DD8(lbl_1_bss_E78[0], base + (off), alloc, 0, 0, 0, 0, 0, 0)

s32 fn_1_F8E48(void* self) {
    char* base = lbl_1_data_14998;
    void* alloc = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    REG(0xbc);
    REG(0xd4);
    REG(0xf0);
    REG(0x104);
    REG(0x11c);
    REG(0x13c);
    REG(0x154);
    REG(0x16c);
    REG(0x184);
    REG(0x19c);
    REG(0x1b8);
    REG(0x1d0);
    REG(0x1ec);
    REG(0x204);
    REG(0x21c);
    REG(0x234);
    REG(0x24c);
    REG(0x268);
    REG(0x278);
    REG(0x28c);
    REG(0x2a4);
    return 1;
}

// retail order; named because auto/tu_0f92e0 loads them too
__declspec(section ".rodata") const float lbl_1_rodata_15BE8 = 2.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15BEC = 35.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15BF0 = 45.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15BF4 = 100.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15BF8 = 0.5f;
__declspec(section ".rodata") const float lbl_1_rodata_15BFC = 225.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C00 = 300.5f;
__declspec(section ".rodata") const float lbl_1_rodata_15C04 = 750.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C08 = 1.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C0C = 5000.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C10 = 0.75f;
__declspec(section ".rodata") const float lbl_1_rodata_15C14 = 120.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C18 = 20.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C1C = 0.0125f;
__declspec(section ".rodata") const float lbl_1_rodata_15C20 = 1.1f;
__declspec(section ".rodata") const float lbl_1_rodata_15C24 = 0.001f;
__declspec(section ".rodata") const float lbl_1_rodata_15C28 = 0.002f;
__declspec(section ".rodata") const float lbl_1_rodata_15C2C = 15.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C30 = 25.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C34 = 1000.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C38 = 0.36f;
__declspec(section ".rodata") const float lbl_1_rodata_15C3C = 7.5f;
__declspec(section ".rodata") const float lbl_1_rodata_15C40 = 0.06f;
__declspec(section ".rodata") const float lbl_1_rodata_15C44 = 0.1f;
__declspec(section ".rodata") const float lbl_1_rodata_15C48 = 5.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C4C = 30.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C50 = 0.15f;
__declspec(section ".rodata") const float lbl_1_rodata_15C54 = 0.35f;
__declspec(section ".rodata") const float lbl_1_rodata_15C58 = 4.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C5C = 8.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C60 = 12.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C64 = 50.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C68 = 80.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C6C = 10.0f;
__declspec(section ".rodata") const float lbl_1_rodata_15C70 = 0.0f;
}
