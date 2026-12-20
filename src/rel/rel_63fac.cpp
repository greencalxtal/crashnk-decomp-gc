// REL unit .text 0x63FAC..0x64108 (fn_1_63FAC).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Constructor: forwards its arguments to the base constructor fn_1_530B8
// (the eighth word argument is forced to 5), installs the two vtable words at
// +4/+0x30, constructs the igObject subobject at +0x1BC, initialises the
// fields below from the global race settings objects and returns this.
//
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern "C" {
extern char lbl_1_data_CD88;
extern char lbl_1_data_CDCC;
extern char lbl_1_data_CE1C;
extern char lbl_1_bss_1B510;
extern char lbl_1_bss_1ED2C;
extern char lbl_1_bss_27C0;
extern char lbl_1_bss_84C0;
extern float lbl_1_rodata_147F8;
extern float lbl_1_rodata_147FC;
extern float lbl_1_rodata_14800;

void fn_1_530B8(void* self, void* a1, void* a2, void* a3, void* a4,
                void* a5, void* a6, int a7, void* a8, void* a9, void* a10);
void __ct__8igObjectFv(void* self);
float fn_1_80264(void* a, void* b, void* c);

void* fn_1_63FAC(void* self, void* a1, void* a2, void* a3, void* a4, void* a5,
                 void* a6, void* a7, void* a8, void* a9) {
    char* s = (char*)self;

    fn_1_530B8(self, a1, a2, a3, a4, a5, a6, 5, a7, a8, a9);

    *(void**)(s + 0x04) = &lbl_1_data_CD88;
    *(void**)(s + 0x30) = (char*)&lbl_1_data_CD88 + 0x10;
    *(u32*)(s + 0x170) = 0;

    __ct__8igObjectFv(s + 0x1BC);
    *(void**)(s + 0x1BC) = &lbl_1_data_CE1C;
    *(void**)(s + 0x1BC) = &lbl_1_data_CDCC;

    f32 zero = lbl_1_rodata_147F8;
    *(f32*)(s + 0x1D8) = zero;
    *(f32*)(s + 0x1F4) = zero;
    *(f32*)(s + 0x200) = zero;
    *(u8*)(s + 0x204) = 0;
    *(u8*)(s + 0x205) = 0;
    *(u8*)(s + 0x206) = 0;
    *(u8*)(s + 0x207) = 0;
    *(u8*)(s + 0x208) = 0;
    *(u8*)(s + 0x209) = 0;
    *(f32*)(s + 0x21C) = zero;
    *(u8*)(s + 0x220) = 0;
    *(u8*)(s + 0x230) = 0;

    char* p = *(char**)&lbl_1_bss_1B510;
    *(f32*)(s + 0x174) = *(f32*)(p + 0x08);
    *(f32*)(s + 0x178) = *(f32*)(p + 0x0C);
    *(f32*)(s + 0x17C) = *(f32*)(p + 0x10);
    *(f32*)(s + 0x180) = *(f32*)(p + 0x14);
    *(f32*)(s + 0x184) = *(f32*)(p + 0x18);
    *(f32*)(s + 0x188) = *(f32*)(p + 0x1C);
    *(f32*)(s + 0x1E0) = *(f32*)(s + 0x180);

    char* q = *(char**)&lbl_1_bss_27C0;
    f32 f = fn_1_80264(*(void**)&lbl_1_bss_1ED2C, *(void**)(q + 0x54),
                      *(void**)(q + 0x58));
    *(f32*)(s + 0x224) = f * lbl_1_rodata_14800 + lbl_1_rodata_147FC;

    char* r = *(char**)&lbl_1_bss_84C0;
    r = *(char**)(r + 0x04);
    r = *(char**)(r + 0x0C);
    *(u32*)(s + 0x234) = (u32)r + 0x3A98;
    return self;
}
}
