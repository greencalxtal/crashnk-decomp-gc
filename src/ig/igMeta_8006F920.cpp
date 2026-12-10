// Engine unit .text 0x8006F920..0x8006FA48: singleton accessors of the
// memory-pool object at lbl_80233B78: lazy create, lazy destroy, size query
// through vtable +0x38 and an allocation through vtable +0x24.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80233B78;
void fn_8003DA40();
void fn_8003DA98();
}

class Pool {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v07();
    virtual igS32 alloc(igS32 size);
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual igS32 getSize();
};

extern "C" void fn_8006F920() {
    if (lbl_80233B78 == 0)
        fn_8003DA40();
}

extern "C" void fn_8006F950() {
    if (lbl_80233B78 != 0)
        fn_8003DA98();
}

extern "C" igS32 fn_8006F980() {
    if (lbl_80233B78 == 0)
        fn_8003DA40();
    if (lbl_80233B78 != 0)
        return ((Pool*)lbl_80233B78)->getSize();
    return 0x1000;
}

extern "C" igS32 fn_8006F9DC(igS32 arg) {
    if (lbl_80233B78 == 0)
        fn_8003DA40();
    if (lbl_80233B78 != 0)
        return ((Pool*)lbl_80233B78)->alloc(arg);
    return -1;
}
