//@ reference: fn_1_1047C
// returns the object pointer plus 0x20.
extern "C" void* ${name}(void* arg0) {
    return (char*)arg0 + 0x20;
}
