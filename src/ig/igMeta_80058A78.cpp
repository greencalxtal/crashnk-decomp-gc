// Engine unit .text 0x80058A78..0x80058B68: initialises an engine object from
// a settings object and flushes it through the context (fn_80058A78).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void fn_80059048();
}

extern "C" void fn_8004E358();
extern "C" igS32 fn_8004E494();
extern "C" void fn_800591E4(void* self);
extern "C" void fn_800592AC(void* self);
extern "C" void fn_800593F0(void* self);
extern "C" void fn_8005A608(void* self, igS32 a, igS32 b, igContext* ctx, igS32 value);
extern "C" void fn_80046340(void* list, void* object);

// Bookkeeping record returned by vtable slot 0x4C.
struct Holder {
    igU8 _00[0x2C];
    igS32 count;    // +0x2C
    void* owner;    // +0x30
};

extern "C" void fn_80058A78(void* self, void* settings) {
    igS32 value = *(igS32*)((char*)settings + 0x60);
    *(igS32*)((char*)self + lbl_802329D0->_390) = value;
    *(igU32*)((char*)self + 4) = 0;
    *(igU32*)((char*)self + 4) = (*(igU32*)((char*)self + 4) & ~0x7FFFFF) | 1;
    *(igU8*)((char*)self + 5) &= ~0x80;
    fn_8005A608(self, 1, 0, lbl_802329D0, value);
    fn_8004E358();
    *(igU8*)((char*)self + 4) = (igU8)fn_8004E494();   // the top byte only
    fn_800591E4(self);
    fn_800592AC(self);
    fn_800593F0(self);
    ((igObjectVt*)self)->v0x028(self);
    ((igObjectVt2*)self)->v0x020(self, (void*)0);
    Holder* holder = (Holder*)((igObjectVt*)self)->v0x04C(self);
    if (holder) {
        holder->count++;
        if (holder->owner)
            fn_80046340(holder->owner, self);
    }
}
