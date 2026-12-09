// Engine unit .text 0x8001A618..0x8001A68C: size accounting helper of the
// arena allocator (1 function). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// Recovers the block header from the payload pointer (long header when the
// bit of the word before the payload is set), adds the block's 16-bit size to
// the pool counter at +0x40 and frees the block through vtable +0xE4.
// EQUIVALENT (96.6 %): the only difference is mwcc spelling the pinuse test as
// rlwinm instead of the retail extrwi (same bit, same flag).

#include "ig/ig_arena.h"

struct Block {
    igU8 _00[3];
    igU8 a : 6;
    igU8 pinuse : 1;
    igU8 b : 1;
};

extern "C" void fn_8001A618(igArenaMemoryPool* self, void* arg1, void** arg2) {
    igU8* p = (igU8*)*arg2;
    igU8* block = p - 4;
    if ((igU32)(*(p - 1) & 1) == 1)
        block = p - 12;
    igU8* q;
    if (((Block*)block)->pinuse)
        q = block - 6;
    else
        q = block - 4;
    igU32 n = *(igU16*)(q + 2);
    q -= 8;
    *(igU32*)((char*)self + 0x40) += n;
    self->vf_0E4(q);
}
