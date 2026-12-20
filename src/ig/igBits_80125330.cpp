// Engine unit .text 0x80125330..0x8012535C: four byte-field accessors at
// +0x21 / +0x22 of an engine object (fn_80125330..fn_8012534C).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" int __cntlzw(unsigned int value);

extern "C" void fn_80125330(void* self, unsigned char value) {
    *(unsigned char*)((char*)self + 0x22) = value;
}

extern "C" unsigned char fn_80125338(void* self) {
    return *(unsigned char*)((char*)self + 0x22);
}

extern "C" void fn_80125340(void* self) {
    *(unsigned char*)((char*)self + 0x21) = 0;
}

// True when the byte at +0x21 is zero (cntlzw >> 5).
extern "C" unsigned int fn_8012534C(void* self) {
    unsigned char value = *(unsigned char*)((char*)self + 0x21);
    return (unsigned int)__cntlzw(value) >> 5;
}
