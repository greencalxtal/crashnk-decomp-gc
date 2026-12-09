// Engine unit .text 0x8001FB28..0x8001FB90: dispatch a size to the owner
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// vtable +0x64 returns a size; -1 means "unknown", then vtable +0x5C gets the
// requested value. The switch is what makes mwcc emit the else branch.

#include "ig/ig_object.h"

class SomeObj : public igObject {
public:
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21(int); // 0x5C
    virtual void v22();
    virtual int v23();     // 0x64
};

extern "C" void fn_8001FB28(SomeObj* self, int arg) {
    switch (self->v23()) {
    case -1:
        self->v21(arg);
        break;
    }
}
