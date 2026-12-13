// REL unit .text 0x236D64..0x236F64: the size-class pool
// allocator over lbl_1_bss_60EF8. Small requests (<= 0x200)
// pop the class free list (head at +0x18, count at +0x27C,
// size-to-class map at +0x78, class sizes at +0x48) or carve
// from the current chunk (growing it by 0x2040 through slot 8
// of the +0 pool object) and pre-carve the remainder through
// fn_1_236F64; large requests go straight to slot 8 of the
// +0 pool object (or the +4 one above 0x100000).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed long s32;

extern char lbl_1_bss_60EF8[];

extern "C" {
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void* p, u32 size, int n);
}

static inline void* poolWord(s32 off) {
    return *(void**)(lbl_1_bss_60EF8 + off);
}

extern "C" void* fn_1_236D64(u32 arg0, int align) {
    (void)align;
    if (arg0 <= 0x200) {
        s8 cls1 = *(s8*)(lbl_1_bss_60EF8 + 0x78 + arg0);
        s32 off1 = cls1 * 4;
        void* freeHead = *(void**)(lbl_1_bss_60EF8 + 0x18 + off1);
        *(s32*)(lbl_1_bss_60EF8 + 0x27C + off1) += 1;
        if (freeHead != 0) {
            *(void**)(lbl_1_bss_60EF8 + 0x18 + off1) = *(void**)((char*)freeHead + 0);
            *(s32*)((char*)freeHead + 4) = 0;
            return freeHead;
        }
        s8 cls = *(s8*)(lbl_1_bss_60EF8 + 0x78 + arg0);
        s32 classSize = *(s32*)(lbl_1_bss_60EF8 + 0x48 + cls * 4);
        s32 accum = classSize;
        if ((u32)((char*)poolWord(0x14) + classSize) > (u32)poolWord(0x10)) {
            void* pool0 = poolWord(0);
            char* chunk = (char*)((void* (**)(void*, u32, int))*(void**)pool0)[8 / 4](
                pool0, 0x2040, 0x40);
            *(void**)(chunk + 0) = poolWord(8);
            *(void**)(lbl_1_bss_60EF8 + 0xC) = chunk + 0x40;
            *(void**)(lbl_1_bss_60EF8 + 8) = chunk;
            *(void**)(lbl_1_bss_60EF8 + 0x14) = poolWord(0xC);
            *(void**)(lbl_1_bss_60EF8 + 0x10) = (char*)poolWord(0x14) + 0x2000;
        }
        char* result = (char*)poolWord(0x14);
        *(s32*)(result + 4) = 0;
        s32 savedCount = *(s32*)(lbl_1_bss_60EF8 + 0x27C + cls * 4);
        *(void**)(lbl_1_bss_60EF8 + 0x14) = result + classSize;
        while (accum < 0x100) {
            if ((char*)poolWord(0x14) + classSize < (char*)poolWord(0x10)) {
                *(s32*)((char*)poolWord(0x14) + 4) = 0;
                fn_1_236F64(poolWord(0x14), classSize, 1);
                accum += classSize;
                *(void**)(lbl_1_bss_60EF8 + 0x14) = (char*)poolWord(0x14) + classSize;
            } else {
                break;
            }
        }
        *(s32*)(lbl_1_bss_60EF8 + 0x27C + cls * 4) = savedCount;
        return result;
    }
    void* bp;
    if (arg0 > 0x100000) {
        void* pool4 = poolWord(4);
        bp = ((void* (**)(void*, u32, int))*(void**)pool4)[8 / 4](pool4, arg0, 0x40);
    } else {
        void* pool0 = poolWord(0);
        bp = ((void* (**)(void*, u32, int))*(void**)pool0)[8 / 4](pool0, arg0, 0x40);
    }
    return bp;
}
