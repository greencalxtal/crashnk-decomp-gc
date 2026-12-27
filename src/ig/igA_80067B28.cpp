// Engine unit .text 0x80067B28..0x80067B6C: forwards a buffer window to the
// engine draw/list helper (1 function). The window is the class's used length
// at +0x0C and the remaining space up to its limit at +0x1C.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
void fn_8004B458(igU32 unit, igU32 perLine, igU32 digits, const igU8* start,
                 igU64 length, const char* path);

// Unknown class; layout read from the retail code.
struct Buf : igObject {
    igU8  _08[4];
    igU32 _0C;      // 0x0C used length
    igU8  _10[0xC];
    igU32 _1C;      // 0x1C limit
};
}

extern "C" void fn_80067B28(Buf* buf, igS32 a, igS32 b, igS32 c, igS32 d) {
    fn_8004B458(a, b, c, (const igU8*)buf->_0C, (igU64)(buf->_1C - buf->_0C),
                (const char*)d);
}
