// Engine unit .text 0x8004E1C0..0x8004E1FC: one virtual call on an engine
// singleton (1 function). The object pointer is stored at lbl_802334F8 and
// the call is the first virtual slot with argument 3.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

struct EngineSingleton {
#ifdef PORT
    /* The host C++ ABI's vptr points past two header words, mwcc's at the
     * table start: the dummies put setMode at mwcc offset 8 (retail slot 0). */
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
    virtual void* setMode(int mode);
};

extern "C" EngineSingleton* lbl_802334F8;

/* Returns the object the slot returns (the pool at +4[3]): the retail code
 * leaves it in r3 and fn_1_208 passes it straight to fn_8005DC80. */
extern "C" void* fn_8004E1C0() {
    return lbl_802334F8->setMode(3);
}
