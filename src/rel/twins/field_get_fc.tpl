//@ reference: fn_1_2409F8
// returns the word at +0xFC of the object
extern "C" void* ${name}(void* self) {
    return *(void**)((char*)self + 0xFC);
}
