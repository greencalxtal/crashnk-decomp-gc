//@ reference: fn_1_89594
// returns the float at +0x18.
extern "C" float ${name}(void* p) {
    return *(float*)((char*)p + 24);
}
