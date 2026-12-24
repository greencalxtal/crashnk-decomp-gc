// Engine unit DOL .text 0x80041C14..0x80041CC4 (1 function): takes the path
// that the object's stream at +0x100 returns (vtable slot 0xCC, keyed by the
// stream's +0xC), keeps it at +0xB4 and cuts it after its last separator.
// Equivalent, not byte-matched.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" unsigned long strlen(const char* s);

extern "C" void fn_80041C14(igResult* out, void* obj) {
    void* stream = FLD(void*, obj, 0x100);
    void* path = ((void* (*)(void*, void*))VF(stream, 0xCC))(
        stream, FLD(void*, FLD(void*, obj, 0x5C), 0xC));
    FLD(void*, obj, 0xB4) = path;

    char*& s = FLD(char*, obj, 0xB4); // retail reloads the field on each use
    igS32 i = (igS32)strlen(s) - 1;
    for (; i >= 0; --i) {
        if (s[i] == '/' || s[i] == '\\') {
            s[i] = 0;
            break;
        }
    }
    if (i < 0)
        s[0] = 0;
    *out = lbl_802339D8;
}
