// REL unit .text 0xE19C8..0xE1B3C (weapons: effect emitter update/transform).
//
// fn_1_E19C8 runs the base update fn_1_E08C0(self, arg), submits the position
// at self+0x10 to the stream at self+0x34, builds the 4-float transform of
// self+0x1C with fn_1_E1A80 and submits it, then posts the event
// fn_1_1031B8(pool, lbl_1_data_1273C, self+0x10, 0, 0, f1, f2).
// fn_1_E1A80 rounds the four floats of the input into the output (the double
// negation of the fourth is a no-op).
// fn_1_E1AF4 sets the stream mode (5, 0), updates it and returns its +0x1C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e19c8.s).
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
void fn_1_6C33C(void* stream, float* v);
void fn_1_E1A80(float* out, float* in);
void fn_1_6C3A8(void* stream, float* m);
void fn_1_6C4C0(void* stream);
int fn_1_1031B8(void* mgr, char* name, void* pos, int a, int b, float f1, float f2);
void fn_1_6C160(void* stream, int a, int b);
void fn_1_6C0D8(void* stream);

extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_1273C[];
extern float lbl_1_rodata_15850;
extern float lbl_1_rodata_15854;

void fn_1_E19C8(void* self, void* arg) {
    fn_1_E08C0(self, arg);
    Vec3 pos;
    pos.x = *(float*)((char*)self + 0x10);
    pos.y = *(float*)((char*)self + 0x14);
    pos.z = *(float*)((char*)self + 0x18);
    fn_1_6C33C(*(void**)((char*)self + 0x34), &pos.x);
    float m[4];
    fn_1_E1A80(m, (float*)((char*)self + 0x1C));
    fn_1_6C3A8(*(void**)((char*)self + 0x34), m);
    fn_1_6C4C0(*(void**)((char*)self + 0x34));
    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_1273C, (char*)self + 0x10, 0, 0,
                lbl_1_rodata_15850, lbl_1_rodata_15854);
}

void fn_1_E1A80(float* out, float* in) {
    out[0] = (float)in[0];
    out[1] = (float)in[1];
    out[2] = (float)in[2];
    out[3] = (float)-(-in[3]);
}

u32 fn_1_E1AF4(void* self) {
    void* stream = *(void**)((char*)self + 0x34);
    fn_1_6C160(stream, 5, 0);
    fn_1_6C0D8(stream);
    return *(u8*)((char*)stream + 0x1C);
}
}
