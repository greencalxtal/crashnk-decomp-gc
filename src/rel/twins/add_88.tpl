//@ reference: fn_1_83628
// returns the object pointer plus 0x88.
extern "C" void* ${name}(void* arg0) {
    return (char*)arg0 + 0x88;
}
