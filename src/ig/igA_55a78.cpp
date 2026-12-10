// Engine unit .text 0x80055A78..0x80055AE4: reverses every row of a
// width-byte record in place.
#include "ig/ig_object.h"

struct PoolObj {
    igU8  _00[8];
    igU32 _08;
    igU8  _0C[8];
    igU16 _14;
};

extern "C" void fn_80055A78(void* self, igU8* data, igS32 rows) {
    PoolObj* o = (PoolObj*)self;
    igS32 width = o->_14;
    if (width == 1)
        return;
    for (igS32 i = 0; i < rows; i++) {
        for (igS32 j = 0; j < (width >> 1); j++) {
            igU8 tmp = data[i * width + j];
            data[i * width + j] = data[(i + 1) * width - 1 - j];
            data[(i + 1) * width - 1 - j] = tmp;
        }
    }
}

