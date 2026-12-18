// REL unit .text 0x7D86C..0x7DA04 (was auto/tu_07d86c): three functions that
// read the state object's +0x38 / +0x3C words and its +0x40 flag byte, plus the
// global state pointer at lbl_1_bss_27C0 (its +0x54 word selects which of the
// two helpers 7E75C / 7E988 runs).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
// Global state pointer (retail loads the pointer value from this symbol).
extern char* lbl_1_bss_27C0;

// Callees. fn_1_7DC84 receives the caller's r3..r6 unchanged; its own
// signature is not known yet, so the call only passes them through.
void fn_1_4ABF0(void* p);
void fn_1_7DC84(void* self, int mode, int* out1, int* out2);
void fn_1_7E75C(void* self);
void fn_1_7E988(void* self);
}

// Mode 0 calls fn_1_7DC84 and returns 1; any other mode returns 0.
// Both paths store self+0x3C to *out1 and (self+0x38) << 5 to *out2.
extern "C" int fn_1_7D86C(char* self, int mode, int* out1, int* out2) {
    int ret = 0;
    switch (mode) {
    case 0:
        fn_1_7DC84(self, mode, out1, out2);
        ret = 1;
        break;
    case 1:
        ret = 0;
        break;
    }
    int a = *(int*)(self + 0x3C);
    int b = *(int*)(self + 0x38);
    *out1 = a;
    *out2 = b << 5;
    return ret;
}

// Same as fn_1_7D86C without the call: returns (mode == 0).
extern "C" int fn_1_7D8E8(char* self, int mode, int* out1, int* out2) {
    int ret = 0;
    switch (mode) {
    case 0:
        ret = 1;
        break;
    case 1:
        ret = 0;
        break;
    }
    int a = *(int*)(self + 0x3C);
    int b = *(int*)(self + 0x38);
    *out1 = a;
    *out2 = b << 5;
    return ret;
}

// One-shot teardown. Does nothing once the +0x40 flag byte is set. The
// global's +0x54 word picks two flags: 4 -> both follow (self+0x3C != 0),
// 6 -> only the first, anything else -> none. Then the object at +0x3C is
// released (the value is re-read after the helpers) and the flag is set.
extern "C" void fn_1_7D92C(char* self) {
    if (*(unsigned char*)(self + 0x40) != 0)
        return;

    int state = *(int*)(lbl_1_bss_27C0 + 0x54);
    int first;
    int second;
    switch (state) {
    case 4:
        first = (*(int*)(self + 0x3C) != 0);
        second = first;
        break;
    case 6:
        first = 1;
        second = 0;
        break;
    case 5:
    default:
        first = 0;
        second = 0;
        break;
    }

    if ((first & 0xFF) != 0)
        fn_1_7E75C(self);
    if ((second & 0xFF) != 0)
        fn_1_7E988(self);

    if (*(void**)(self + 0x3C) != 0) {
        fn_1_4ABF0(*(void**)(self + 0x3C));
        *(int*)(self + 0x3C) = 0;
    }
    *(unsigned char*)(self + 0x40) = 1;
}
