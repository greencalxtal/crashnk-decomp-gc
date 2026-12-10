// Engine unit .text 0x80066D74..0x80066E3C: a stream/buffer cursor class
// (4 functions). The 64-bit base at +0x10 and the 32-bit position at +0x1C are
// summed into the aligned limit at +0x20; +0x24 is a busy flag cleared by the
// flush in fn_80066DFC.
// Reconstructed from the retail disassembly.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Stream : igObject {
    igU8  _08[4];
    igU32 _0C;      // 0x0C
    igU64 _10;      // 0x10 64-bit base
    igU8  _18[4];
    igU32 _1C;      // 0x1C
    igU32 _20;      // 0x20 aligned limit
    igU8  _24;      // 0x24 busy flag

    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();   // vtable +0x70
};

extern "C" void fn_80066D74(Stream* s) {
    if (s->_0C) {
        s->_1C = s->_0C;
        s->_20 = (igU32)(s->_1C + s->_10 - 4);
        s->_20 = s->_20 - (s->_20 & 3);
        s->_24 = 1;
    }
}

extern "C" void fn_80066DC0(Stream* s) {
    s->_1C = s->_0C;
    s->_20 = (igU32)(s->_1C + s->_10 - 4);
    s->_20 = s->_20 - (s->_20 & 3);
}

extern "C" void fn_80066DFC(Stream* s) {
    s->vf25();
    s->_24 = 0;
}
