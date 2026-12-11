// REL unit .text 0x13B630..0x13B6EC (inside auto/tu_13b630): find a key in
// the +8 table, then push its +0x20 payload onto the six-entry +0x3C stack.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_8003D81C(void* entry, void* key);

extern "C" int fn_1_13B630(char* self, void* key) {
    if (*(int*)(self + 0x38) >= 6) {
        return 0;
    }
    int value = 0;
    for (int i = 0; i < *(int*)(self + 0x4); i++) {
        if (fn_8003D81C(*(void**)(self + 0x8 + i * 4), key) == 0) {
            value = *(int*)(self + 0x20 + i * 4);
            break;
        }
    }
    if (value == 0) {
        return 0;
    }
    int index = *(int*)(self + 0x38);
    *(int*)(self + 0x38) = index + 1;
    *(int*)(self + 0x3C + index * 4) = value;
    return 1;
}
