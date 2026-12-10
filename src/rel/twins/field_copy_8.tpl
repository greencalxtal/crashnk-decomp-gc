//@ reference: fn_1_E340
// copies the word at +8 of the source object into the destination object
extern "C" void ${name}(void** dst, void* src) {
    *dst = *(void**)((char*)src + 8);
}
