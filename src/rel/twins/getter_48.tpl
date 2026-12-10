//@ reference: fn_1_120828
// word getter at +0x48.
extern "C" void* ${name}(void* arg0) {
    return *(void**)((char*)arg0 + 0x48);
}
