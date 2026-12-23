// REL unit .text 0x287EC4..0x288068 (carved from auto/tu_287ec4): constructor
// of a Havok object with three sub-vectors (+0x38, +0x44, +0x50) and a
// two-entry table at +0x40 filled from ceil() of a constant.
// Class names are placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_364FC[];
extern char lbl_1_rodata_1AD48[];
extern char lbl_1_rodata_1AD50[];

double ceil(double x);
void fn_1_2349E8(char* self);
void fn_1_288DF0(char* vec, unsigned int n);
void fn_1_288E64(char* vec, unsigned int n);

char* fn_1_287EC4(char* self, int arg);
}

struct Ent8 {
    int key;
    float val;
};

char* fn_1_287EC4(char* self, int arg) {
    fn_1_2349E8(self);
    // Dead stores of the retail ctor (+0x14 = 3CF0, 3655C) are dropped: the
    // final value at +0x14 is the 364FC+0x1C one.
    *(void**)self = lbl_1_data_364FC;
    *(char**)(self + 0x14) = lbl_1_data_364FC + 0x1C;
    *(int*)(self + 0x1C) = arg;
    for (int off = 0x20; off <= 0x5C; off += 4)
        *(int*)(self + off) = 0;
    *(int*)(self + 0x74) = 0;
    *(int*)(self + 0x78) = 0;
    *(int*)(self + 0x7C) = 0;
    fn_1_288DF0(self + 0x38, 2);
    fn_1_288E64(self + 0x44, 2);
    fn_1_288E64(self + 0x50, 2);

    float full = *(float*)lbl_1_rodata_1AD48;
    for (int i = 0; i < 2; i++) {
        float c = (float)ceil(*(double*)lbl_1_rodata_1AD50);
        Ent8* e = (Ent8*)(*(char**)(self + 0x40) + i * 8);
        e->key = (int)c;
        e->val = full - c;
    }

    float c = (float)ceil(*(double*)lbl_1_rodata_1AD50);
    *(int*)(self + 0x5C) = (int)c;
    *(float*)(self + 0x60) = full - c;
    *(int*)(self + 0x64) = 1;
    *(int*)(self + 0x68) = 0;
    *(unsigned char*)(self + 0x6C) = 0;
    return self;
}
