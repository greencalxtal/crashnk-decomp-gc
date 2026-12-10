// Engine unit .text 0x80065510..0x80065520: reports whether a byte field is
// zero, from the count of leading zeros (fn_80065510).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" int __cntlzw(unsigned int value);

extern "C" unsigned int fn_80065510(void* self, char* other) {
    unsigned char value = *(unsigned char*)(other + 0x2C);
    return (unsigned int)__cntlzw(value) >> 5;
}
