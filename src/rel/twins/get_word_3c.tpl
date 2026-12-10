//@ reference: fn_1_122CD0
// returns the word at +0x3C.
extern "C" void* ${name}(void* p) {
    return *(void**)((char*)p + 60);
}
