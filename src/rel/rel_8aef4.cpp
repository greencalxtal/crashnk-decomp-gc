// REL unit .text 0x8AEF4..0x8AF68 (from tu_08aef4), fn_1_8AEF4, 116 bytes.
//
// fn_1_8AEF4(a, b, c, d): allocates a 0x570-byte object through fn_1_236D64
// (align 0x11), stores the size at +4 before the null test (as retail does),
// and when the allocation succeeded returns fn_1_8AFA0(obj, a, b, c, d).
// Otherwise it returns the null object pointer.
//
// Equivalent, not byte-matching: retail keeps the object in r3 for the store
// and the fn_1_8AFA0 call, and the return value in r4 (joined by `mr r3,r4`
// at the exit). GC/2.7 keeps the return value in r0 and emits one extra copy
// (`mr r0,r4` after the store, `mr r0,r3` after the call). The same reordering
// of the store and the test was tried with void*/u32* objects and a separate
// size local; none removed the copy. See docs/EQUIVALENT.md.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
#include "rel/twins.h"

extern "C" {
void* fn_1_236D64(u32 size, u32 align);
void* fn_1_8AFA0(void* obj, u32 a, u32 b, u32 c, u32 d);
}

extern "C" void* fn_1_8AEF4(u32 a, u32 b, u32 c, u32 d) {
    void* obj = fn_1_236D64(0x570, 0x11);
    void* ret = obj;
    ((u32*)obj)[1] = 0x570;
    if (ret != 0) {
        ret = fn_1_8AFA0(obj, a, b, c, d);
    }
    return ret;
}
