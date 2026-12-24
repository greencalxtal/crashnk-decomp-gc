// ig unit .text 0x8004E6E4-0x8004E74C: copies str into a buffer from self's 0xB4 slot and returns it.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" char* strcpy(char*, const char*);
extern "C" unsigned long strlen(const char*);

extern "C" char* fn_8004E6E4(void* self, const char* str) {
    char* buf = ((char* (*)(void*, unsigned long))VFN(self, 0xB4))(self, strlen(str) + 1);
    strcpy(buf, str);
    return buf;
}
