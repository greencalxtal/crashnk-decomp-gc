// ig unit .text 0x800C2178-0x800C21D8
#include "ig/ig_object.h"

extern "C" void fn_800E45E8(void* self, igS32 a, igS32 b, igS32 c, igS32 d);

struct Ctx800C2178 {
    igU8  _00[0x14];
    void* _14;
    igU8  _18;
    igU8  _19[3];
    igS32 _1C;
    igS32 _20;
    igS32 _24;
    igS32 _28;
};

extern "C" igU8 fn_800C2178(Ctx800C2178* self) {
    return self->_18;
}

extern "C" void fn_800C2180(Ctx800C2178* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    self->_1C = a;
    self->_20 = b;
    self->_24 = c;
    self->_28 = d;
    fn_800E45E8(self->_14, a, b, c, d);
}

extern "C" void fn_800C21B4(Ctx800C2178* self, igS32* a, igS32* b, igS32* c, igS32* d) {
    *a = self->_1C;
    *b = self->_20;
    *c = self->_24;
    *d = self->_28;
}
