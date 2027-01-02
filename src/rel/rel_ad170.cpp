// REL unit .text 0xAD170..0xAD1B4 (inside auto/tu_0acfd4): release the object
// at +0 and the refcounted object at +4 through vtable slot 0xA0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" void fn_801672C8(void* object);

// vtable slot 0xA0 (8 + 4 * 38 dummies).
struct VObj {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37();
    virtual unsigned char get();
};

extern "C" unsigned char fn_1_AD170(char* self) {
    fn_801672C8(*(void**)self);
    void* object = *(void**)(self + 0x4);
    return ((VObj*)object)->get();
}
