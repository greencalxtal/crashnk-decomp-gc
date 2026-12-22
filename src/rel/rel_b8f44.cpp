// REL unit .text 0xB8F44..0xB92B0 (weapons: rocket item).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0b8f44.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

// Pool owner at Weapon+0: the release virtual is at vtable +0x2C.
struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* object);  // 0x2C
};

struct Weapon {
    u8 pad0[4];
    void* unk4;       // 0x04
    u8 pad8[0x14];    // 0x08..0x1C
    f32 unk1C;        // 0x1C
    f32 unk20;        // 0x20
    f32 unk24;        // 0x24
    u8 unk28[0x14];   // 0x28..0x3C
    void* unk3C;      // 0x3C
    u32 unk40;        // 0x40
    s32 unk44;        // 0x44
};

struct Sub2 {
    u8 pad0[8];
    u32 unk8;
};

struct Sub1 {
    u8 pad0[4];
    Sub2* unk4;
};

struct Bss43CDC {
    u8 pad0[0x294];
    void* unk294;
};

extern "C" {
extern char lbl_1_data_110C8[];
extern char lbl_1_data_110D8[];
extern char lbl_1_data_110EC[];
extern char lbl_1_data_11100[];
extern f32 lbl_1_rodata_151E8;
extern f32 lbl_1_rodata_151EC;
extern f32 lbl_1_rodata_151F0;
extern f32 lbl_1_rodata_151F8;
extern void* lbl_1_bss_16CB0;
extern f32 lbl_1_bss_2D598;
extern u8 lbl_1_bss_2D59C;
extern Bss43CDC* lbl_1_bss_43CDC;
extern Sub1* lbl_1_bss_84C0;

void fn_1_B7600(void* object, void* a, void* b, s32 c, s32 d);
void fn_1_B763C(void* object, s32 flags);
void fn_1_B769C(void* object);
void* fn_1_68E30(void* pool, char* name, s32 a, s32 b);
void fn_1_69010(void* pool, void* object);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, void* vec);
void fn_1_6C4C0(void* stream);
s32 fn_1_1031B8(void* mgr, char* event, f32* pos, s32 a, s32 b, f32 c, f32 d);
void fn_1_1032D0(void* mgr, s32 id, f32* pos, s32 a, f32 c, f32 d);
void fn_1_103308(void* mgr, s32 id);
void fn_800A66FC(void* mat);
void fn_800AAF98(void* obj, void* mat);

void* fn_1_B8F44(void* arg0, void* arg1, void* arg2) {
    Weapon* self = (Weapon*)arg0;

    fn_1_B7600(self, arg1, arg2, 3, 0x24);
    self->unk4 = lbl_1_data_11100;
    self->unk40 = 0;
    self->unk44 = -1;
    self->unk3C = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_110C8, 0, 0);
    return self;
}

void fn_1_B8FB8(Weapon* self) {
    f32 vec[6];
    f32 mat[16];
    f32 scale;
    f32 x, y, z;

    fn_1_B769C(self);
    if (self->unk40 < 1000) {
        if (lbl_1_bss_2D59C == 0) {
            lbl_1_bss_2D59C = 1;
            lbl_1_bss_2D598 = lbl_1_rodata_151E8;
        }
        fn_800A66FC(mat);
        fn_800AAF98(self->unk28, mat);
        scale = lbl_1_bss_2D598 *
                (lbl_1_rodata_151E8 - (f32)(s32)self->unk40 / lbl_1_rodata_151EC);
        x = mat[8] * scale;
        y = mat[9] * scale;
        z = mat[10] * scale;
        vec[0] = self->unk1C - x;
        vec[1] = self->unk20 - y;
        vec[2] = self->unk24 - z;
        vec[3] = x;
        vec[4] = y;
        vec[5] = z;
        fn_1_6C33C(self->unk3C, vec);
    } else {
        fn_1_6C33C(self->unk3C, &self->unk1C);
    }
    fn_1_6C3A8(self->unk3C, self->unk28);
    fn_1_6C4C0(self->unk3C);
    {
        void* mgr = lbl_1_bss_43CDC;
        if (self->unk40 == 0) {
            fn_1_1031B8(mgr, lbl_1_data_110D8, &self->unk1C, 0, 0,
                        lbl_1_rodata_151F0, lbl_1_rodata_151E8);
            self->unk44 = fn_1_1031B8(mgr, lbl_1_data_110EC, &self->unk1C,
                                     0, 0, lbl_1_rodata_151F0,
                                     lbl_1_rodata_151E8);
        }
        if (self->unk44 != -1) {
            fn_1_1032D0(mgr, self->unk44, &self->unk1C, 0,
                        (f32)(s32)self->unk40, lbl_1_rodata_151E8);
        }
    }
    self->unk40 += lbl_1_bss_84C0->unk4->unk8;
}

void fn_1_B91FC(Weapon* self) {
    if (self != 0) {
        self->unk4 = lbl_1_data_11100;
        s32 id = self->unk44;
        if (id != -1) {
            u8 flag = 0;
            void* entry = lbl_1_bss_43CDC->unk294;
            if (entry != 0 && (((Sub2*)entry)->unk8 & 2)) {
                flag = 1;
            }
            if (flag) {
                fn_1_103308(lbl_1_bss_43CDC, id);
            }
        }
        fn_1_69010(lbl_1_bss_16CB0, self->unk3C);
        fn_1_B763C(self, 0);
    }
    (*(Allocator**)self)->release(self);
}
}
