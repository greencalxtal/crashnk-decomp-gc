//@ reference: fn_1_23C64
// word getter at +4.
extern "C" void* ${name}(void* arg0) {
    return *(void**)((char*)arg0 + 4);
}
