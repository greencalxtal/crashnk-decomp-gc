// REL unit .text 0x105C0..0x105E4: stores the holder's object at +0x10 in
// the output slot and bumps its count when non-null (the fn_1_1A650C shape
// with another holder offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefCounted {
    u32 pad00;                      // 0x00
    u32 count;                      // 0x04
};

struct Holder10 {
    char pad00[0x10];
    RefCounted* object;             // 0x10
};

extern "C" void fn_1_105C0(RefCounted** out, Holder10* holder) {
    *out = holder->object;
    if (*out != 0) {
        (*out)->count++;
    }
}
