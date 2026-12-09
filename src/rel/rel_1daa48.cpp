// REL unit .text 0x1DAA48..0x1DAAA8 (VV rendering: owner teardown).
//
// Releases the owner's dynamic array, then its item at 0x08, and frees the
// object itself when the flag asks for it. Type and member names are local
// placeholders: only offsets and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed short s16;

struct Owner {
    u32 pad0;
    u32 count;      // 0x04
    void* items;    // 0x08
};

extern "C" {
void fn_1_1DAAA8(Owner* self);
void fn_1_236D24(void* p);
void fn_80006E00(void* p);

void* fn_1_1DAA48(void* self, s16 flags) {
    if (self != 0) {
        fn_1_1DAAA8((Owner*)self);
        if (((Owner*)self)->items != 0) fn_1_236D24(((Owner*)self)->items);
        if (flags > 0) fn_80006E00(self);
    }
    return self;
}
}
