// Engine unit .text 0x80057C3C..0x80057CB4: looks an entry up in the list at
// +0x14 by identity and notifies it, or forwards the unlisted value
// (fn_80057C3C).
#include "ig/ig_types.h"

extern "C" void fn_80038B0C(igS32 arg1, void* self, igS32 value, igU32 arg2);
extern "C" void fn_80044D68(void* self, igS32 arg1, igU32 arg2);

extern "C" void fn_80057C3C(void* self, igS32 arg1, igU32 arg2) {
    char* list = *(char**)((char*)self + 0x14);
    igS32 n = *(igS32*)(list + 8);
    char* items = *(char**)(list + 0x10);
    for (igS32 i = 0; i < n; i++) {
        char* item = *(char**)(items + i * 4);
        if (item == (char*)arg2) {
            fn_80038B0C(arg1, self, *(igS32*)(item + 8), arg2);
            return;
        }
    }
    fn_80044D68(self, arg1, arg2);
}
