// ig unit .text 0x8004C214-0x8004C26C: stores value at +0x24 and sets +0x28 to its index in the table at lbl_802335F0.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8003DA40();
extern "C" void fn_80073644(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* lbl_80233B78;
extern "C" void* lbl_80233940;
extern "C" void* lbl_802335F0;
extern "C" void* lbl_80233838;
extern "C" void* lbl_80233850;

extern "C" void fn_8004C214(void* self, void* value) {
    FLD(void*, self, 0x24) = value;
    if (!value)
        return;
    void* table = lbl_802335F0;
    igS32 count = FLD(igS32, table, 0xC);
    void** items = FLD(void**, table, 0x8);
    for (igS32 i = 0; i < count; i++) {
        if (items[i] == value) {
            FLD(igS32, self, 0x28) = i;
            return;
        }
    }
}
