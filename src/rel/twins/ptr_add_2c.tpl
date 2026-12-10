//@ reference: fn_1_12FF6C
// returns the object address + 0x2C
extern "C" void* ${name}(void* self) {
    return (char*)self + 0x2C;
}
