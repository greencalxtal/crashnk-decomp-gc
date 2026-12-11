// REL unit .text 0xE1608..0xE1868 (weapons: effect emitter variant).
//
// fn_1_E1608 runs the base update fn_1_E08C0(self, arg), submits the position
// at self+0x10 and the transform of self+0x1C (fn_1_E176C), selects a float
// from the engine global by the byte at self+0x2C, creates the stream at
// +0x30 (lbl_1_data_126F4), submits it again, sets the stream radius and posts
// the lbl_1_data_12700 event.
// fn_1_E176C rounds the four floats of the input into the output.
// fn_1_E17E0 sets stream mode (2, 0), writes lbl_1_rodata_15848 at +0x114 of
// the stream's first object, updates it and reports whether the stream is live
// and fn_1_E0878(self) is nonzero.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1608.s).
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
void fn_1_E176C(float* out, float* in);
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
extern char lbl_1_data_126F4[];
extern char lbl_1_data_12700[];
extern float lbl_1_rodata_15840;
extern float lbl_1_rodata_15844;
extern float lbl_1_rodata_15848;

void fn_1_E1608(void* self, void* arg) {
    fn_1_E08C0(self, arg);
    Vec3 pos;
    pos.x = *(float*)((char*)self + 0x10);
    pos.y = *(float*)((char*)self + 0x14);
    pos.z = *(float*)((char*)self + 0x18);
    fn_1_6C33C(*(void**)((char*)self + 0x34), &pos.x);
    float m[4];
    fn_1_E176C(m, (float*)((char*)self + 0x1C));
    fn_1_6C3A8(*(void**)((char*)self + 0x34), m);
    fn_1_6C4C0(*(void**)((char*)self + 0x34));
    float radius;
    if (*(u8*)((char*)self + 0x2C) == 0)
        radius = *(float*)((char*)lbl_1_bss_3ECE4 + 0x13C);
    else
        radius = *(float*)((char*)lbl_1_bss_3ECE4 + 0x140);
    void* stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_126F4, 0, 0);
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
    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_12700, (char*)self + 0x10, 0, 0,
                lbl_1_rodata_15840, lbl_1_rodata_15844);
}

void fn_1_E176C(float* out, float* in) {
    out[0] = (float)in[0];
    out[1] = (float)in[1];
    out[2] = (float)in[2];
    out[3] = (float)-(-in[3]);
}

u32 fn_1_E17E0(void* self) {
    void* stream = *(void**)((char*)self + 0x34);
    fn_1_6C160(stream, 2, 0);
    *(float*)((char*)*(void**)stream + 0x114) = lbl_1_rodata_15848;
    fn_1_6C0D8(stream);
    u32 result = 0;
    if (*(u8*)((char*)stream + 0x1C) != 0) {
        if (fn_1_E0878(self))
            result = 1;
    }
    return result;
}
}
