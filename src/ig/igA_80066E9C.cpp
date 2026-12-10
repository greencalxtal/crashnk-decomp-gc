// Engine unit .text 0x80066E9C..0x80066ED8: open of the stream class of
// igA_80066D74.cpp (1 function). Returns success and stores the buffer
// parameters when the stream is idle, failure otherwise.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code (same class as
// igA_80066D74.cpp).
struct Stream : igObject {
    igU8  _08[4];
    igU32 _0C;      // 0x0C
    igU32 _10;      // 0x10
    igU32 _14;      // 0x14
    igU8  _18[4];
    igU32 _1C;      // 0x1C
    igU32 _20;      // 0x20
    igU8  _24;      // 0x24 busy flag
    igU8  _25;      // 0x25
};

extern "C" igResult fn_80066E9C(Stream* s, igS32 a, igS32 b, igS32 c, igS32 d,
                               igS8 e) {
    if (!s->_24) {
        s->_0C = a;
        s->_14 = d;
        s->_10 = c;
        s->_25 = e;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
