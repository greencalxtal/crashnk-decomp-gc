// ig unit .text 0x800F0ACC-0x800F0AE0
#include "ig/ig_object.h"

struct Obj800F0ACC {
    igU8 _00[0xC];
    igU32 _0C;
};

extern "C" igU8 fn_800F0ACC(Obj800F0ACC* obj) {
    return obj->_0C != 0;
}
