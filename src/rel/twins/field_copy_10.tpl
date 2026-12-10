//@ reference: fn_1_1B804
// copies the word at +0x10 of the source object into the destination object
extern "C" void ${name}(void** dst, void* src) {
    *dst = *(void**)((char*)src + 0x10);
}
