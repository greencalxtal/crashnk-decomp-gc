// REL unit .text 0x215638..0x215688.
//
// MATCHING.
//
// When the flag word at +0x08 of the object at +0x10 has bit 0 set, invert two
// 4x4 matrices (fn_800A82D4(status, dst, src) with dst at +0x64 and src at
// +0x0C), then forward to fn_1_213450. Names are local placeholders: only
// offsets and call targets are verified from retail.

extern "C" void fn_800A82D4(int* status, void* dst, const void* src);
extern "C" void fn_1_213450(void* self);

extern "C" void fn_1_215638(void* self) {
    char* p = (char*)self;
    char* q = *(char**)(p + 0x10);
    if (*(unsigned int*)(q + 8) & 1) {
        int status;
        fn_800A82D4(&status, q + 0x64, q + 0x0C);
    }
    fn_1_213450(p);
}
