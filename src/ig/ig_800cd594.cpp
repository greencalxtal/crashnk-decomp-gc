// ig unit .text 0x800CD594-0x800CD718
// Engine unit (1 function): resizes the 16/32-bit table at +0xC, converting the
// old contents between the two widths when the flag at arg3 changes.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_8004B2E0(void* p);
void* memcpy(void* dst, const void* src, unsigned long n);
}

extern "C" igS32 fn_800CD594(void* self, igU32 arg1, igS32 arg2, igS32 arg3, igS32 arg4) {
    igU32 have = FLD(igU32, self, 0x10);
    igU32 cnt = (have < arg1) ? have : arg1;
    igU8* oldHalf = 0;
    igU8* oldWord = 0;
    ((void (*)(void*))VFN(self, 0x80))(self);
    if (arg3 == 0)
        oldHalf = FLD(igU8*, self, 0xC);
    if (arg3 != 0)
        oldWord = FLD(igU8*, self, 0xC);
    FLD(igU32, self, 0xC) = 0;
    FLD(igU32, self, 0x10) = 0;
    igS32 ret = ((igS32 (*)(void*, igU32, igS32, igS32, igS32))VFN(self, 0x50))(self, arg1, arg2, arg3, arg4);
    if (oldHalf != 0) {
        igU8* dst = FLD(igU8*, self, 0xC);
        if (arg3 == 0) {
            memcpy(dst, oldHalf, cnt * 2);
        } else {
            for (igU32 i = 0; i < cnt; i++)
                *(igU32*)(dst + 4 * i) = *(igU16*)(oldHalf + 2 * i);
        }
        fn_8004B2E0(oldHalf);
    } else {
        igU8* dst = FLD(igU8*, self, 0xC);
        if (arg3 == 1) {
            memcpy(dst, oldWord, cnt * 4);
        } else {
            for (igU32 i = 0; i < cnt; i++)
                *(igU16*)(dst + 2 * i) = (igU16)*(igU32*)(oldWord + 4 * i);
        }
        fn_8004B2E0(oldWord);
    }
    ((void (*)(void*))VFN(self, 0x84))(self);
    return ret;
}
