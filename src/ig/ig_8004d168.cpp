// ig unit .text 0x8004D168-0x8004D1E8: looks up name in the table at lbl_80233488 and returns its two words (0 when absent).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* fn_8005BF04(void* table, void* key, char* name);
extern "C" void fn_800590E4(igObject* object);
extern "C" void* lbl_80233488;
extern "C" void* lbl_802336C4;

extern "C" void fn_8004D168(char* name, igS32* out1, igS32* out2) {
    *out1 = 0;
    *out2 = 0;
    if (lbl_80233488) {
        void* hit = fn_8005BF04(lbl_80233488, lbl_802336C4, name);
        if (hit) {
            *out1 = FLD(igS32, hit, 0xC);
            *out2 = FLD(igS32, hit, 0x10);
        }
    }
}
