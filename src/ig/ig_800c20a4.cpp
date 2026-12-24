// ig unit .text 0x800C20A4-0x800C2178
#include "ig/ig_object.h"

extern "C" void fn_800E43A8(void* self, igS32 arg);

struct Ctx800C20A4 {
    void* vt;            /* 0x00 */
    igU8  _04[0x14 - 0x04];
    void* _14;           /* sub-object with a vtable */
    igU8  _18;
    igU8  _19[3];
    igS32 _1C;
    igS32 _20;
    igS32 _24;
    igS32 _28;
};

typedef void (*Slot74Fn)(void* self, igS32 a, igS32 b, igS32 c, igS32 d);
typedef void (*Slot2D8Fn)(void* self, igS32* a, igS32* b, igS32* c, igS32* d);

/* Stores the flag, forwards it to the sub-object, then calls vtable slot 0x74
 * of self with the four stored values (flag set) or with four values the
 * sub-object's slot 0x2D8 fills in (flag clear). */
extern "C" void fn_800C20A4(Ctx800C20A4* self, igS32 flag) {
    self->_18 = (igU8)flag;
    fn_800E43A8(self->_14, flag);
    if ((igU8)flag) {
        ((Slot74Fn)(*(void***)self)[0x74 / 4])(self, self->_1C, self->_20, self->_24, self->_28);
    } else {
        igS32 a = 0;
        igS32 b = 0;
        igS32 c = 0x280;
        igS32 d = 0x1E0;
        ((Slot2D8Fn)(*(void***)self->_14)[0x2D8 / 4])(self->_14, &a, &b, &c, &d);
        ((Slot74Fn)(*(void***)self)[0x74 / 4])(self, a, b, c, d);
    }
}
