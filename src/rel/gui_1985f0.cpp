// REL unit .text 0x1985F0..0x198814: singleton accessors of the GUI layer
// (set/get/clear over three global slots, two getters for two more), a
// forwarder and the setup of one node's transform. Names are placeholders:
// only offsets, symbols and callees are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Node {
    u8 pad0[0xC];
    void* fieldC;    // 0x0C
    u8 pad10[0x18];
    void* field28;   // 0x28
};

extern "C" void fn_80058A38(void* p);
extern "C" void fn_80058A3C(void* p);
extern "C" void fn_8005A5AC(void* a, void* b);
extern "C" void fn_800A66FC(void* a);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_8011318C(void* a, void* b);

extern "C" void* lbl_1_bss_4A290;
extern "C" void* lbl_1_bss_4A298;
extern "C" void* lbl_1_bss_4A29C;
extern "C" void* lbl_1_bss_4A12C;
extern "C" void* lbl_1_bss_4A1A0;
extern "C" void* lbl_1_bss_4A1B8;
extern "C" void* lbl_80242710;
extern "C" const float lbl_1_rodata_17070;
extern "C" const float lbl_1_rodata_17074;
extern "C" const float lbl_1_rodata_17078;

extern "C" void fn_1_1985F0(void* p) {
    fn_80058A38(p);
    lbl_1_bss_4A290 = p;
}

extern "C" void fn_1_198624(void* p) {
    lbl_1_bss_4A290 = 0;
    fn_80058A3C(p);
}

extern "C" void* fn_1_198650() {
    return lbl_1_bss_4A12C;
}

extern "C" void fn_1_198660(void* p) {
    fn_80058A38(p);
    lbl_1_bss_4A298 = p;
}

extern "C" void fn_1_198694(void* p) {
    lbl_1_bss_4A298 = 0;
    fn_80058A3C(p);
}

extern "C" void fn_1_1986C0(void* p) {
    fn_80058A38(p);
    lbl_1_bss_4A29C = p;
}

extern "C" void fn_1_1986F4(void* p) {
    lbl_1_bss_4A29C = 0;
    fn_80058A3C(p);
}

extern "C" void* fn_1_198720() {
    return lbl_1_bss_4A1A0;
}

extern "C" void* fn_1_198730() {
    return lbl_1_bss_4A1B8;
}

extern "C" void fn_1_198740(void* a, void* b) {
    fn_8005A5AC(b, lbl_80242710);
}

extern "C" void fn_1_198770(Node* self) {
    float* p = (float*)((u8*)self->field28 + 0x20);
    fn_800A66FC(p);
    p[2] = lbl_1_rodata_17070;
    p[6] = lbl_1_rodata_17070;
    p[10] = lbl_1_rodata_17074;
    p[14] = lbl_1_rodata_17078;
    fn_80112E94(self->fieldC, self->field28);
}

extern "C" void fn_1_1987E8(Node* self) {
    fn_8011318C(self->fieldC, self->field28);
}
