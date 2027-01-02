// ig unit .text 0x801304F8-0x80130544: when the object at +0x68 is set, calls its virtual
// slot 0x78, then resets the matrix at +0x20 to the identity.
#include "ig/ig_twins.h"
#include "ig/ig_vtable_header.h"

extern "C" void fn_800A66FC(void* m);

struct VCall {
    IG_MWCC_VT_HEADER();
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void call(); // +0x78
};

extern "C" void fn_801304F8(igU8* self) {
    igU8* sub = *(igU8**)(self + 0x68);
    if (sub) {
        ((VCall*)sub)->call();
        fn_800A66FC(self + 0x20);
    }
}
