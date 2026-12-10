//@ reference: fn_1_B9F48
// stores the argument at +0xB0.
extern "C" void ${name}(void* p, void* v) {
    *(void**)((char*)p + 176) = v;
}
