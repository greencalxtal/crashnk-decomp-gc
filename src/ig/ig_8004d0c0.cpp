// ig unit .text 0x8004D0C0-0x8004D168: when a is set, registers self under the global at lbl_80233488 with the (b, a) pair.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8004DE14();
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_8004D6BC();
extern "C" void fn_80057B94(void* obj, void* name);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_800590E4(igObject* object);
extern "C" void* lbl_80233488;

extern "C" void fn_8004D0C0(void* self, void* a, void* b) {
    fn_8004DE14();
    if (a) {
        fn_8005A8B4(lbl_80233488);
        void* y = fn_8004D6BC();
        fn_80057B94(y, self);
        FLD(void*, y, 0x10) = b;
        FLD(void*, y, 0xC) = a;
        fn_8005B9F8(lbl_80233488, y);
        RELEASE(y);
    }
}
