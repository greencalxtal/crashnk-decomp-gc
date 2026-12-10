// Engine unit .text 0x8004E1C0..0x8004E1FC: one virtual call on an engine
// singleton (1 function). The object pointer is stored at lbl_802334F8 and
// the call is the first virtual slot with argument 3.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

struct EngineSingleton {
    virtual void setMode(int mode);
};

extern "C" EngineSingleton* lbl_802334F8;

extern "C" void fn_8004E1C0() {
    lbl_802334F8->setMode(3);
}
