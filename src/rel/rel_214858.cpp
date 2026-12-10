// REL unit .text 0x214858..0x214888: compares the strings at +8 of the
// objects reached from both arguments.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct S8 {
    char pad0[8];
    char* str;
};

struct Wrap {
    S8* f0;
};

extern "C" int strcmp(const char* a, const char* b);

extern "C" int fn_1_214858(const Wrap* a, const Wrap* b) {
    return strcmp(a->f0->str, b->f0->str);
}
