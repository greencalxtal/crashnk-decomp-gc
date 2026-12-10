//@ reference: fn_1_7D48C
// returns the word at +0x34 of the object
extern "C" void* ${name}(void* self) {
    return *(void**)((char*)self + 0x34);
}
