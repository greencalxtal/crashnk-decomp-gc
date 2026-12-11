// REL unit .text 0xE1328..0xE14FC (weapons: effect emitter variant).
//
// fn_1_E1328 runs the base update fn_1_E08C0(self, arg), submits the position
// at self+0x10, selects a float from the engine global by the byte at +0x2C,
// creates the stream at +0x30 (lbl_1_data_126A0), submits position and
// transform, sets its radius and posts the lbl_1_data_126AC event.
// fn_1_E1474 sets stream mode (2, 0), writes lbl_1_rodata_15838 at +0x114 of
// the stream's first object, updates it and reports whether the stream is
// live and fn_1_E0878(self) is nonzero.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1328.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Vec3 { float x, y, z; };

extern "C" {
void fn_1_E08C0(void* self, void* arg);
u32 fn_1_E0878(void* self);
void fn_1_6C33C(void* stream, float* v);
void fn_1_6C3A8(void* stream, float* m);
void fn_1_6C4C0(void* stream);
void* fn_1_6C4B4(void* stream);
void fn_800A70F4(void* p, float* v);
void fn_1_6C160(void* stream, int a, int b);
void fn_1_6C0D8(void* stream);
int fn_1_1031B8(void* mgr, char* name, void* pos, int a, int b, float f1, float f2);
void* fn_1_68E30(void* pool, char* name, int a, int b);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_3ECE4;
extern char lbl_1_data_126A0[];
extern char lbl_1_data_126AC[];
extern float lbl_1_rodata_15830;
extern float lbl_1_rodata_15834;
extern float lbl_1_rodata_15838;

void fn_1_E1328(void* self, void* arg) {
    fn_1_E08C0(self, arg);
    Vec3 pos;
    pos.x = *(float*)((char*)self + 0x10);
    pos.y = *(float*)((char*)self + 0x14);
    pos.z = *(float*)((char*)self + 0x18);
    fn_1_6C33C(*(void**)((char*)self + 0x34), &pos.x);
    fn_1_6C4C0(*(void**)((char*)self + 0x34));
    float radius;
    if (*(u8*)((char*)self + 0x2C) == 0)
        radius = *(float*)((char*)lbl_1_bss_3ECE4 + 0x144);
    else
        radius = *(float*)((char*)lbl_1_bss_3ECE4 + 0x148);
    void* stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_126A0, 0, 0);
    *(void**)((char*)self + 0x30) = stream;
    fn_1_6C33C(stream, (float*)((char*)self + 0x10));
    fn_1_6C3A8(stream, (float*)((char*)self + 0x1C));
    float v[3];
    v[0] = radius;
    v[1] = radius;
    v[2] = radius;
    fn_800A70F4(fn_1_6C4B4(stream), v);
    fn_1_6C4C0(stream);
    fn_1_6C160(stream, 0, 0);
    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_126AC, (char*)self + 0x10, 0, 0,
                lbl_1_rodata_15830, lbl_1_rodata_15834);
}

u32 fn_1_E1474(void* self) {
    void* stream = *(void**)((char*)self + 0x34);
    fn_1_6C160(stream, 2, 0);
    *(float*)((char*)*(void**)stream + 0x114) = lbl_1_rodata_15838;
    fn_1_6C0D8(stream);
    u32 result = 0;
    if (*(u8*)((char*)stream + 0x1C) != 0) {
        if (fn_1_E0878(self))
            result = 1;
    }
    return result;
}
}
