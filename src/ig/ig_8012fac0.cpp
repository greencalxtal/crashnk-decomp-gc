// ig unit (fn_8012FAC0): field setup of one class.
#include "global.h"
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242108;
extern char lbl_8021CDD0[];
extern void* lbl_80242100;
extern const f64 lbl_801E7E78;

s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* p);
void fn_8002C934(void* field, f64 value);
void fn_80031D30(void* field, const char* name);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void* fn_8012FBE0();

void fn_8012FAC0() {
    void* meta = lbl_80242108;
    char* const base = lbl_8021CDD0;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);
    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80242100 == 0)
        lbl_80242100 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80242100;
    f[0x34] = 1;
    fn_8002C934(fn_80056674(meta, n + 1), lbl_801E7E78);
    f = (char*)fn_80056674(meta, n + 2);
    fn_80031D30(f, base + 0x6C);
    *(void* (**)())(f + 0x34) = fn_8012FBE0;
    fn_80056738(meta, base + 0x48, base + 0x54, base + 0x60, n);
}
}
