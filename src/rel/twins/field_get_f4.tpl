//@ reference: fn_1_240038
// returns the word at +0xF4 of the object
extern "C" void* ${name}(void* self) {
    return *(void**)((char*)self + 0xF4);
}
