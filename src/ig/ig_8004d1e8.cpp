// ig unit .text 0x8004D1E8-0x8004D24C: removes name from the table at lbl_80233488 when it is present.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* fn_8005BF04(void* table, void* key, char* name);
extern "C" void fn_8005BD60(void* table, void* item, igS32 flag);
extern "C" void* lbl_80233488;
extern "C" void* lbl_802336C4;

extern "C" void fn_8004D1E8(char* name) {
    if (lbl_80233488) {
        void* hit = fn_8005BF04(lbl_80233488, lbl_802336C4, name);
        if (hit)
            fn_8005BD60(lbl_80233488, hit, 0);
    }
}
