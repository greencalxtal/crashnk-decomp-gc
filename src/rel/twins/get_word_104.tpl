//@ reference: fn_1_246E80
// returns the word at +0x104.
extern "C" void* ${name}(void* p) {
    return *(void**)((char*)p + 260);
}
