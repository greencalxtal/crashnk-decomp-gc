// REL unit .text 0xCAF38..0xCB0C4 (weapons: item ctor, whole auto unit
// tu_0caf38).
//
// fn_1_CAF38 builds an item: a 0x33-id setup call with the three source floats,
// fn_1_AE7C0 on +0x30, the B2F0 vtable block then the 11B58 one (+0x30 = its
// +0x10, +0x38 = 0x40, +0x3C = a4), fn_1_CB0C4 into the +0x84 quaternion,
// +0x9C/+0xA0/+0xA4 from a6/a7/a5, flag bytes +0xA8..+0xAA, then the entry
// from lbl_1_bss_1ED2C->0x34->+0x8[a4] (id + name): the name is copied to
// +0x44, its id goes to fn_1_AE560 and +0xB4 is set when +0x40 == 0x14 and
// fn_8003D81C(id, lbl_1_data_11B50) == 0.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0caf38.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct Vtbl16 {
    u8 pad0[0x10];
    void* fn10;  // 0x10 (stored as a data pointer here)
};

struct ItemCAF38 {
    void* f0;       // 0x00
    void* f4;       // 0x04
    u8 pad8[0x28];  // 0x08
    void* f30;      // 0x30
    u8 pad34[0x4];
    u32 f38;        // 0x38
    s32 f3C;        // 0x3C
    s32 f40;        // 0x40
    char f44[0x40]; // 0x44
    f32 f84;        // 0x84
    f32 f88;        // 0x88
    f32 f8C;        // 0x8C
    f32 f90;        // 0x90
    u32 f94;        // 0x94
    u32 f98;        // 0x98
    u32 f9C;        // 0x9C
    u32 fA0;        // 0xA0
    u32 fA4;        // 0xA4
    u8 fA8;         // 0xA8
    u8 fA9;         // 0xA9
    u8 fAA;         // 0xAA
    u8 padAB[1];
    u32 fAC;        // 0xAC
    u8 padB0[4];
    u8 fB4;  // 0xB4
};

struct TableEntry {
    u32 id;      // 0x00
    u8 pad4[4];
    char* name;  // 0x08
    u8 padC[0x20];
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct Table {
    u8 pad0[8];
    TableEntry* entries;  // 0x08
};

struct World1ED2C {
    u8 pad0[0x34];
    Table* f34;
};

extern "C" {

extern char lbl_1_data_B2F0[];
extern char lbl_1_data_11B58[];
extern char lbl_1_data_11B50[];
extern World1ED2C* lbl_1_bss_1ED2C;

#ifdef PORT  // PowerPC passes a struct by address
void fn_1_169C94(void* self, void* a2, u32 a3, const Vec3& v, f32 f1, f32 f2, f32 f3, f32 f4);
#else
void fn_1_169C94(void* self, void* a2, u32 a3, Vec3 v, f32 f1, f32 f2, f32 f3, f32 f4);
#endif
void fn_1_AE7C0(void* p);
void fn_1_CB0C4(f32* out, s32 a2, void* a3, u32 a4);
s32 fn_1_AE560(void* p);
s32 fn_8003D81C(u32 a, char* b);
char* strcpy(char* dst, const char* src);

ItemCAF38* fn_1_CAF38(ItemCAF38* self, void* a2, f32* v, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    f32 q[4];
    Vec3 t = { v[0], v[1], v[2] };
    u8 flag = 0;

    fn_1_169C94(self, a2, 0x33, t, 7.0f, 7.0f, t.y, t.x);
    fn_1_AE7C0((u8*)self + 0x30);
    self->f4 = lbl_1_data_B2F0;
    self->f30 = lbl_1_data_B2F0 + 0x10;
    self->f38 = 0x40;
    self->f4 = lbl_1_data_11B58;
    self->f30 = lbl_1_data_11B58 + 0x10;
    self->f3C = a4;
    fn_1_CB0C4(q, a3, lbl_1_data_11B58, 0x40);
    self->f84 = q[0];
    self->f88 = q[1];
    self->f8C = q[2];
    self->f90 = q[3];
    self->f94 = 0;
    self->f98 = 0;
    self->f9C = a6;
    self->fA0 = a7;
    self->fA4 = a5;
    self->fA8 = 0;
    self->fA9 = 0;
    self->fAA = 1;
    self->fAC = 0;

    TableEntry* entry = &lbl_1_bss_1ED2C->f34->entries[self->f3C];
    u32 id = entry->id;
    strcpy(self->f44, entry->name);
    self->f40 = fn_1_AE560(self->f44);
    if (self->f40 == 0x14 && fn_8003D81C(id, lbl_1_data_11B50) == 0) {
        flag = 1;
    }
    self->fB4 = flag;
    return self;
}

}  // extern "C"
