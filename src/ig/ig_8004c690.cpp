// ig unit .text 0x8004C690-0x8004C9B4: finds or creates the child entry of self in the list at obj+0x50, then
// returns the matching entry (or self). Close to fn_8005AA98 (src/ig/igMeta_8005AA98.cpp); the entry compare uses
// the retail offsets 0x28, 0x1C and the byte at 0x30.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8003DA40();
extern "C" void fn_80073644(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_8005BAB8(void* list, igS32 newCount);
extern "C" void* fn_8005C2D4(void* owner);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* lbl_80233B78;
extern "C" void* lbl_80233940;
extern "C" void* lbl_802335F0;
extern "C" void* lbl_80233838;
extern "C" void* lbl_80233850;

extern "C" void* fn_8004C690(void* self, void* obj) {
    void* list = FLD(void*, obj, 0x50);
    ADDREF(list);
    if (!list)
        return self;
    void* meta = ((void* (*)(void*))VFN(self, 0x4C))(self);
    igS32 index = FLD(igS32, meta, 0xC);
    if (FLD(igS32, list, 0x8) <= index) {
        fn_8005BAB8(list, index + 1);
        RELEASE(FLD(void**, list, 0x10)[index]);
        if (FLD(igS32, list, 0x8) && index >= 0 && index < FLD(igS32, list, 0x8))
            FLD(void**, list, 0x10)[index] = 0;
    }
    void* value = FLD(void**, list, 0x10)[index];
    if (value && !fn_8005A5AC(value, lbl_80233838))
        value = 0;
    ADDREF(value);
    if (!value) {
        void* created = fn_8005C2D4(FLD(void*, obj, 0x100));
        value = created;
        ADDREF(value);
        RELEASE(FLD(void**, list, 0x10)[index]);
        if (FLD(igS32, list, 0x8) && index >= 0 && index < FLD(igS32, list, 0x8))
            FLD(void**, list, 0x10)[index] = created;
    }
    FLD(igS32, self, 0xC) = -1;
    igS32 n = FLD(igS32, value, 0x8);
    for (igS32 i = 0; i < n; i++) {
        void* e = FLD(void**, value, 0x10)[i];
        if (FLD(igS32, e, 0x28) == FLD(igS32, self, 0x28) &&
            FLD(igS32, e, 0x1C) == FLD(igS32, self, 0x1C) &&
            FLD(igU8, e, 0x30) == FLD(igU8, self, 0x30)) {
            RELEASE(value);
            RELEASE(list);
            return e;
        }
    }
    fn_8005B9F8(value, self);
    RELEASE(value);
    RELEASE(list);
    return self;
}
