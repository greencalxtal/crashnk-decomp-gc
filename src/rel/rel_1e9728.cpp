// REL unit .text 0x1E9728..0x1E974C: stores the holder's object at +0x30 in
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

struct Holder30 {
    char pad00[0x30];
    RefCounted* object;             // 0x30
};

extern "C" void fn_1_1E9728(RefCounted** out, Holder30* holder) {
    *out = holder->object;
    if (*out != 0) {
        (*out)->count++;
    }
}
