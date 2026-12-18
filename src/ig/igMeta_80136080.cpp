// Engine unit .text 0x80136080..0x8013614C: dispatch one object through
// the handler held by the first argument (retail fn_80136080, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the same 51 instructions,
// but GC/2.7 schedules the two argument saves (`mr r29,r3` / `mr r30,r4`)
// before the flag load where retail loads the flag first; no source shape
// tried (flag/handler/table locals, aliases, member form, other opt levels
// and compiler versions) changed that entry schedule.
//
// Layout traced from the retail disassembly (names are local placeholders):
//   self+0x08  byte flag gating the custom handler
//   self+0x0C  handler function pointer, called (self, obj); its result
//              0 falls through to the table dispatch, 2 continues below,
//              anything else returns 0
//   obj+0x18   index into the handler table for the fallback dispatch
//   self+0x1C  holder whose +0x10 word is the handler function-pointer array
// When the handler returns 2, the object's meta (virtual slot +0x4C) is
// compared against the global meta pointer lbl_80240A60: a match also
// falls through to the table dispatch, otherwise fn_801362B8(self, obj)
// decides (2 -> 2, anything else -> 0).

#include "ig/ig_object.h"

struct Obj;
struct Self;
struct HandlerTable;

struct Self {
    igU8 _00[8];
    igU8 _08;                               // +0x08
    igU8 _09[3];
    igS32 (*_0C)(Self* self, Obj* obj);     // +0x0C
    igU8 _10[0x1C - 0x10];
    HandlerTable* _1C;                      // +0x1C
};

struct HandlerTable {
    igU8 _00[0x10];
    igS32 (**_10)(Self* self, Obj* obj);    // +0x10
};

struct Obj : igObject {
    igU8 _08[0x18 - 8];
    igS32 _18;                              // +0x18
};

extern "C" igMetaObject* lbl_80240A60;
extern "C" igS32 fn_801362B8(Self* self, Obj* obj);

extern "C" igS32 fn_80136080(Self* self, Obj* obj) {
    if (self->_08 != 0) {
        igS32 rc = self->_0C(self, obj);
        if (rc != 0) {
            if (rc == 2) {
                igMetaObject* meta = lbl_80240A60;
                if (obj->getMeta() != meta) {
                    igS32 r = fn_801362B8(self, obj);
                    igS32 result = 0;
                    if (r == 2)
                        result = 2;
                    return result;
                }
            } else {
                return 0;
            }
        }
    }
    return self->_1C->_10[obj->_18](self, obj);
}
