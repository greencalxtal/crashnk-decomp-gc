// Engine unit .text 0x8001B618..0x8001C204: the allocator core of
// igArenaMemoryPool (vtable +0x160): allocate, reallocate or, for a size of
// -1, free (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// With the debug prefix on (_70 bit 0) a block carries the prefix size and
// 0xAAAAAAAF before the payload and 0xBBBBBBBF in its last word.

#include "ig/ig_arena.h"
#ifndef PORT // the port prelude already declares memcpy/memset
#include "string.h"
#endif

#define IG_ARENA_TAIL_SENTINEL 0xBBBBBBBFu

class SystemAllocator {
public:
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void free(void* block); // +0x20
};

extern "C" {
extern SystemAllocator* lbl_80233B78;
extern char lbl_801EEB98[]; // the engine's string block
extern igU8 lbl_80232898[]; // "report silenced" flags, one byte per report
int fn_800643C8(const char* format, ...);
void fn_80019BE4(igArenaMemoryPool* pool); // lock
void fn_80019C24(igArenaMemoryPool* pool); // unlock
void* fn_80019C60(igArenaMemoryPool* pool, void* value); // unlock, return value
void fn_80016540(igArenaMemoryPool* pool, void* memory); // arena free
void* fn_80017570(igArenaMemoryPool* pool, void* memory, igU32 request);
void* fn_80018974(igArenaMemoryPool* pool, igU32 alignment, igU32 request);
void* fn_80014F24(igArenaMemoryPool* pool, igU32 request);
}

static inline igArenaBlock* getBlock(void* ptr) {
    igArenaBlock* block = (igArenaBlock*)((char*)ptr - 4);
    if (block->bit == 1)
        block = (igArenaBlock*)((char*)ptr - 12);
    return block;
}

static inline igU32 getBlockSize(igArenaBlock* block) {
    if (block->bit == 0)
        return block->size;
    return block->size + (block->extra << 20);
}

static inline int isExternal(igArenaBlock* block) {
    return block->bit == 1 ? block->external : 0;
}

static inline igU32 getTotalSize(igArenaBlock* block) {
    return ((getBlockSize(block) + 3) & ~3) + (((block->pad4 & 7) + 1) << 2);
}

static inline igU32* getTail(igArenaBlock* block) {
    return (igU32*)((char*)block + getTotalSize(block) - 4);
}

// `result` 2 silences the report; `silenced` is its flag byte.
#define ARENA_REPORT(silenced, args)                 \
    if (lbl_80232898[silenced] == 0) {               \
        int result = fn_800643C8 args;               \
        if (result != 1 && result == 2)              \
            lbl_80232898[silenced] = 1;              \
    }

extern "C" void* fn_8001B618(igArenaMemoryPool* self, void* ptr, int size,
                             igU16 alignment) {
    int oldSize = 0;
    int oldTotal = 0;
    int newPrefix = 0;
    int overhead = 0;
    int oldOverhead = 0;
    int oldPrefix = 0;
    igArenaBlock* block = 0;
    char* strings = lbl_801EEB98;
    void* result;

    fn_80019BE4(self);
    if (self->_5C > alignment)
        alignment = self->_5C;
    if (alignment < 8)
        alignment = 8;
    if (self->_70 & 1) {
        newPrefix = alignment;
        overhead = newPrefix + 4;
        oldPrefix = newPrefix;
        oldOverhead = overhead;
    }

    for (;;) {
        if (size == -1) {
            if (ptr == 0) {
                fn_80019C24(self);
                return 0;
            }
            if (overhead != 0) {
                if (*(igU32*)((char*)ptr - 4) == IG_ARENA_HEAD_SENTINEL) {
                    igU32 stored = *(igU32*)((char*)ptr - 8);
                    ptr = (char*)ptr - stored;
                    oldOverhead = stored + 4;
                    block = getBlock(ptr);
                    if (*getTail(block) != IG_ARENA_TAIL_SENTINEL && self->_6C >= 1) {
                        ARENA_REPORT(0xA4, (strings + 0x14F8, (char*)ptr + 8,
                                            IG_ARENA_TAIL_SENTINEL, *getTail(block)));
                    }
                } else if (self->_6C >= 1) {
                    ARENA_REPORT(0xA5, (strings + 0x1554, ptr, IG_ARENA_HEAD_SENTINEL,
                                        *(igU32*)((char*)ptr - 4)));
                }
            } else {
                block = getBlock(ptr);
            }
            if (block != 0) {
                int payload = getBlockSize(block) - oldOverhead;
                int total = getTotalSize(block);
                if (self->_70 & 2)
                    memset(ptr, 0xFD, total - (block->bit ? 12 : 4));
                if (isExternal(block)) {
                    lbl_80233B78->free(block);
                    self->_20 -= payload;
                    self->_28 -= total;
                    self->_40++;
                } else if (block->small) {
                    igArenaBlock* item = getBlock(ptr);
                    char* page = (char*)item - (item->smallLong ? 6 : 4);
                    if (*(igU16*)page != 0)
                        page -= *(igU16*)page;
                    if (*(igU16*)(page + 2) == 0 && self->_6C >= 3) {
                        ARENA_REPORT(0xA6, (strings + 0x15B0, ptr));
                    }
                    if (--*(igU16*)(page + 2) == 0) {
                        self->_20 -= *(igU32*)(page - 4);
                        self->_28 -= *(igU32*)(page - 4) + 4;
                        self->_40++;
                        fn_80016540(self, page - 8);
                    }
                } else {
                    self->_20 -= payload;
                    self->_28 -= total;
                    self->_40++;
                    fn_80016540(self, ptr);
                }
            } else if (self->_6C >= 3) {
                ARENA_REPORT(0xA7, (strings + 0x15F4, self->_64, ptr));
            }
            result = 0;
            goto done;
        }

        if (!(self->_48 < self->_20 + size))
            break;
        if (self->vf_050(size, 1))
            continue;
        if (self->_70 & 0x20) {
            if (self->_68 >= 1) {
                igU8 check = self->_6C >= 1;
                if (check && self->_48 >= self->_20 + size && self->_6C >= 1) {
                    ARENA_REPORT(0xA8, (strings + 0x1630, (igU32)self->_48,
                                        (igU32)self->_20));
                }
            }
        } else if (self->_6C >= 3) {
            ARENA_REPORT(0xA9, (strings + 0x1698, self->_64, size, (igU32)self->_20,
                                (igU32)self->_48));
        }
        result = 0;
        goto done;
    }

    {
        int request = size + overhead;
        if (ptr != 0) {
            if (overhead != 0) {
                if (*(igU32*)((char*)ptr - 4) == IG_ARENA_HEAD_SENTINEL) {
                    oldPrefix = *(igU32*)((char*)ptr - 8);
                    ptr = (char*)ptr - oldPrefix;
                    oldOverhead = oldPrefix + 4;
                    block = getBlock(ptr);
                    if (*getTail(block) != IG_ARENA_TAIL_SENTINEL && self->_6C >= 1) {
                        ARENA_REPORT(0xAA, (strings + 0x1728, (char*)ptr + oldPrefix,
                                            IG_ARENA_TAIL_SENTINEL, *getTail(block)));
                    }
                } else if (self->_6C >= 1) {
                    ARENA_REPORT(0xAB, (strings + 0x1784, ptr, IG_ARENA_HEAD_SENTINEL,
                                        *(igU32*)((char*)ptr - 4)));
                }
            } else {
                block = getBlock(ptr);
            }
            // As in retail, a bad head sentinel leaves `block` null here.
            oldSize = getBlockSize(block) - oldOverhead;
            oldTotal = getTotalSize(block);
            if (alignment <= 8 && oldOverhead == overhead)
                result = fn_80017570(self, ptr, request);
            else
                result = fn_80018974(self, alignment, request);
        } else if (alignment > 8) {
            result = fn_80018974(self, alignment, request);
        } else {
            result = fn_80014F24(self, request);
        }

        if (result != 0) {
            igArenaBlock* fresh = getBlock(result);
            int freshTotal = getTotalSize(fresh);
            if (self->_68 >= 1) {
                igU8 check = self->_6C >= 1;
                if (check && request == (int)getBlockSize(fresh) && self->_6C >= 1) {
                    ARENA_REPORT(0xAC, (strings + 0x144, fresh, strings + 0x17E0));
                }
            }
            if (ptr != 0) {
                self->_20 -= oldSize;
                self->_28 -= oldTotal;
                self->_40++;
                if (alignment > 8 || oldOverhead != overhead) {
                    if (oldSize > size)
                        oldSize = size;
                    memcpy((char*)result + newPrefix, (char*)ptr + oldPrefix, oldSize);
                    if (self->_70 & 2)
                        memset(ptr, 0xFD, oldTotal - (block->bit ? 12 : 4));
                    if (isExternal(block))
                        lbl_80233B78->free(block);
                    else
                        fn_80016540(self, ptr);
                }
            }
            if (overhead != 0) {
                *(igU32*)((char*)result + newPrefix - 4) = IG_ARENA_HEAD_SENTINEL;
                *(igU32*)((char*)result + newPrefix - 8) = newPrefix;
                result = (char*)result + newPrefix;
                *(igU32*)((char*)fresh + freshTotal - 4) = IG_ARENA_TAIL_SENTINEL;
            }
            self->_20 += size;
            self->_28 += freshTotal;
            if (self->_78 < self->_20)
                self->_78 = self->_20;
            if (self->_80 < self->_28)
                self->_80 = self->_28;
            self->_3C++;
            if (self->_3C - self->_40 > (int)self->_88)
                self->_88 = self->_3C - self->_40;
        } else {
            if (self->_6C >= 3) {
                ARENA_REPORT(0xAD, (strings + 0x1810, self->_64, size));
            }
            result = 0;
        }
    }

    if (result != 0 && ptr == 0) {
        if (self->_70 & 2)
            memset(result, 0xCD, size);
        else if (self->_70 & 4)
            memset(result, 0, size);
    }
done:
    return fn_80019C60(self, result);
}
