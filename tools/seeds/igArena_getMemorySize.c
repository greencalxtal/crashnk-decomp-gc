// F2 seed: igArenaMemoryPool::getMemorySize (DOL .text:0x8001B128, size 0x158).
// Reconstructed from retail asm; used by scripts/mwcc_sweep.py to identify
// the exact mwcc version within the 1.3.2-2.7 family.
//
//   python3 scripts/mwcc_sweep.py --source tools/seeds/igArena_getMemorySize.c \
//       --section .text --offset 0x157A8 --size 0x158
//
// Block header (Alchemy arena): u32 bitfields {pad4:4, size:20, flags:8},
// word at +4, u16 bitfields {extra:12, flags:4} at +8. The byte size is
// reconstructed as size + (extra << 20). Debug-prefixed allocations carry
// the magic 0x5556AAAF at ptr-4 and their prefix size at ptr-8.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// igArenaMemoryPool fields used here.
struct ArenaPool {
    u8 pad[0x6C];
    int f6C;
    u32 f70;
};

struct ArenaBlk {
    u32 f4 : 4;
    u32 size : 20;
    u32 f24 : 7;
    u32 bit : 1;
    u32 w4;
    u16 extra : 12;
    u16 eflag : 4;
};

// Single-flag byte (u8 bitfield, MSB-first: flag is the LSB).
struct FlagByte {
    u8 f7 : 7;
    u8 g1 : 1;
};

extern int fn_800643C8(const char* a, void* b, u32 c, u32 d);
extern char lbl_801EFFA4[];
extern u8 lbl_80232939[];

u32 getMemorySize(struct ArenaPool* pool, void* ptr) {
    u32 sz;
    struct ArenaBlk* blk;
    u32 res;
    if (pool->f70 & 1) {
        if (*(u32*)((char*)ptr - 4) == 0x5556AAAF) {
            // Debug-prefixed allocation: walk back to the real block and
            // subtract the prefix size.
            sz = *(u32*)((char*)ptr - 8);
            ptr = (char*)ptr - sz;
            blk = (struct ArenaBlk*)((char*)ptr - 4);
            if (((struct FlagByte*)ptr)[-1].g1 == 1)
                blk = (struct ArenaBlk*)((char*)ptr - 12);
            if (blk == 0)
                return 0;
            if (blk->bit == 0)
                res = blk->size;
            else
                res = blk->size + (blk->extra << 20);
            return res - (sz + 4);
        }
        if (pool->f6C < 1) {
            // skip
        } else if (*lbl_80232939 == 0) {
            int r = fn_800643C8(lbl_801EFFA4, (char*)ptr + 4, 0xAAAA5AAF,
                                *(u32*)ptr);
            if (r == 1) {
                // no-op
            } else if (r == 2) {
                *lbl_80232939 = 1;
            }
        }
    }
    {
        struct ArenaBlk* blk = (struct ArenaBlk*)((char*)ptr - 4);
        if (((struct FlagByte*)ptr)[-1].g1 == 1)
            blk = (struct ArenaBlk*)((char*)ptr - 12);
        if (blk == 0)
            return 0;
        if (blk->bit == 0) {
            return blk->size;
        }
        return blk->size + (blk->extra << 20);
    }
}
