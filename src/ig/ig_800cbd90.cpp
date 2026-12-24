// ig unit .text 0x800CBD90-0x800CBE6C
// Engine unit (1 function): repacks the buffer at +0x34 into a new block of
// +0x30 bytes, copying +0x4C-byte rows (count +0xC) when the stride changes.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
void fn_800CA3BC(void* self);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8004B2E0(void* p);
}

extern "C" void fn_800CBD90(void* self) {
    igS32 stride = FLD(igS32, self, 0x4C);
    igS32 n = stride;
    if (n <= 0)
        n = (igS32)(FLD(igU32, self, 0x30) / FLD(igU32, self, 0xC));
    fn_800CA3BC(self);
    if (FLD(void*, self, 0x34) != 0 && n != stride) {
        igU8* blk = (igU8*)fn_8005A688(self, FLD(igU32, self, 0x30), 0x80);
        igU8* src = FLD(igU8*, self, 0x34);
        igU8* dst = blk;
        for (igU32 i = 0; i < FLD(igU32, self, 0xC); i++) {
            for (igS32 k = 0; k < n; k++)
                *dst++ = *src++;
            dst += FLD(igS32, self, 0x4C) - n;
        }
        fn_8004B2E0(FLD(void*, self, 0x34));
        FLD(void*, self, 0x34) = blk;
    }
}
