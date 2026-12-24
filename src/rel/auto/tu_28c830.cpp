// main_rel unit .text 0x28C830-0x28C9F8
// fn_1_28C830(self,a,b): stamps the vtable (3CF0,
// then 33DF8 overwrites it), copies the vec4 results
// of fn_1_2F1DAC(b, a+0x10) and fn_1_2F1DAC(b, a+0x20)
// into self+0x10 and self+0x20, copies a+0x30 to
// self+0x30, the fn_1_2F1D44(b, a+0x40) result into
// self+0x40, sets the bss constant k at 0x50..0x58 and
// -k at 0x60..0x68, clears the word at 0x70, calls
// fn_1_2334E8(self) and returns self.
// fn_1_28C96C(tri,out,base): cross product of the two
// edges of the 16-byte-stride vertices indexed by the
// three u16 in tri (out = (p2-p1) x (p0-p1)). out[3]
// is the uninitialised f8 of the retail (caller's reg).

typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern char lbl_1_data_3CF0[];
extern char lbl_1_data_33DF8[];
extern f32 lbl_1_bss_66CFC;

extern "C" {
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1D44(f32* out, void* a, void* b);
void fn_1_2334E8(void* arg0);
}

extern "C" void* fn_1_28C830(void* self_, void* a_, void* b_) {
    char* self = (char*)self_;
    char* a = (char*)a_;
    char* b = (char*)b_;
    f32 local30[4];
    f32 local20[4];
    f32 local10[4];
    f32 k;
    f32 nk;

    *(char**)self = lbl_1_data_3CF0;
    *(char**)self = lbl_1_data_33DF8;

    fn_1_2F1DAC(local30, b, a + 0x10);
    *(f32*)(self + 0x10) = local30[0];
    *(f32*)(self + 0x14) = local30[1];
    *(f32*)(self + 0x18) = local30[2];
    *(f32*)(self + 0x1C) = local30[3];

    fn_1_2F1DAC(local20, b, a + 0x20);
    *(f32*)(self + 0x20) = local20[0];
    *(f32*)(self + 0x24) = local20[1];
    *(f32*)(self + 0x28) = local20[2];
    *(f32*)(self + 0x2C) = local20[3];

    *(f32*)(self + 0x30) = *(f32*)(a + 0x30);
    fn_1_2F1D44(local10, b, a + 0x40);

    *(f32*)(self + 0x40) = local10[0];
    k = lbl_1_bss_66CFC;
    *(f32*)(self + 0x44) = local10[1];
    *(f32*)(self + 0x48) = local10[2];
    *(f32*)(self + 0x4C) = local10[3];
    nk = -k;
    *(f32*)(self + 0x50) = k;
    *(f32*)(self + 0x54) = k;
    *(f32*)(self + 0x58) = k;
    *(f32*)(self + 0x60) = nk;
    *(f32*)(self + 0x64) = nk;
    *(f32*)(self + 0x68) = nk;
    *(u32*)(self + 0x70) = 0;

    fn_1_2334E8(self);
    return self;
}

extern "C" void fn_1_28C96C(void* tri_, void* out_, void* base_) {
    u16* tri = (u16*)tri_;
    f32* out = (f32*)out_;
    char* base = (char*)base_;
    f32* p0 = (f32*)(base + tri[0] * 16);
    f32* p1 = (f32*)(base + tri[1] * 16);
    f32* p2 = (f32*)(base + tri[2] * 16);
    f32 e1x = p0[0] - p1[0];
    f32 e1y = p0[1] - p1[1];
    f32 e1z = p0[2] - p1[2];
    f32 e2x = p2[0] - p1[0];
    f32 e2y = p2[1] - p1[1];
    f32 e2z = p2[2] - p1[2];
    f32 f8; /* uninitialised in retail: f8 is the caller's register */

    out[0] = e2y * e1z - e2z * e1y;
    out[1] = e2z * e1x - e2x * e1z;
    out[2] = e2x * e1y - e2y * e1x;
    out[3] = f8;
}
