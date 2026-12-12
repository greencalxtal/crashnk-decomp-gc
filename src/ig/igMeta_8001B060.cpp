// Engine unit .text 0x8001B060..0x8001B128: accept callback of the engine
// memory pool: given a block pointer, it finds the owning pool slot and
// accepts when that slot is this pool entry (1 function).
#include "ig/ig_object.h"

extern "C" igU32 fn_8004E544(igU32 id);

struct PoolEntry {
    igU8 _00[0x70];
    igU32 _70;      // +0x70: bit 0 = blocks carry the 0xAAAAAAAF marker
};

extern "C" igU32 fn_8001B060(PoolEntry* self, void* block) {
    if (block == 0)
        return 0;
    if (self->_70 & 1) {
        igU32 marker = *(igU32*)((char*)block - 4);
        if ((igU32)(marker + 0x55560000u) != 0xAAAF)
            return 0;
        block = (char*)block - *(igU32*)((char*)block - 8);
    }
    char* p = (char*)block - 4;
    if (*(igU8*)((char*)block - 1) & 1)
        p = (char*)block - 12;
    if (p == 0)
        return 0;
    igU8 b3 = *(igU8*)(p + 3);
    igU32 id;
    if ((b3 & 1) == 0) {
        id = (b3 >> 2) & 0x1F;
    } else {
        igU32 w = *(igU32*)(p + 8);
        id = (((b3 >> 3) & 0x1F) + ((w >> 3) & 0xFFF)) << 1;
    }
    return fn_8004E544(id) == (igU32)self;
}
