// REL unit .text 0xC28D8..0xC2BB8 (weapons: power-up effect object).
//
// fn_1_C28D8 / fn_1_C29F8 are constructors: they copy the vec3 argument to a
// stack temporary, call fn_1_169C94(self, a, c/d, &v, f1, f2), initialise the
// member at +0x30 with fn_1_AE7C0, run four vtable stores (lbl_1_data_B2F0
// then lbl_1_data_11600 at +4 and +0x30, +0x38 = 0x20), copy the 4 floats at
// b+0x00/0x10..0x1C to +0x40/+0x50..0x5C, create the +0x3C object with
// fn_1_DABF4/fn_1_DAE4C and set +0x60 = 0, +0x24 = 1.
// fn_1_C2B08 destroys it: the two vtable restores, the +0x3C release through
// fn_1_DB0B8, fn_1_AE80C(+0x30, 0) and fn_1_169CFC(self, 0), then delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c28d8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

struct Vec3 { float x, y, z; };

extern "C" {
void fn_1_169C94(void* self, void* a, void* b, void* v, float f1, float f2);
void fn_1_169CFC(void* self, int a);
void fn_1_AE7C0(void* p);
void fn_1_AE80C(void* p, int a);
void* fn_1_DABF4(void* mgr, void* self, float f);
void* fn_1_DAE4C(void* mgr, void* self, void* a);
void fn_1_DB0B8(void* mgr, void* p);
void fn_80006E00(void* p);

extern void* lbl_1_bss_36DB4;
extern char lbl_1_data_B2F0[];
extern char lbl_1_data_11600[];
extern float lbl_1_rodata_15360;
extern float lbl_1_rodata_15364;

static void common_pre(void* self, void* b) {
    *(void**)((char*)self + 4) = lbl_1_data_B2F0;
    *(void**)((char*)self + 0x30) = lbl_1_data_B2F0 + 0x10;
    *(void**)((char*)self + 4) = lbl_1_data_11600;
    *(void**)((char*)self + 0x30) = lbl_1_data_11600 + 0x10;
    *(int*)((char*)self + 0x38) = 0x20;
    *(float*)((char*)self + 0x40) = *(float*)((char*)b + 0x00);
    *(float*)((char*)self + 0x50) = *(float*)((char*)b + 0x10);
    *(float*)((char*)self + 0x54) = *(float*)((char*)b + 0x14);
    *(float*)((char*)self + 0x58) = *(float*)((char*)b + 0x18);
    *(float*)((char*)self + 0x5C) = *(float*)((char*)b + 0x1C);
}

static void common_post(void* self, void* created) {
    *(void**)((char*)self + 0x3C) = created;
    *(u8*)((char*)self + 0x60) = 0;
    *(u8*)((char*)self + 0x24) = 1;
}

void* fn_1_C28D8(void* self, void* a, Vec3* v, void* b, void* c, float f) {
    Vec3 tmp = *v;
    fn_1_169C94(self, a, c, &tmp, lbl_1_rodata_15360, lbl_1_rodata_15364);
    fn_1_AE7C0((char*)self + 0x30);
    common_pre(self, b);
    common_post(self, fn_1_DABF4(lbl_1_bss_36DB4, self, f));
    return self;
}

void* fn_1_C29F8(void* self, void* a, Vec3* v, void* b, void* c, void* d, float f) {
    Vec3 tmp = *v;
    fn_1_169C94(self, a, d, &tmp, lbl_1_rodata_15360, lbl_1_rodata_15364);
    fn_1_AE7C0((char*)self + 0x30);
    common_pre(self, b);
    common_post(self, fn_1_DAE4C(lbl_1_bss_36DB4, self, c));
    return self;
}

void* fn_1_C2B08(void* self, s16 flag) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_11600;
        *(void**)((char*)self + 0x30) = lbl_1_data_11600 + 0x10;
        if (*(void**)((char*)self + 0x3C) != 0)
            fn_1_DB0B8(lbl_1_bss_36DB4, *(void**)((char*)self + 0x3C));
        *(void**)((char*)self + 4) = lbl_1_data_B2F0;
        *(void**)((char*)self + 0x30) = lbl_1_data_B2F0 + 0x10;
        fn_1_AE80C((char*)self + 0x30, 0);
        fn_1_169CFC(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
