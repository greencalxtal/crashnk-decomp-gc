//@ reference: fn_1_12048
// stores the constant 1 in the byte at +0x14 (fn_1_164F8 is the other copy).
extern "C" void ${name}(char* self) {
    *(unsigned char*)(self + 0x14) = 1;
}
