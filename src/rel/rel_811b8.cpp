// REL unit .text 0x811B8..0x811DC: passes the pointer at +0x30 to
// fn_1_8AAF8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinObj30 {
    char pad[0x30];     // 0x00
    void* p;            // 0x30
};

extern "C" int fn_1_8AAF8(void* p);

extern "C" int fn_1_811B8(const TwinObj30* s) {
    return fn_1_8AAF8(s->p);
}
