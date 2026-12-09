// REL unit .text 0x1ABA68..0x1ABA7C (VV: list element getter).
//
// Type and member names are local placeholders: only offsets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Inner {
    u8 pad0[0x10];
    void** items;   // 0x10
};

struct Outer {
    u8 pad0[0x30];
    Inner* unk30;   // 0x30
};

extern "C" {
void* fn_1_1ABA68(Outer* o, s32 i) {
    return o->unk30->items[i];
}
}
