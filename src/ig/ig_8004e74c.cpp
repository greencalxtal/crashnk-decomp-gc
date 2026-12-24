// ig unit .text 0x8004E74C-0x8004E7C4: copies str into a buffer from self's 0xB8 slot (with arg) and returns it.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" char* strcpy(char*, const char*);
extern "C" unsigned long strlen(const char*);

extern "C" char* fn_8004E74C(void* self, const char* str, igS32 arg) {
    char* buf = ((char* (*)(void*, unsigned long, igS32))VFN(self, 0xB8))(self, strlen(str) + 1, arg);
    strcpy(buf, str);
    return buf;
}
