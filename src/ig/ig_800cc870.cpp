// ig unit .text 0x800CC870-0x800CCA44
// Engine unit (1 function): registers the fields of a meta object.
#include "ig/ig_types.h"

typedef igS32 s32;

extern "C" {
extern void* lbl_8023AB10;
extern char lbl_8020FE18[];
extern void* lbl_80233D1C;
extern void* lbl_80232A44;
extern void* lbl_8023A2B0;
extern void* lbl_802329D0;
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, const char* name, int n);
extern void* fn_80056674(void* meta, s32 index);
extern void fn_80071A18(void* field, s32 value);
extern void fn_80031D30(void* field, const char* name);
extern void fn_80045A94(void* field, s32 value);
extern void fn_80071258(void);
extern void fn_80021798(void);
extern void fn_8001F2FC(void* field, s32 n);
extern void* fn_800575B0(void* p);
extern void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void fn_800C7E14(void);
extern void fn_800BF998(void);
}

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void fn_800CC870(void) {
    char* base = lbl_8020FE18;
    void* meta = lbl_8023AB10;
    s32 idx = fn_80056B18(meta);
    void* field;
    fn_800566BC(meta, base + 0x10, 0x15);
    fn_80071A18(fn_80056674(meta, idx + 3), 1);
    fn_80071A18(fn_80056674(meta, idx + 4), 100);
    field = fn_80056674(meta, idx + 9);
    fn_80031D30(field, base + 0x230);
    FLD(void*, field, 0x34) = (void*)fn_800C7E14;
    fn_80045A94(fn_80056674(meta, idx + 0xa), -2);
    field = fn_80056674(meta, idx + 0xb);
    if (lbl_80233D1C == 0) {
        fn_80071258();
    }
    FLD(void*, field, 0x3c) = lbl_80233D1C;
    FLD(igU8, field, 0x34) = 1;
    field = fn_80056674(meta, idx + 0xc);
    if (lbl_80232A44 == 0) {
        fn_80021798();
    }
    FLD(void*, field, 0x3c) = lbl_80232A44;
    fn_8001F2FC(fn_80056674(meta, idx + 0xd), 1);
    field = fn_80056674(meta, idx + 0xf);
    if (lbl_8023A2B0 == 0) {
        lbl_8023A2B0 = fn_800575B0(FLD(void*, lbl_802329D0, 0x34));
    }
    FLD(void*, field, 0x38) = lbl_8023A2B0;
    fn_80045A94(fn_80056674(meta, idx + 0x11), -1);
    fn_80056738(meta, base + 0x134, base + 0x188, base + 0x1dc, idx);
    FLD(void*, lbl_8023AB10, 0x3c) = (void*)fn_800BF998;
}
