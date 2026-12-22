// REL unit .text 0xF92E0..0xFB1B4 (carved from auto/tu_0f8784): loader of the
// HUD tuning tables. Each table is opened by name, read cell by cell
// (row, column) and released; row 0 of most tables is a version number that
// gates the later rows, with built-in defaults for older files.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): offsets, rows, constants and
// call order are read from the retail disassembly; register allocation and two
// instruction pairs in the vertex/face loops differ. Names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef int s32;
typedef float f32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size); // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);  // vtable +0x2C
};

struct Source { // parsed table object
    Allocator* allocator;
};

struct Vec3 {
    f32 x, y, z;
};

struct Face {
    s32 a, b, c; // zero-based vertex indices
};

struct ColorKey {
    f32 value[5];
    f32 color[4];

    // by-value arguments: retail loads all four before the first store
    void setColor(f32 r, f32 g, f32 b, f32 a) {
        color[0] = r;
        color[1] = g;
        color[2] = b;
        color[3] = a;
    }
};

// Views of the two arrays inside the tuning block.
struct HudKeys {
    u8 pad[0x334];
    ColorKey keys[10];
};

struct HudScales {
    u8 pad[0x510];
    f32 scale[6];
};

// Macros, not inline functions: mwcc stops inlining partway through a function
// this large, retail has no helper calls.
#define AT(T, off) (*(T*)((u8*)self + (off)))
#define F(off) AT(f32, off)
#define I(off) AT(s32, off)

extern "C" {
extern void* lbl_1_bss_E78[];     // word: pointer to the loader object
extern char lbl_1_data_14998[];   // table names and formats
extern const f32 lbl_1_rodata_15BE8; // 2
extern const f32 lbl_1_rodata_15BEC; // 35
extern const f32 lbl_1_rodata_15BF0; // 45
extern const f32 lbl_1_rodata_15BF8; // 0.5
extern const f32 lbl_1_rodata_15C08; // 1
extern const f32 lbl_1_rodata_15C10; // 0.75
extern const f32 lbl_1_rodata_15C18; // 20
extern const f32 lbl_1_rodata_15C30; // 25
extern const f32 lbl_1_rodata_15C48; // 5
extern const f32 lbl_1_rodata_15C6C; // 10
extern const f32 lbl_1_rodata_15C74; // 1.5
extern const f32 lbl_1_rodata_15C78; // 0.65
extern const f32 lbl_1_rodata_15C7C; // -1
extern const f32 lbl_1_rodata_15C80; // 3
extern const f32 lbl_1_rodata_15C84; // 6
extern const f32 lbl_1_rodata_15C88; // 1.75

Source* fn_1_6EE4(void* loader, const char* name);
s32 fn_1_179780(Source* src, s32 row, s32 column);
f32 fn_1_1798B0(Source* src, s32 row, s32 column);
void fn_1_179B38(Source* src, s32 row, s32 column, char* out, s32 size);
void fn_1_179630(Source* src, s32 flags);
int sscanf(const char* str, const char* format, ...);
}

#define openTable(name) fn_1_6EE4(lbl_1_bss_E78[0], names + (name))
#define closeTable()                  \
    do {                              \
        fn_1_179630(src, -1);         \
        src->allocator->free(src);    \
    } while (0)

extern "C" s32 fn_1_F92E0(void* self) {
    Source* src;
    s32 version;
    s32 row;
    char* names = lbl_1_data_14998;

    src = openTable(0xBC);
    s32 faceRow = fn_1_179780(src, 0, 0) - 1;
    s32 vertRow = fn_1_179780(src, 1, 0) - 1;
    s32 faceCount = fn_1_179780(src, faceRow, 0);
    s32 vertCount = fn_1_179780(src, vertRow, 0);
    AT(Vec3*, 0x4A0) = (Vec3*)AT(Allocator*, 0x49C)->alloc(vertCount * sizeof(Vec3));
    I(0x4A4) = vertCount;
    AT(Face*, 0x4A8) = (Face*)AT(Allocator*, 0x49C)->alloc(faceCount * sizeof(Face));
    I(0x4AC) = faceCount;
    for (s32 i = 0; i < vertCount; i++) {
        s32 index = fn_1_179780(src, vertRow + i + 1, 0);
        f32 x = fn_1_1798B0(src, vertRow + i + 1, 1);
        f32 y = fn_1_1798B0(src, vertRow + i + 1, 2);
        f32 z = fn_1_1798B0(src, vertRow + i + 1, 3);
        Vec3& vert = AT(Vec3*, 0x4A0)[index - 1];
        vert.x = x;
        vert.y = y;
        vert.z = z;
    }
    for (s32 i = 0; i < faceCount; i++) {
        s32 index = fn_1_179780(src, faceRow + i + 1, 0);
        s32 a = fn_1_179780(src, faceRow + i + 1, 1);
        s32 b = fn_1_179780(src, faceRow + i + 1, 2);
        s32 c = fn_1_179780(src, faceRow + i + 1, 3);
        AT(Face*, 0x4A8)[index - 1].a = a - 1;
        AT(Face*, 0x4A8)[index - 1].b = b - 1;
        AT(Face*, 0x4A8)[index - 1].c = c - 1;
    }
    closeTable();

    src = openTable(0xD4);
    version = fn_1_179780(src, 0, 0);
    F(0x4) = fn_1_1798B0(src, 1, 0);
    F(0x8) = fn_1_1798B0(src, 2, 0);
    F(0xC) = fn_1_1798B0(src, 3, 0);
    I(0x10) = fn_1_179780(src, 4, 0);
    F(0x14) = fn_1_1798B0(src, 5, 0);
    F(0x18) = fn_1_1798B0(src, 6, 0);
    F(0x1C) = fn_1_1798B0(src, 7, 0);
    F(0x20) = fn_1_1798B0(src, 8, 0);
    F(0x24) = fn_1_1798B0(src, 9, 0);
    F(0x28) = fn_1_1798B0(src, 0xA, 0);
    F(0x2C) = fn_1_1798B0(src, 0xB, 0);
    F(0x30) = fn_1_1798B0(src, 0xC, 0);
    F(0x34) = fn_1_1798B0(src, 0xD, 0);
    F(0x38) = fn_1_1798B0(src, 0xE, 0);
    I(0x3C) = fn_1_179780(src, 0xF, 0);
    F(0x40) = fn_1_1798B0(src, 0x10, 0);
    F(0x44) = fn_1_1798B0(src, 0x11, 0);
    F(0x48) = fn_1_1798B0(src, 0x12, 0);
    I(0x4C) = fn_1_179780(src, 0x13, 0);
    I(0x50) = fn_1_179780(src, 0x14, 0);
    F(0x54) = fn_1_1798B0(src, 0x15, 0);
    F(0x58) = fn_1_1798B0(src, 0x16, 0);
    F(0x5C) = fn_1_1798B0(src, 0x17, 0);
    F(0x60) = fn_1_1798B0(src, 0x18, 0);
    F(0x64) = fn_1_1798B0(src, 0x19, 0);
    F(0x68) = fn_1_1798B0(src, 0x1A, 0);
    row = 0x1B;
    F(0x6C) = fn_1_1798B0(src, row, 0);
    if (version < 2) {
        I(0x70) = 0;
        F(0x74) = lbl_1_rodata_15C08;
        F(0x78) = lbl_1_rodata_15C08;
    } else {
        I(0x70) = fn_1_179780(src, 0x1C, 0);
        F(0x74) = fn_1_1798B0(src, 0x1D, 0);
        row = 0x1E;
        F(0x78) = fn_1_1798B0(src, row, 0);
    }
    if (version < 3) {
        F(0x7C) = lbl_1_rodata_15C08;
        F(0x80) = lbl_1_rodata_15C74;
    } else {
        F(0x7C) = fn_1_1798B0(src, ++row, 0);
        F(0x80) = fn_1_1798B0(src, row + 1, 0);
    }
    closeTable();

    src = openTable(0xF0);
    fn_1_179780(src, 0, 0);
    F(0x14C) = fn_1_1798B0(src, 1, 0);
    F(0x150) = fn_1_1798B0(src, 2, 0);
    F(0x154) = fn_1_1798B0(src, 3, 0);
    F(0x158) = fn_1_1798B0(src, 4, 0);
    I(0x15C) = fn_1_179780(src, 5, 0);
    F(0x160) = fn_1_1798B0(src, 6, 0);
    F(0x164) = fn_1_1798B0(src, 7, 0);
    F(0x168) = fn_1_1798B0(src, 8, 0);
    F(0x16C) = fn_1_1798B0(src, 9, 0);
    F(0x170) = fn_1_1798B0(src, 0xA, 0);
    F(0x174) = fn_1_1798B0(src, 0xB, 0);
    F(0x178) = fn_1_1798B0(src, 0xC, 0);
    F(0x17C) = fn_1_1798B0(src, 0xD, 0);
    F(0x180) = fn_1_1798B0(src, 0xE, 0);
    F(0x184) = fn_1_1798B0(src, 0xF, 0);
    I(0x188) = fn_1_179780(src, 0x10, 0);
    F(0x18C) = fn_1_1798B0(src, 0x11, 0);
    F(0x190) = fn_1_1798B0(src, 0x12, 0);
    F(0x194) = fn_1_1798B0(src, 0x13, 0);
    I(0x198) = fn_1_179780(src, 0x14, 0);
    F(0x19C) = fn_1_1798B0(src, 0x15, 0);
    I(0x1A0) = fn_1_179780(src, 0x16, 0);
    I(0x1A4) = fn_1_179780(src, 0x17, 0);
    I(0x1A8) = fn_1_179780(src, 0x18, 0);
    F(0x1AC) = fn_1_1798B0(src, 0x19, 0);
    F(0x1B0) = fn_1_1798B0(src, 0x1A, 0);
    F(0x1B4) = fn_1_1798B0(src, 0x1B, 0);
    F(0x1B8) = fn_1_1798B0(src, 0x1C, 0);
    F(0x1BC) = fn_1_1798B0(src, 0x1D, 0);
    F(0x1C0) = fn_1_1798B0(src, 0x1E, 0);
    F(0x1C4) = fn_1_1798B0(src, 0x1F, 0);
    closeTable();

    src = openTable(0x104);
    version = fn_1_179780(src, 0, 0);
    F(0x84) = fn_1_1798B0(src, 1, 0);
    F(0x88) = fn_1_1798B0(src, 2, 0);
    F(0x8C) = fn_1_1798B0(src, 3, 0);
    F(0x90) = fn_1_1798B0(src, 4, 0);
    F(0x94) = fn_1_1798B0(src, 5, 0);
    F(0x98) = fn_1_1798B0(src, 6, 0);
    F(0x9C) = fn_1_1798B0(src, 7, 0);
    F(0xA0) = fn_1_1798B0(src, 8, 0);
    F(0xA4) = fn_1_1798B0(src, 9, 0);
    F(0xA8) = fn_1_1798B0(src, 0xA, 0);
    F(0xAC) = fn_1_1798B0(src, 0xB, 0);
    F(0xB0) = fn_1_1798B0(src, 0xC, 0);
    F(0xB4) = fn_1_1798B0(src, 0xD, 0);
    I(0xBC) = fn_1_179780(src, 0xE, 0);
    I(0xC0) = fn_1_179780(src, 0xF, 0);
    F(0xC4) = fn_1_1798B0(src, 0x10, 0);
    F(0xC8) = fn_1_1798B0(src, 0x11, 0);
    F(0xCC) = fn_1_1798B0(src, 0x12, 0);
    F(0xD0) = fn_1_1798B0(src, 0x13, 0);
    F(0xD4) = fn_1_1798B0(src, 0x14, 0);
    F(0xD8) = fn_1_1798B0(src, 0x15, 0);
    row = 0x16;
    F(0xDC) = fn_1_1798B0(src, row++, 0);
    if (version < 2) {
        F(0xE0) = lbl_1_rodata_15C78 * F(0x84);
    } else {
        row = 0x17;
        F(0xE0) = fn_1_1798B0(src, row++, 0);
    }
    if (version < 3) {
        F(0xE4) = lbl_1_rodata_15C08;
        F(0xE8) = lbl_1_rodata_15C74;
    } else {
        F(0xE4) = fn_1_1798B0(src, row++, 0);
        F(0xE8) = fn_1_1798B0(src, row, 0);
    }
    closeTable();

    src = openTable(0x13C);
    fn_1_179780(src, 0, 0);
    I(0x11C) = fn_1_179780(src, 1, 0);
    I(0x120) = fn_1_179780(src, 2, 0);
    closeTable();

    src = openTable(0x268);
    version = fn_1_179780(src, 0, 0);
    F(0x304) = fn_1_1798B0(src, 1, 0);
    I(0x308) = fn_1_179780(src, 2, 0);
    I(0x30C) = fn_1_179780(src, 3, 0);
    F(0x310) = fn_1_1798B0(src, 4, 0);
    row = 5;
    F(0x314) = fn_1_1798B0(src, row++, 0);
    if (version >= 2) {
        s32 count = fn_1_179780(src, 6, 0);
        s32 i;
        for (i = 0, row = 8; i < count; i++, row++) {
            char buf[0x20];
            f32 r, g, b, a;
            ((HudKeys*)self)->keys[i].value[0] = fn_1_1798B0(src, row, 0);
            ((HudKeys*)self)->keys[i].value[1] = fn_1_1798B0(src, row, 1);
            ((HudKeys*)self)->keys[i].value[2] = fn_1_1798B0(src, row, 2);
            ((HudKeys*)self)->keys[i].value[3] = fn_1_1798B0(src, row, 3);
            ((HudKeys*)self)->keys[i].value[4] = fn_1_1798B0(src, row, 4);
            fn_1_179B38(src, row, 5, buf, 0x20);
            sscanf(buf, names + 0x2B8, &r, &b, &g, &a);
            ((HudKeys*)self)->keys[i].setColor(r, g, b, a);
        }
    }
    if (version < 3) {
        I(0x318) = 0x2710;
        I(0x31C) = 0xBB8;
        F(0x320) = lbl_1_rodata_15C10;
    } else {
        I(0x318) = fn_1_179780(src, row++, 0);
        I(0x31C) = fn_1_179780(src, row++, 0);
        F(0x320) = fn_1_1798B0(src, row++, 0);
    }
    if (version < 4) {
        F(0x324) = lbl_1_rodata_15C30;
        F(0x328) = lbl_1_rodata_15BEC;
        F(0x32C) = lbl_1_rodata_15BF0;
        F(0x330) = lbl_1_rodata_15C7C;
    } else {
        F(0x324) = fn_1_1798B0(src, row++, 0);
        F(0x328) = fn_1_1798B0(src, row++, 0);
        F(0x32C) = fn_1_1798B0(src, row++, 0);
        F(0x330) = fn_1_1798B0(src, row, 0);
    }
    closeTable();

    src = openTable(0x11C);
    version = fn_1_179780(src, 0, 0);
    I(0xEC) = fn_1_179780(src, 1, 0);
    I(0xF0) = fn_1_179780(src, 2, 0);
    I(0xF4) = fn_1_179780(src, 3, 0);
    I(0xF8) = fn_1_179780(src, 4, 0);
    I(0xFC) = fn_1_179780(src, 5, 0);
    I(0x100) = fn_1_179780(src, 6, 0);
    F(0x104) = fn_1_1798B0(src, 7, 0);
    F(0x108) = fn_1_1798B0(src, 8, 0);
    row = 9;
    F(0x10C) = fn_1_1798B0(src, row++, 0);
    if (version < 3) {
        F(0x110) = lbl_1_rodata_15C08;
        F(0x114) = lbl_1_rodata_15C74;
    } else {
        F(0x110) = fn_1_1798B0(src, 0xA, 0);
        row = 0xB;
        F(0x114) = fn_1_1798B0(src, row++, 0);
    }
    if (version < 4) {
        F(0x118) = lbl_1_rodata_15BE8;
    } else {
        F(0x118) = fn_1_1798B0(src, row, 0);
    }
    closeTable();

    src = openTable(0x154);
    version = fn_1_179780(src, 0, 0);
    I(0x124) = fn_1_179780(src, 1, 0);
    I(0x128) = fn_1_179780(src, 2, 0);
    I(0x12C) = fn_1_179780(src, 3, 0);
    I(0x130) = fn_1_179780(src, 4, 0);
    I(0x134) = fn_1_179780(src, 5, 0);
    F(0x138) = fn_1_1798B0(src, 6, 0);
    if (version < 2) {
        F(0x13C) = lbl_1_rodata_15C08;
        F(0x140) = lbl_1_rodata_15C74;
        F(0x144) = lbl_1_rodata_15C08;
        F(0x148) = lbl_1_rodata_15C74;
    } else {
        F(0x13C) = fn_1_1798B0(src, 7, 0);
        F(0x140) = fn_1_1798B0(src, 8, 0);
        F(0x144) = fn_1_1798B0(src, 9, 0);
        F(0x148) = fn_1_1798B0(src, 0xA, 0);
    }
    closeTable();

    src = openTable(0x16C);
    fn_1_179780(src, 0, 0);
    I(0x1C8) = fn_1_179780(src, 1, 0);
    I(0x1CC) = fn_1_179780(src, 2, 0);
    I(0x1D0) = fn_1_179780(src, 3, 0);
    I(0x1D4) = fn_1_179780(src, 4, 0);
    I(0x1D8) = fn_1_179780(src, 5, 0);
    I(0x1DC) = fn_1_179780(src, 6, 0);
    I(0x1E0) = fn_1_179780(src, 7, 0);
    I(0x1E4) = fn_1_179780(src, 8, 0);
    F(0x1E8) = fn_1_1798B0(src, 9, 0);
    F(0x1EC) = fn_1_1798B0(src, 0xA, 0);
    F(0x1F0) = fn_1_1798B0(src, 0xB, 0);
    closeTable();

    src = openTable(0x184);
    fn_1_179780(src, 0, 0);
    I(0x1F4) = fn_1_179780(src, 1, 0);
    I(0x1F8) = fn_1_179780(src, 2, 0);
    I(0x1FC) = fn_1_179780(src, 3, 0);
    F(0x200) = fn_1_1798B0(src, 4, 0);
    I(0x204) = fn_1_179780(src, 5, 0);
    closeTable();

    src = openTable(0x19C);
    version = fn_1_179780(src, 0, 0);
    I(0x208) = fn_1_179780(src, 1, 0);
    I(0x20C) = fn_1_179780(src, 2, 0);
    I(0x210) = fn_1_179780(src, 3, 0);
    I(0x214) = fn_1_179780(src, 4, 0);
    if (version > 1) {
        F(0x218) = fn_1_1798B0(src, 5, 0);
        F(0x21C) = fn_1_1798B0(src, 6, 0);
    }
    if (version > 2) {
        F(0x220) = fn_1_1798B0(src, 7, 0);
        F(0x224) = fn_1_1798B0(src, 8, 0);
        F(0x228) = fn_1_1798B0(src, 9, 0);
        F(0x22C) = fn_1_1798B0(src, 0xA, 0);
    } else {
        F(0x220) = lbl_1_rodata_15C80;
        F(0x224) = lbl_1_rodata_15C84;
        F(0x228) = lbl_1_rodata_15C08;
        F(0x22C) = lbl_1_rodata_15BE8;
    }
    closeTable();

    src = openTable(0x1B8);
    fn_1_179780(src, 0, 0);
    I(0x230) = fn_1_179780(src, 1, 0);
    I(0x234) = fn_1_179780(src, 2, 0);
    I(0x238) = fn_1_179780(src, 3, 0);
    I(0x23C) = fn_1_179780(src, 4, 0);
    F(0x240) = fn_1_1798B0(src, 5, 0);
    F(0x244) = fn_1_1798B0(src, 6, 0);
    closeTable();

    src = openTable(0x1D0);
    fn_1_179780(src, 0, 0);
    I(0x248) = fn_1_179780(src, 1, 0);
    closeTable();

    src = openTable(0x1EC);
    fn_1_179780(src, 0, 0);
    I(0x24C) = fn_1_179780(src, 1, 0);
    closeTable();

    src = openTable(0x21C);
    fn_1_179780(src, 0, 0);
    F(0x250) = fn_1_1798B0(src, 1, 0);
    I(0x254) = fn_1_179780(src, 2, 0);
    F(0x258) = fn_1_1798B0(src, 3, 0);
    F(0x25C) = fn_1_1798B0(src, 4, 0);
    F(0x260) = fn_1_1798B0(src, 5, 0);
    F(0x264) = fn_1_1798B0(src, 6, 0);
    F(0x268) = fn_1_1798B0(src, 7, 0);
    F(0x26C) = fn_1_1798B0(src, 8, 0);
    F(0x270) = fn_1_1798B0(src, 9, 0);
    F(0x274) = fn_1_1798B0(src, 0xA, 0);
    I(0x278) = fn_1_179780(src, 0xB, 0);
    I(0x27C) = fn_1_179780(src, 0xC, 0);
    F(0x280) = fn_1_1798B0(src, 0xD, 0);
    F(0x284) = fn_1_1798B0(src, 0xE, 0);
    F(0x288) = fn_1_1798B0(src, 0xF, 0);
    F(0x28C) = fn_1_1798B0(src, 0x10, 0);
    F(0x290) = fn_1_1798B0(src, 0x11, 0);
    I(0x294) = fn_1_179780(src, 0x12, 0);
    I(0x298) = fn_1_179780(src, 0x13, 0);
    closeTable();

    src = openTable(0x204);
    fn_1_179780(src, 0, 0);
    I(0x29C) = fn_1_179780(src, 1, 0);
    I(0x2A0) = fn_1_179780(src, 2, 0);
    F(0x2A4) = fn_1_1798B0(src, 3, 0);
    closeTable();

    src = openTable(0x234);
    fn_1_179780(src, 0, 0);
    I(0x2A8) = fn_1_179780(src, 1, 0);
    F(0x2AC) = fn_1_1798B0(src, 2, 0);
    F(0x2B0) = fn_1_1798B0(src, 3, 0);
    F(0x2B4) = fn_1_1798B0(src, 4, 0);
    F(0x2B8) = fn_1_1798B0(src, 5, 0);
    F(0x2BC) = fn_1_1798B0(src, 6, 0);
    closeTable();

    src = openTable(0x24C);
    version = fn_1_179780(src, 0, 0);
    I(0x2C0) = fn_1_179780(src, 1, 0);
    F(0x2C4) = fn_1_1798B0(src, 2, 0);
    F(0x2CC) = fn_1_1798B0(src, 3, 0);
    F(0x2D8) = fn_1_1798B0(src, 4, 0);
    F(0x2DC) = fn_1_1798B0(src, 5, 0);
    row = 6;
    F(0x2D4) = fn_1_1798B0(src, row, 0);
    if (version > 1) {
        row = 7;
        F(0x2C8) = fn_1_1798B0(src, row, 0);
    } else {
        F(0x2C8) = lbl_1_rodata_15BF8 * F(0x2C4);
    }
    if (version > 2) {
        F(0x2D0) = fn_1_1798B0(src, ++row, 0);
        F(0x2D8) = fn_1_1798B0(src, ++row, 0);
        F(0x2DC) = fn_1_1798B0(src, ++row, 0);
        F(0x2E0) = fn_1_1798B0(src, ++row, 0);
        F(0x2E4) = fn_1_1798B0(src, ++row, 0);
        F(0x2E8) = fn_1_1798B0(src, ++row, 0);
        F(0x2EC) = fn_1_1798B0(src, ++row, 0);
        F(0x2F0) = fn_1_1798B0(src, ++row, 0);
        F(0x2F4) = fn_1_1798B0(src, ++row, 0);
        F(0x2F8) = fn_1_1798B0(src, ++row, 0);
        F(0x2FC) = fn_1_1798B0(src, ++row, 0);
        F(0x300) = fn_1_1798B0(src, row + 1, 0);
    } else {
        F(0x2D0) = lbl_1_rodata_15C48;
        F(0x2E0) = lbl_1_rodata_15BE8;
        F(0x2E4) = lbl_1_rodata_15C80;
        F(0x2E8) = lbl_1_rodata_15C6C;
        F(0x2EC) = lbl_1_rodata_15C18;
        F(0x2F0) = lbl_1_rodata_15C08;
        F(0x2F4) = lbl_1_rodata_15C08;
        F(0x2F8) = lbl_1_rodata_15C08;
        F(0x2FC) = lbl_1_rodata_15C08;
        F(0x300) = lbl_1_rodata_15C08;
    }
    closeTable();

    src = openTable(0x278);
    version = fn_1_179780(src, 0, 0);
    F(0x4B0) = fn_1_1798B0(src, 1, 0);
    F(0x4B4) = fn_1_1798B0(src, 2, 0);
    F(0x4B8) = fn_1_1798B0(src, 3, 0);
    F(0x4BC) = fn_1_1798B0(src, 4, 0);
    row = 5;
    F(0x4C0) = fn_1_1798B0(src, row++, 0);
    if (version < 2) {
        F(0x4C4) = lbl_1_rodata_15C48;
    } else {
        row = 6;
        F(0x4C4) = fn_1_1798B0(src, row++, 0);
    }
    if (version < 3) {
        F(0x4C8) = lbl_1_rodata_15BE8;
        F(0x4CC) = lbl_1_rodata_15C48;
        F(0x4D0) = lbl_1_rodata_15C08;
        F(0x4D4) = lbl_1_rodata_15C74;
    } else {
        F(0x4C8) = fn_1_1798B0(src, row++, 0);
        F(0x4CC) = fn_1_1798B0(src, row++, 0);
        F(0x4D0) = fn_1_1798B0(src, row++, 0);
        F(0x4D4) = fn_1_1798B0(src, row++, 0);
    }
    if (version < 4) {
        F(0x4D8) = lbl_1_rodata_15C48;
    } else {
        F(0x4D8) = fn_1_1798B0(src, row, 0);
    }
    closeTable();

    src = openTable(0x28C);
    version = fn_1_179780(src, 0, 0);
    I(0x4DC) = fn_1_179780(src, 1, 0);
    F(0x4E0) = fn_1_1798B0(src, 2, 0);
    F(0x4E4) = fn_1_1798B0(src, 3, 0);
    F(0x4E8) = fn_1_1798B0(src, 4, 0);
    F(0x4F0) = fn_1_1798B0(src, 4, 1);
    F(0x4EC) = fn_1_1798B0(src, 4, 2);
    F(0x4F4) = fn_1_1798B0(src, 5, 0);
    F(0x4FC) = fn_1_1798B0(src, 5, 1);
    F(0x4F8) = fn_1_1798B0(src, 5, 2);
    if (version > 1) {
        F(0x500) = fn_1_1798B0(src, 6, 0);
    } else {
        F(0x500) = lbl_1_rodata_15C88;
    }
    closeTable();

    src = openTable(0x2A4);
    version = fn_1_179780(src, 0, 0);
    F(0x504) = fn_1_1798B0(src, 1, 0);
    if (version < 2) {
        row = 2;
        f32 value = fn_1_1798B0(src, row++, 0);
        for (s32 i = 0; i < 6; i++) {
            ((HudScales*)self)->scale[i] = value;
        }
    } else {
        row = 3;
    }
    F(0x508) = fn_1_1798B0(src, row++, 0);
    F(0x50C) = fn_1_1798B0(src, row++, 0);
    if (version > 1) {
        for (s32 i = 0; i < 6; i++) {
            ((HudScales*)self)->scale[i] = fn_1_1798B0(src, row++, 0);
        }
    }
    closeTable();

    return 1;
}
