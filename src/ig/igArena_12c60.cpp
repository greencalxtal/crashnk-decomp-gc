// Engine unit .text 0x80012C60..0x80012EB4: keeps the arena's list of address
// ranges obtained from the system (1 function). `size` > 0 adds a range or
// grows the last one, `size` < 0 shrinks or removes one. Retail name unknown;
// it keeps its fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same control flow, register allocation differs.

#include "ig/ig_arena_chunk.h"
#include "ig/ig_vtable.h"

extern "C" igU8 lbl_80232907;
extern "C" igU8 lbl_80232908;
extern "C" char lbl_801EF4D4[];
extern "C" char lbl_801EF504[];
extern "C" void* memcpy(void* dst, const void* src, unsigned long size);

class SystemAllocator {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* reallocate(void* memory, igU32 size); /* +0x18 */
};
extern "C" SystemAllocator* lbl_80233B78;

/* The list holds [start, end) address pairs. */
#define LIST(m) ARENA_FIELD(m, igU32*, 0x7E4)
#define CAPACITY(m) ARENA_FIELD(m, igS32, 0x7E8)
#define COUNT(m) ARENA_FIELD(m, igS32, 0x7EC)
#define PEAK_RANGES(m) ARENA_FIELD(m, igS32, 0x7F0)

extern "C" void fn_80012C60(igArenaMemoryPool* pool, igU32 address, igS32 size) {
    igArenaState* m = pool->_08;
    igU32 end = size < 0 ? address : address + size;
    igU8 found = 0;

    for (int i = COUNT(m) - 2; i >= 0; i -= 2) {
        igU32* range = LIST(m) + i;
        if (address >= range[0] && address <= range[1]) {
            if (found) {
                if (pool->_6C >= 2 && !lbl_80232907)
                    ARENA_REPORT(lbl_80232907, lbl_801EF4D4);
                return;
            }
            if (size < 0 && range[0] == end) {
                if (i + 2 < COUNT(m))
                    memcpy(range, LIST(m) + (i + 2), (COUNT(m) - (i + 2)) * 4);
                COUNT(m) -= 2;
            } else if (size < 0 || end > range[1]) {
                range[1] = end;
            }
            found = 1;
            if (pool->_68 < 2)
                break;
        }
        if (size > 0)
            break;
    }

    if (found || size < 0)
        return;

    if (COUNT(m) >= CAPACITY(m)) {
        igS32 capacity = CAPACITY(m) + 2;
        if (capacity == 0)
            capacity = 512;
        void* list = lbl_80233B78->reallocate(LIST(m), capacity * 4);
        if (list) {
            LIST(m) = (igU32*)list;
            CAPACITY(m) = capacity;
        } else {
            if (pool->_6C >= 1 && !lbl_80232908)
                ARENA_REPORT(lbl_80232908, lbl_801EF504);
            return;
        }
    }
    LIST(m)[COUNT(m)] = address;
    LIST(m)[COUNT(m) + 1] = address + size;
    COUNT(m) += 2;
    if (COUNT(m) / 2 > PEAK_RANGES(m))
        PEAK_RANGES(m) = COUNT(m) / 2;
}
