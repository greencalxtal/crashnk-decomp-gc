// REL unit .text 0x214888..0x2148B4: compares the string at +0x8 of the
// object reached from the first argument with the pointer in the second.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinStr8 {
    char pad[8];            // 0x00
    char* str;              // 0x08
};

struct TwinWrap {
    TwinStr8* f0;           // 0x00
};

struct TwinChars {
    char* f0;               // 0x00
};

extern "C" int strcmp(const char* a, const char* b);

extern "C" int fn_1_214888(const TwinWrap* b, const TwinChars* c) {
    return strcmp(b->f0->str, c->f0);
}
