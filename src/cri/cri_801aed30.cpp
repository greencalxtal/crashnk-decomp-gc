// CRI SFX object field accessors and the tagged lookup (.text 0x801AED30..0x801AEE24).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
extern "C" {
void* fn_801AB114(const void* in, const char* name, const char* name2, void* out);
void fn_801AF93C(char* p, int a, int b);
extern const char lbl_801EB5D8[];
extern const char lbl_801EB5E0[];

void fn_801AED30(char* p, int v) {
    *(int*)(p + 0x30) = v;
}

// Two outputs from +0x14/+0x18, zeroed unless the state at +0x10 is 1.
void fn_801AED38(char* p, int* out1, int* out2) {
    if (*(int*)(p + 0x10) == 1) {
        *out1 = *(int*)(p + 0x14);
        *out2 = *(int*)(p + 0x18);
    } else {
        *out1 = 0;
        *out2 = 0;
    }
}

// Store a/b, look up the tag pair, then set the object's state to 1.
void fn_801AED68(char* p, int a, int b) {
    char* obj = *(char**)(p + 0x20);
    *(int*)(p + 0x14) = a;
    *(int*)(p + 0x18) = b;
    int in[2] = {a, b};
    int out[2];
    if (fn_801AB114(in, lbl_801EB5D8, lbl_801EB5E0, out) != 0) {
        fn_801AF93C(obj, out[0], out[1]);
    } else {
        fn_801AF93C(obj, 0, 0);
    }
    *(int*)(p + 0x10) = 1;
}

void fn_801AEE04(char* p, int* out1, int* out2) {
    *out1 = *(int*)(p + 0x8);
    *out2 = *(int*)(p + 0xC);
}

void fn_801AEE18(char* p, int a, int b) {
    *(int*)(p + 0x8) = a;
    *(int*)(p + 0xC) = b;
}

}
