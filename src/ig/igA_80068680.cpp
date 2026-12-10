// Engine unit .text 0x80068680..0x800687B0: seek of a buffered stream object
// (1 function). A position past the limit (or a detached stream) is stored
// directly; otherwise the read/write cursors are flushed and the position is
// moved, with the failure path restoring the cursor.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Base {
    void* vt;         // 0
    igU32 refCount;   // 4
};

struct Stream : igObject {
    igU8  _08[4];
    Base* _0C;        // 0x0C reader
    Base* _10;        // 0x10 writer
    igU8  _14[4];
    igU32 _18;        // 0x18 limit
    igU8  _1C[8];
    igU32 _24;        // 0x24 attached flag
    igU32 _28;        // 0x28 position
};

extern "C" void fn_80068494(Stream* s, igU32 value);

extern "C" igResult fn_80068680(Stream* s, igU32 value) {
    igU32 tmp;
    if (value >= s->_18 || s->_24 == 0) {
        s->_28 = value;
        return lbl_802339D8;
    }
    Base* r = s->_0C;
    ((void (*)(igU32*, Base*, igS32))((void**)r->vt)[0x78 / 4])(&tmp, r, 1);
    if (value < ((igU32 (*)(Stream*))(*(void***)s)[0x64 / 4])(s)) {
        Base* r2 = s->_0C;
        ((void (*)(igU32*, Base*))((void**)r2->vt)[0x70 / 4])(&tmp, r2);
        return lbl_802339DC;
    }
    Base* w = s->_10;
    ((void (*)(igU32*, Base*, igS32))((void**)w->vt)[0x78 / 4])(&tmp, w, 1);
    fn_80068494(s, value);
    s->_28 = s->_18;
    Base* r3 = s->_0C;
    ((void (*)(igU32*, Base*))((void**)r3->vt)[0x70 / 4])(&tmp, r3);
    Base* w2 = s->_10;
    ((void (*)(igU32*, Base*))((void**)w2->vt)[0x70 / 4])(&tmp, w2);
    return lbl_802339D8;
}
