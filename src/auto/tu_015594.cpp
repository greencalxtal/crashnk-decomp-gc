// REL unit .text 0x15594..0x16068: constructor of a chase camera parameter
// block, loaded from one camera CSV (one value or x/y/z triple per row).
// Row 0 holds the format version: rows added in versions 22 and 23 get
// defaults for older files. The reader is released at the end with
// fn_1_179630(reader, -1) and the handler's virtual slot 0x2C.
// Names are local placeholders (unkNN = offset): only offsets, rows and call
// targets are verified.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Handler {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* reader);  // 0x2C
};

struct Reader {
    Handler* handler;  // 0x00
};

struct Vec3 {
    f32 x, y, z;
};

struct Set {
    Vec3 a, b, c;
};

struct Block {
    void* pool;  // 0x00
    void* vtbl;  // 0x04
    Vec3 unk8;  // 0x8
    Vec3 unk14;  // 0x14
    f32 unk20;  // 0x20
    f32 unk24;  // 0x24
    Vec3 unk28;  // 0x28
    f32 unk34;  // 0x34
    f32 unk38;  // 0x38
    f32 unk3C;  // 0x3C
    Vec3 unk40;  // 0x40
    f32 unk4C;  // 0x4C
    f32 unk50;  // 0x50
    f32 unk54;  // 0x54
    f32 unk58;  // 0x58
    u8 unk5C;  // 0x5C
    u8 unk5D;  // 0x5D
    u8 unk5E;  // 0x5E
    u8 unk5F;  // 0x5F
    f32 unk60;  // 0x60
    Vec3 unk64;  // 0x64
    f32 unk70;  // 0x70
    f32 unk74;  // 0x74
    u8 unk78;  // 0x78
    f32 unk7C;  // 0x7C
    f32 unk80;  // 0x80
    f32 unk84;  // 0x84
    f32 unk88;  // 0x88
    u8 unk8C;  // 0x8C
    Vec3 unk90;  // 0x90
    f32 unk9C;  // 0x9C
    f32 unkA0;  // 0xA0
    f32 unkA4;  // 0xA4
    f32 unkA8;  // 0xA8
    u8 unkAC;  // 0xAC
    f32 unkB0;  // 0xB0
    f32 unkB4;  // 0xB4
    f32 unkB8;  // 0xB8
    f32 unkBC;  // 0xBC
    f32 unkC0;  // 0xC0
    f32 unkC4;  // 0xC4
    f32 unkC8;  // 0xC8
    f32 unkCC;  // 0xCC
    f32 unkD0;  // 0xD0
    f32 unkD4;  // 0xD4
    f32 unkD8;  // 0xD8
    s32 unkDC;  // 0xDC
    u8 unkE0;  // 0xE0
    f32 unkE4;  // 0xE4
    Vec3 unkE8;  // 0xE8
    f32 unkF4;  // 0xF4
    f32 unkF8;  // 0xF8
    f32 unkFC;  // 0xFC
    f32 unk100;  // 0x100
    Set sets[4];  // 0x104
    f32 unk194;  // 0x194
    u8 unk198;  // 0x198
    f32 unk19C;  // 0x19C
    u8 unk1A0;  // 0x1A0
    u8 unk1A1;  // 0x1A1
    f32 unk1A4;  // 0x1A4
    f32 unk1A8;  // 0x1A8
    f32 unk1AC;  // 0x1AC
    f32 unk1B0;  // 0x1B0
    f32 unk1B4;  // 0x1B4
    f32 unk1B8;  // 0x1B8
    f32 unk1BC;  // 0x1BC
    f32 unk1C0;  // 0x1C0
    f32 unk1C4;  // 0x1C4
    f32 unk1C8;  // 0x1C8
    f32 unk1CC;  // 0x1CC
    f32 unk1D0;  // 0x1D0
    Vec3 unk1D4;  // 0x1D4
    f32 unk1E0;  // 0x1E0
    f32 unk1E4;  // 0x1E4
    f32 unk1E8;  // 0x1E8
    f32 unk1EC;  // 0x1EC
    Vec3 unk1F0;  // 0x1F0
    f32 unk1FC;  // 0x1FC
    f32 unk200;  // 0x200
    Vec3 unk204;  // 0x204
    f32 unk210;  // 0x210
    f32 unk214;  // 0x214
};

extern "C" {
extern void* lbl_1_data_2270[];
extern void* lbl_1_data_24CC[];
extern void* lbl_1_bss_E78;
extern const f32 lbl_1_rodata_13E28;  // 0.0f
void fn_1_15590(void* set);  // element constructor
void fn_80007024(void* array, void (*ctor)(void*), void* dtor, int size, int count);
Reader* fn_1_6EE4(void* g, char* name);
s32 fn_1_179780(Reader* reader, s32 row, s32 col);
f32 fn_1_1798B0(Reader* reader, s32 row, s32 col);
void fn_1_179630(Reader* reader, s32 flags);
}

// Retail reads the columns last to first.
static inline void readVec(Vec3* out, Reader* reader, s32 row) {
    f32 z = fn_1_1798B0(reader, row, 2);
    f32 y = fn_1_1798B0(reader, row, 1);
    out->x = fn_1_1798B0(reader, row, 0);
    out->y = y;
    out->z = z;
}

static inline void baseInit(Block* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
}

extern "C" Block* fn_1_15594(Block* self, void* pool, char* name) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_24CC;
    fn_80007024(self->sets, fn_1_15590, 0, sizeof(Set), 4);

    Reader* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    s32 version = fn_1_179780(reader, 0, 0);
    readVec(&self->unk8, reader, 1);
    readVec(&self->unk14, reader, 2);
    self->unk20 = fn_1_1798B0(reader, 3, 0);
    self->unk24 = fn_1_1798B0(reader, 4, 0);
    readVec(&self->unk28, reader, 5);
    self->unk34 = fn_1_1798B0(reader, 6, 0);
    self->unk38 = fn_1_1798B0(reader, 7, 0);
    self->unk3C = fn_1_1798B0(reader, 8, 0);
    readVec(&self->unk40, reader, 9);
    self->unk4C = fn_1_1798B0(reader, 10, 0);
    self->unk50 = fn_1_1798B0(reader, 11, 0);
    self->unk54 = fn_1_1798B0(reader, 12, 0);
    self->unk58 = fn_1_1798B0(reader, 13, 0);
    self->unk5C = fn_1_179780(reader, 14, 0) != 0;
    self->unk5D = fn_1_179780(reader, 15, 0) != 0;
    self->unk5E = fn_1_179780(reader, 16, 0) != 0;
    self->unk5F = fn_1_179780(reader, 17, 0) != 0;
    self->unk60 = fn_1_1798B0(reader, 18, 0);
    readVec(&self->unk64, reader, 19);
    self->unk70 = fn_1_1798B0(reader, 20, 0);
    self->unk74 = fn_1_1798B0(reader, 21, 0);
    self->unk78 = fn_1_179780(reader, 22, 0) != 0;
    self->unk7C = fn_1_1798B0(reader, 23, 0);
    self->unk80 = fn_1_1798B0(reader, 24, 0);
    self->unk84 = fn_1_1798B0(reader, 25, 0);
    self->unk88 = fn_1_1798B0(reader, 26, 0);
    self->unk8C = fn_1_179780(reader, 27, 0) != 0;
    readVec(&self->unk90, reader, 28);
    self->unk9C = fn_1_1798B0(reader, 29, 0);
    self->unkA0 = fn_1_1798B0(reader, 30, 0);
    self->unkA4 = fn_1_1798B0(reader, 31, 0);
    self->unkA8 = fn_1_1798B0(reader, 32, 0);
    self->unkAC = fn_1_179780(reader, 33, 0) != 0;
    self->unkB0 = fn_1_1798B0(reader, 34, 0);
    self->unkB4 = fn_1_1798B0(reader, 35, 0);
    self->unkB8 = fn_1_1798B0(reader, 36, 0);
    self->unkBC = fn_1_1798B0(reader, 37, 0);
    self->unkC0 = fn_1_1798B0(reader, 38, 0);
    self->unkC4 = fn_1_1798B0(reader, 39, 0);
    self->unkC8 = fn_1_1798B0(reader, 40, 0);
    self->unkCC = fn_1_1798B0(reader, 41, 0);
    self->unkD0 = fn_1_1798B0(reader, 42, 0);
    self->unkD4 = fn_1_1798B0(reader, 43, 0);
    self->unkD8 = fn_1_1798B0(reader, 44, 0);
    self->unkDC = fn_1_179780(reader, 45, 0);
    self->unkE0 = fn_1_179780(reader, 46, 0) != 0;
    self->unkE4 = fn_1_1798B0(reader, 47, 0);
    readVec(&self->unkE8, reader, 48);
    self->unkF4 = fn_1_1798B0(reader, 49, 0);
    self->unkF8 = fn_1_1798B0(reader, 50, 0);
    self->unkFC = fn_1_1798B0(reader, 51, 0);
    self->unk100 = fn_1_1798B0(reader, 52, 0);
    s32 row = 53;
    for (int i = 0; i < 4; i++) {
        readVec(&self->sets[i].a, reader, row);
        readVec(&self->sets[i].b, reader, row + 1);
        readVec(&self->sets[i].c, reader, row + 2);
        row += 3;
    }
    self->unk194 = fn_1_1798B0(reader, row, 0);
    self->unk198 = fn_1_179780(reader, row + 1, 0) != 0;
    self->unk19C = fn_1_1798B0(reader, row + 2, 0);
    self->unk1A0 = fn_1_179780(reader, row + 3, 0) != 0;
    self->unk1A1 = fn_1_179780(reader, row + 4, 0) != 0;
    self->unk1A4 = fn_1_1798B0(reader, row + 5, 0);
    self->unk1A8 = fn_1_1798B0(reader, row + 6, 0);
    self->unk1AC = fn_1_1798B0(reader, row + 7, 0);
    self->unk1B0 = fn_1_1798B0(reader, row + 8, 0);
    self->unk1B4 = fn_1_1798B0(reader, row + 9, 0);
    self->unk1B8 = fn_1_1798B0(reader, row + 10, 0);
    self->unk1BC = fn_1_1798B0(reader, row + 11, 0);
    self->unk1C0 = fn_1_1798B0(reader, row + 12, 0);
    self->unk1C4 = fn_1_1798B0(reader, row + 13, 0);
    self->unk1C8 = fn_1_1798B0(reader, row + 14, 0);
    self->unk1CC = fn_1_1798B0(reader, row + 15, 0);
    self->unk1D0 = fn_1_1798B0(reader, row + 16, 0);
    readVec(&self->unk1D4, reader, row + 17);
    self->unk1E0 = fn_1_1798B0(reader, row + 18, 0);
    self->unk1E4 = fn_1_1798B0(reader, row + 19, 0);
    self->unk1E8 = fn_1_1798B0(reader, row + 20, 0);
    self->unk1EC = fn_1_1798B0(reader, row + 21, 0);
    readVec(&self->unk1F0, reader, row + 22);
    row += 23;
    if (version >= 22) {
        self->unk1FC = fn_1_1798B0(reader, row, 0);
        self->unk200 = fn_1_1798B0(reader, row + 1, 0);
        readVec(&self->unk204, reader, row + 2);
        row += 3;
    } else {
        self->unk1FC = self->unk1E8;
        self->unk200 = self->unk1EC;
        self->unk204.x = self->unk1F0.x;
        self->unk204.y = self->unk1F0.y;
        self->unk204.z = self->unk1F0.z;
    }
    if (version >= 23) {
        self->unk210 = fn_1_1798B0(reader, row, 0);
        self->unk214 = fn_1_1798B0(reader, row + 1, 0);
    } else {
        self->unk210 = lbl_1_rodata_13E28;
        self->unk214 = lbl_1_rodata_13E28;
    }

    fn_1_179630(reader, -1);
    reader->handler->release(reader);
    return self;
}
