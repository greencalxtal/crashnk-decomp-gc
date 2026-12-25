// ig unit .text 0x800DCB60-0x800DCDCC: builds the format word of a vertex
// array from the channels present in its channel list (+0xC).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

extern "C" {
extern void* lbl_80232AB0; /* float list */
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_800D9D18(void* attrs, igS32 type, igS32 index);
}

typedef igU8 (*CountFn)(void*);

static inline void* entryOf(void* self, igS32 type, igS32 index) {
    return fn_800D9D18(FLD(void*, self, 0xC), type, index);
}

extern "C" void fn_800DCB60(void* self, igU32* format) {
    void* position = entryOf(self, 1, 0);
    void* normal = entryOf(self, 3, 0);
    void* color = entryOf(self, 2, 0);
    void* weight = entryOf(self, 5, 0);
    void* bone = entryOf(self, 6, 0);
    void* chan8 = entryOf(self, 8, 0);
    void* chan7 = entryOf(self, 7, 0);
    void* chan9 = entryOf(self, 9, 0);
    if (position)
        *format |= 1;
    if (normal)
        *format |= 2;
    if (color)
        *format |= 4;
    if (weight) {
        igU8 n = VFN(self, 0x54, CountFn)(self);
        *format &= ~0xF0;
        *format |= n << 4;
    }
    if (bone) {
        igU8 n = VFN(self, 0x58, CountFn)(self);
        *format &= ~0xF00;
        *format |= n << 8;
    }
    if (chan8)
        *format |= 0x800000;
    if (chan7)
        *format |= 0x400000;
    if (chan9) {
        void* list = FLD(void*, chan9, 0xC);
        if (!(list && fn_8005A5AC(list, lbl_80232AB0)))
            list = 0;
        igU8 kind = list ? 1 : 2;
        *format &= ~0x300000;
        if (kind)
            *format |= kind << 20;
    }
    igS32 n = 0;
    while (entryOf(self, 4, n))
        n++;
    *format &= ~0xF0000;
    *format |= (igU8)n << 16;
}
