// REL unit .text 0x20764..0x207E4 (inside auto/tu_206f0): initialise the four
// 0x170-byte sub-objects at +0x168 and register the first four.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_219F4(char* obj, int index);
void fn_1_20878(char* self, char* obj);
void fn_1_208F0(char* self, int index, char* obj);

void fn_1_20764(char* self);
}

void fn_1_20764(char* self) {
    int off = 0;
    for (int i = 0; i < 4; i++) {
        char* obj = self + off + 0x168;
        fn_1_219F4(obj, i);
        fn_1_20878(self, obj);
        if (i < 4)
            fn_1_208F0(self, i, obj);
        off += 0x170;
    }
}
