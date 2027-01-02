// ig unit .text 0x8004F7CC-0x8004F844: when p is set, calls the 0xE4 slot of the engine pool (lbl_802329D0->_30)
// with the word stored at p, and releases p through fn_8004F95C when flags is positive. Returns p.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

struct PoolVt {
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
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void call(void* word);
};

extern "C" void fn_8004F95C(void* p);

extern "C" void* fn_8004F7CC(void* p, igS16 flags) {
    if (p) {
        void* word = *(void**)p;
        if (word) {
            void* pool = lbl_802329D0->_30;
            ((PoolVt*)pool)->call(word);
        }
        if (flags > 0) {
            fn_8004F95C(p);
        }
    }
    return p;
}
