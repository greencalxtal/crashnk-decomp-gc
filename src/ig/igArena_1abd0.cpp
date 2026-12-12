// Engine unit .text 0x8001ABD0..0x8001AE40: igArenaMemoryPool constructor
// (1 function, 0x270 bytes), mwcc slot 0x13C. It takes the 0x814-byte arena
// state from the system allocator, sets the pool defaults and gives the state
// its first 0x200-byte bin array. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igU8 lbl_80232898[];
extern char lbl_801EFED8[];
extern igU64 lbl_801E63D8;
extern igU32 lbl_801EEC38;
int fn_80064468(const char* format, ...);
void fn_800590E4(igObject* object);
#ifdef PORT
// <string.h> is part of the port prelude (size_t matches the host libc)
#else
void* memset(void*, int, unsigned long);
#endif
}

// The system allocator singleton: slot 0x10 takes a size, slot 0x14 a size
// and an alignment.
class SystemAllocatorVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0x008();
    virtual void v0x00C();
    virtual void* v0x010(igU32 size);
    virtual void* v0x014(igU32 size, igU32 align);
};
extern "C" SystemAllocatorVt* lbl_80233B78;

// The reference word: a 9-bit flag field and the 23-bit count.
struct RefWord {
    igU32 flags : 9;
    igU32 count : 23;
};

extern "C" void fn_8001ABD0(igArenaMemoryPool* pool) {
    igU8* flags = lbl_80232898;

    pool->_refCount = 0;
    ((RefWord*)&pool->_refCount)->count = 1;
    *(igU8*)&pool->_refCount = 0;

    pool->_08 = (igArenaState*)lbl_80233B78->v0x010(0x814);
    if (pool->_08 == 0 && !flags[0x9D]) {
        int r = fn_80064468(lbl_801EFED8);
        if (r != 1 && r == 2)
            flags[0x9D] = 1;
    }
    memset(pool->_08, 0, 0x814);

    pool->_14 = 0;
    pool->_18 = 0;
    pool->_20 = 0;
    pool->_28 = 0;
    pool->_30 = 0;
    pool->_38 = 0;
    pool->_3C = 0;
    pool->_40 = 0;
    pool->_88 = 0;
    pool->_48 = *(igU64*)&lbl_801E63D8;
    pool->_50 = 0;
    pool->_58 = 0;
    pool->_5C = 1;
    if (pool->_60 != 0)
        pool->_60->release();
    pool->_60 = 0;
    pool->_0C = 0;
    *(igU32*)(flags + 0x8C) += 1;
    if (pool->_10 != 0)
        pool->_10->release();
    pool->_10 = 0;
    pool->_64 = 0;
    pool->_68 = 0;
    pool->_6C = 1;
    pool->_70 = lbl_801EEC38 & ~0x8;
    pool->_74 = 0;

    if (pool->_08->_7E4 == 0) {
        pool->_08->_7E4 = (igU32)lbl_80233B78->v0x014(0x200, 4);
        if (pool->_08->_7E4 == 0 && !flags[0x9E]) {
            int r = fn_80064468(lbl_801EFED8);
            if (r != 1 && r == 2)
                flags[0x9E] = 1;
        }
        pool->_08->_7E8 = 0x200;
        pool->_08->_7EC = 0;
        pool->_08->_7F0 = 0;
        pool->_08->_80C = 0xFFFFFFFF;
        pool->_08->_810 = 0;
    }
}
