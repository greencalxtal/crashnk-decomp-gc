// REL unit .text 0xBC56C..0xBC7B0 (weapons: power-up stream object).
//
// fn_1_BC56C is the constructor: base fn_1_B7B90(self, a, b, 5, 0x28), vtable
// lbl_1_data_11388, the +0x40 member initialised by fn_1_1061B0, and the
// +0x3C stream created by fn_1_68E30.
// fn_1_BC5F8 updates it: base fn_1_B7C2C(self), submits the +0x1C/+0x28
// vectors, sets the stream mode from the byte at object+0x70, and posts
// fn_1_106270 event on +0x40 plus the +0x5C == 2 event.
// fn_1_BC6EC destroys it (vtable restore, stream release, event stop,
// fn_1_1061FC(this+0x40, -1), base fn_1_B7BCC) and runs the slot-0x2C tail
// virtual call, as fn_1_BC480 does.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bc56c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Meta;
struct VTable {
    char pad[0x2C];
    void (*fn2C)(Meta* meta, void* self);
};
struct Meta {
    VTable* vt;
};

extern "C" {
void fn_1_B7B90(void* self, int a, int b, int c, int d);
void fn_1_B7C2C(void* self);
void fn_1_B7BCC(void* self, int a);
void fn_1_1061B0(void* p, char* name, float f1, float f2, float f3);
void fn_1_106270(void* p, int a, void* pos, int b, float f);
void fn_1_1061FC(void* p, int a);
void* fn_1_68E30(void* pool, char* name, int a, void* b);
void fn_1_69010(void* pool, void* p);
void fn_1_6C33C(void* stream, void* v);
void fn_1_6C3A8(void* stream, void* m);
void fn_1_6C4C0(void* stream);
void fn_1_6C160(void* stream, int a, int b);
void fn_1_6C0D8(void* stream);
int fn_1_1031B8(void* mgr, char* name, void* pos, int a, int b, float f1, float f2);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_11338[];
extern char lbl_1_data_1134C[];
extern char lbl_1_data_1135C[];
extern char lbl_1_data_11370[];
extern char lbl_1_data_11388[];
extern float lbl_1_rodata_15298;
extern float lbl_1_rodata_1529C;
extern float lbl_1_rodata_152A0;
extern float lbl_1_rodata_152A4;

void* fn_1_BC56C(void* self, int a, int b) {
    fn_1_B7B90(self, a, b, 5, 0x28);
    *(void**)((char*)self + 4) = lbl_1_data_11388;
    fn_1_1061B0((char*)self + 0x40, lbl_1_data_11338,
                lbl_1_rodata_15298, lbl_1_rodata_1529C, lbl_1_rodata_1529C);
    *(void**)((char*)self + 0x3C) =
        fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_1134C, 0, (void*)&lbl_1_bss_16CB0);
    return self;
}

void fn_1_BC5F8(void* self) {
    fn_1_B7C2C(self);
    void* obj = *(void**)((char*)self + 8);
    void* stream = *(void**)((char*)self + 0x3C);
    fn_1_6C33C(stream, (char*)self + 0x1C);
    fn_1_6C3A8(stream, (char*)self + 0x28);
    if (*(u8*)((char*)obj + 0x70) != 0)
        fn_1_6C160(stream, 1, 0);
    else
        fn_1_6C160(stream, 0, 0);
    fn_1_6C4C0(stream);
    fn_1_6C0D8(stream);
    fn_1_106270((char*)self + 0x40, 1, (char*)self + 0x1C, 0,
                lbl_1_rodata_152A0);
    if (*(int*)((char*)self + 0x5C) == 2)
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_11370, (char*)self + 0x1C, 0, 0,
                    lbl_1_rodata_152A0, lbl_1_rodata_152A4);
}

void fn_1_BC6EC(void* self) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_11388;
        fn_1_69010(lbl_1_bss_16CB0, *(void**)((char*)self + 0x3C));
        if (*(int*)((char*)self + 0x5C) != 1)
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_1135C, (char*)self + 0x1C,
                        0, 0, lbl_1_rodata_152A0, lbl_1_rodata_152A4);
        fn_1_1061FC((char*)self + 0x40, -1);
        fn_1_B7BCC(self, 0);
    }
    Meta* meta = *(Meta**)self;
    meta->vt->fn2C(meta, self);
}
}
