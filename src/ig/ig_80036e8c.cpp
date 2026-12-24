// ig unit .text 0x80036E8C-0x80037090: request record clear and the accessors
// of sixteen channels (2-bit state each at +0x4C, a value each at +0x50).
#include "ig/ig_types.h"
#include "string.h"

#define FLAGS (*(igU32*)((igU8*)self + 0x4C))
#define VALUE(i) (((igS32*)((igU8*)self + 0x50))[i])

/* Retail calls fn_80036F74 from fn_80037024, it does not inline it. */
#pragma auto_inline off

extern "C" void fn_80036E8C(void* request) {
    memset(request, 0, 0x90);
}

extern "C" igS32 fn_80036EB4(void* self) {
    for (igS32 i = 0; i < 16; i++)
        if (!(FLAGS & (3 << (i * 2))))
            return i;
    return 0;
}

extern "C" igU32 fn_80036EF4(void* self, igS32 i) {
    if (i < 16)
        return (FLAGS >> (i * 2)) & 3;
    return 0;
}

extern "C" igS32 fn_80036F18(void* self, igS32 i) {
    if (i < 16)
        return VALUE(i);
    return -1;
}

extern "C" void fn_80036F38(void* self, igS32 i, igS32 value) {
    if (i < 16) {
        FLAGS = (1 << (i * 2)) | (FLAGS & ~(3 << (i * 2)));
        VALUE(i) = value;
    }
}

extern "C" igS32 fn_80036F74(void* self, igS32 i) {
    if (i < 16)
        return VALUE(i);
    return -1;
}

extern "C" void fn_80036F94(void* self, igS32 i, igS32 value) {
    if (i < 16) {
        FLAGS = (2 << (i * 2)) | (FLAGS & ~(3 << (i * 2)));
        VALUE(i) = value;
    }
}

extern "C" igS32 fn_80036FD0(void* self, igS32 i) {
    if (i < 16)
        return VALUE(i);
    return 0;
}

extern "C" void fn_80036FF0(void* self, igS32 i, igS32 value) {
    if (i < 16) {
        igU32 mask = 3 << (i * 2);
        FLAGS = mask | (FLAGS & ~mask);
        VALUE(i) = value;
    }
}

extern "C" void fn_80037024(void* self, igS32 first, igS32* out) {
    if (out && first < 16) {
        out[0] = fn_80036F74(self, first);
        out[1] = fn_80036F74(self, first + 1);
        out[2] = fn_80036F74(self, first + 2);
    }
}
