// REL unit .text 0x6F94..0x6FE4 (carved from auto/tu_006dd8).
//
// Lazy initialiser of the boot object at 0x5DC8: the first call runs the two
// setup steps, sets the flag and clears the counter at 0x5DD4. The rest of the
// original TU stays in auto/tu_006dd8.cpp.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void fn_1_7100(void* self);
void fn_1_7134(int v);

void fn_1_6F94(u8* self) {
    if (self[0x5DC8] == 0) {
        fn_1_7100(self);
        self[0x5DC8] = 1;
        *(u32*)(self + 0x5DD4) = 0;
        fn_1_7134(0);
    }
}
}
