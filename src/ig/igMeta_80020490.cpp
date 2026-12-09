// Engine unit .text 0x80020490..0x800204E8: ask the context's object at +0x50
// whether it is busy (1 function). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

class SomeObj : public igObject {
public:
    virtual int target(); // vtable +0x50
};

extern "C" int fn_80020490() {
    SomeObj* p = *(SomeObj**)((char*)lbl_802329D0 + 0x50);
    if (p != 0) {
        if (p->target() != 0)
            return 1;
    }
    return 0;
}
