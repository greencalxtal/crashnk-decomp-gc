//@ reference: fn_1_11F594
// returns the object address + 0x28
extern "C" void* ${name}(void* self) {
    return (char*)self + 0x28;
}
