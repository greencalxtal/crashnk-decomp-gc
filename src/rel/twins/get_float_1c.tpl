//@ reference: fn_1_855EC
// returns the float at +0x1C.
extern "C" float ${name}(void* p) {
    return *(float*)((char*)p + 0x1C);
}
