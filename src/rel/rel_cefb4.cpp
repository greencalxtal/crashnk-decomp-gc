// REL unit .text 0xCEFB4..0xCF114 (weapons: item effect update and sound
// handle, hot census function; tail of auto unit tu_0cc634).
//
// fn_1_CEFB4: runs fn_1_CDD90 or fn_1_CE744 on self depending on the +0x8
// object's +0x38 byte. When the +0x64 handle exists it sends the +0xC..+0x14
// vector to fn_1_106270 with a flag (1 only when +0x3C state is 3 with +0x5D
// clear, or when +0x38 is clear; forced to 0 unless the +0x4C object has +0x1E
// equal to 1) and the rodata scale. Otherwise it creates the handle once with
// fn_1_1061B0 from the vtable +0x1C object (0x24 argument), the +0x38-selected
// data block and three rodata floats.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cc634.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct SubCE {
    u8 pad0[0xC];
    f32 x, y, z;  // 0x0C
    u8 pad18[0x38 - 0x18];
    u8 b38;  // 0x38
    u8 pad39[0x3C - 0x39];
    s32 f3C;  // 0x3C
};

struct SelfCE {
    void* f0;  // 0x00
    u8 pad4[0x8 - 4];
    SubCE* f8;  // 0x08
    u8 padC[0x4C - 0xC];
    void* f4C;  // 0x4C
    u8 pad50[0x5D - 0x50];
    u8 b5D;  // 0x5D
    u8 pad5E[0x64 - 0x5E];
    u32 f64;  // 0x64
};

struct VecCE {
    f32 x, y, z;
};

extern "C" {

extern char lbl_1_data_11DA4[];
extern char lbl_1_data_11DBC[];
extern const f32 lbl_1_rodata_1552C;
extern const f32 lbl_1_rodata_1559C;
extern const f32 lbl_1_rodata_155A0;
extern const f32 lbl_1_rodata_155A4;

void fn_1_CDD90(SelfCE* self);
void fn_1_CE744(SelfCE* self);
void fn_1_106270(u32 handle, s32 flag, void* v, s32 c, f32 scale);
u32 fn_1_1061B0(void* a, void* b, f32 c, f32 d, f32 e);

void fn_1_CEFB4(SelfCE* self) {
    SubCE* sub = self->f8;

    if (sub->b38 != 0) {
        fn_1_CDD90(self);
    } else {
        fn_1_CE744(self);
    }
    if (self->f64 != 0) {
        s32 flag = 0;
        VecCE v;
        if (sub->f3C == 3 && self->b5D == 0) {
            flag = 1;
        } else if (sub->b38 == 0) {
            flag = 1;
        }
        v.x = sub->x;
        v.y = sub->y;
        v.z = sub->z;
        if (!(self->f4C != 0 && *(u8*)((char*)self->f4C + 0x1E) == 1)) {
            flag = 0;
        }
        fn_1_106270(self->f64, flag, &v, 0, lbl_1_rodata_1552C);
    } else {
        void* data = lbl_1_data_11DBC;
        void* obj;
        if (sub->b38 != 0) {
            data = lbl_1_data_11DA4;
        }
        obj = (*(void* (**)(void*, s32))(*(char**)self->f0 + 0x1C))(self->f0, 0x24);
        if (obj != 0) {
            self->f64 = fn_1_1061B0(obj, data, lbl_1_rodata_1559C,
                                   lbl_1_rodata_155A0, lbl_1_rodata_155A4);
        }
    }
}

}  // extern "C"
