// REL unit .text 0x138D64..0x138E14 (inside auto/tu_138d64): two wrappers
// around virtual calls.
//
// fn_1_138D64 calls vtable +0x70 on the object at self+4 with a stack result
// buffer. fn_1_138D9C fetches the global object lbl_80233C80, asks it for
// something through vtable +0x50, then calls vtable +0x58 on the result with
// 1000000 * argument as a 64-bit value (high word, low word).
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_138d64.s; every call's
// arguments were traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_80233C80;

void fn_1_138D64(char* self);
void fn_1_138D9C(unsigned int arg);
}

void fn_1_138D64(char* self) {
    int result[2];
    void* obj = *(void**)(self + 4);
    ((void (*)(void*, void*))(*(void***)obj)[0x1C])(result, obj);
}

void fn_1_138D9C(unsigned int arg) {
    int result[2];
    void* obj = *(void**)lbl_80233C80;
    void* inner = ((void* (*)(void*))(*(void***)obj)[0x14])(obj);
    unsigned long long value = 1000000ULL * arg;
    ((void (*)(void*, void*, unsigned int, unsigned int))
     (*(void***)inner)[0x16])(result, inner,
                             (unsigned int)(value >> 32),
                             (unsigned int)value);
}
