// REL .text 0x97D54..0x98488 (auto/tu_097d54 + auto/tu_09838c).
//
// fn_1_97D54: TU static initializer (registered in .ctors). Retail builds a
// table of Vec3-pair temporaries on the stack and copies them into the
// 0x21C-byte block at lbl_1_bss_1FE18+0x444; the stack temporaries are dead,
// so only the final stores are kept. Source words are the DOL zero vector
// (lbl_801E6200, 3 words) or the REL constant table lbl_1_data_F850; the first
// three floats of the bss object get FLT_EPSILON/FLT_MAX/FLT_MIN.
// fn_1_9838C / fn_1_98440: constructors of a 0x1AC0-byte object whose arrays
// of Vec3 are built through fn_80007024 (array ctor helper).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef float f32;

extern "C" {
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern u32 lbl_801E6200[];
extern u32 lbl_1_data_F850[];
union Fnk525Bss {
    f32 f[3];
    u32 w[0x1A0];
};
extern Fnk525Bss lbl_1_bss_1FE18;
void fn_1_97D54();
void fn_80007024(void* dst, void (*ctor)(), int a, int b, int c);
void fn_1_8B284();
void* fn_1_98440(char* self);
void* memset(void*, int, unsigned long);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_97D54;
#pragma force_active off

#pragma opt_propagation off
extern "C" void fn_1_97D54() {
    Fnk525Bss& g = lbl_1_bss_1FE18;
    u32* zero = lbl_801E6200;
    u32* data = lbl_1_data_F850;
    u32* h = g.w + 0x111;
    g.f[0] = __float_epsilon;
    g.f[1] = __float_max;
    g.f[2] = __float_min;
    h[0] = zero[0];
    h[1] = zero[1];
    h[2] = zero[2];
    h[3] = zero[0];
    h[4] = zero[1];
    h[5] = zero[2];
    h[6] = zero[0];
    h[7] = zero[1];
    h[8] = zero[2];
    h[9] = data[48];
    h[10] = data[49];
    h[11] = data[50];
    h[12] = data[51];
    h[13] = data[52];
    h[14] = data[53];
    h[15] = zero[0];
    h[16] = zero[1];
    h[17] = zero[2];
    h[18] = zero[0];
    h[19] = zero[1];
    h[20] = zero[2];
    h[21] = data[54];
    h[22] = data[55];
    h[23] = data[56];
    h[24] = zero[0];
    h[25] = zero[1];
    h[26] = zero[2];
    h[27] = zero[0];
    h[28] = zero[1];
    h[29] = zero[2];
    h[30] = data[57];
    h[31] = data[58];
    h[32] = data[59];
    h[33] = zero[0];
    h[34] = zero[1];
    h[35] = zero[2];
    h[36] = data[60];
    h[37] = data[61];
    h[38] = data[62];
    h[39] = data[63];
    h[40] = data[64];
    h[41] = data[65];
    h[42] = data[66];
    h[43] = data[67];
    h[44] = data[68];
    h[45] = data[69];
    h[46] = data[70];
    h[47] = data[71];
    h[48] = data[72];
    h[49] = data[73];
    h[50] = data[74];
    h[51] = data[75];
    h[52] = data[76];
    h[53] = data[77];
    h[54] = data[78];
    h[55] = data[79];
    h[56] = data[80];
    h[57] = data[81];
    h[58] = data[82];
    h[59] = data[83];
    h[60] = data[84];
    h[61] = data[85];
    h[62] = data[86];
    h[63] = data[87];
    h[64] = data[88];
    h[65] = data[89];
    h[66] = data[90];
    h[67] = data[91];
    h[68] = data[92];
    h[69] = zero[0];
    h[70] = zero[1];
    h[71] = zero[2];
    h[72] = zero[0];
    h[73] = zero[1];
    h[74] = zero[2];
    h[75] = data[93];
    h[76] = data[94];
    h[77] = data[95];
    h[78] = zero[0];
    h[79] = zero[1];
    h[80] = zero[2];
    h[81] = data[96];
    h[82] = data[97];
    h[83] = data[98];
    h[84] = data[99];
    h[85] = data[100];
    h[86] = data[101];
    h[87] = data[102];
    h[88] = data[103];
    h[89] = data[104];
    h[90] = zero[0];
    h[91] = zero[1];
    h[92] = zero[2];
    h[93] = data[105];
    h[94] = data[106];
    h[95] = data[107];
    h[96] = zero[0];
    h[97] = zero[1];
    h[98] = zero[2];
    h[99] = zero[0];
    h[100] = zero[1];
    h[101] = zero[2];
    h[102] = data[108];
    h[103] = data[109];
    h[104] = data[110];
    h[105] = zero[0];
    h[106] = zero[1];
    h[107] = zero[2];
    h[108] = zero[0];
    h[109] = zero[1];
    h[110] = zero[2];
    h[111] = data[111];
    h[112] = data[112];
    h[113] = data[113];
    h[114] = zero[0];
    h[115] = zero[1];
    h[116] = zero[2];
    h[117] = data[114];
    h[118] = data[115];
    h[119] = data[116];
    h[120] = data[117];
    h[121] = data[118];
    h[122] = data[119];
    h[123] = zero[0];
    h[124] = zero[1];
    h[125] = zero[2];
    h[126] = data[120];
    h[127] = data[121];
    h[128] = data[122];
    h[129] = zero[0];
    h[130] = zero[1];
    h[131] = zero[2];
    h[132] = data[123];
    h[133] = data[124];
    h[134] = data[125];
}

extern "C" char* fn_1_9838C(char* self, u32 arg) {
    *(u32*)self = arg;
    fn_80007024(self + 0x1A4, fn_1_8B284, 0, 0xC, 0xC);
    fn_80007024(self + 0x360, (void (*)())fn_1_98440, 0, 0x13C, 0x10);
    fn_80007024(self + 0x18B4, fn_1_8B284, 0, 0xC, 0xC);
    memset(self + 0x10, 0, 0x350);
    memset(self + 0x360, 0, 0x13C0);
    memset(self + 0x1720, 0, 0x350);
    return self;
}

extern "C" void* fn_1_98440(char* self) {
    fn_80007024(self + 0x9C, fn_1_8B284, 0, 0xC, 0xC);
    return self;
}
#pragma opt_propagation reset
