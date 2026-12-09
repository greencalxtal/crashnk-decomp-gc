// Engine unit .text 0x8005CABC..0x8005CCA4: merges two element arrays field
// by field into the first (2 twin functions, one per merge primitive).
#include "ig/ig_object.h"

extern "C" {
void fn_80059F58(void* x, void* y);
void fn_8005A028(void* x, void* y);
void* fn_8005A4DC(void* obj, igS32 flag);
void fn_8005C66C(void* self, void* a, igS32 index, void* element);
}

extern "C" void fn_8005CABC(void* self, void* a, void* b) {
    igS32 offset = *(igS32*)((char*)self + 8);
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        igObject* x = *(igObject**)((char*)a + offset + i * 4);
        igObject* y = *(igObject**)((char*)b + offset + i * 4);
        if (!x && !y)
            return;
        if (x && y)
            fn_80059F58(x, y);
        else if (!x)
            fn_8005C66C(self, a, i, fn_8005A4DC(y, 1));
        else if (!y) {
            x->release();
            fn_8005C66C(self, a, i, 0);
        }
    }
}

extern "C" void fn_8005CBB0(void* self, void* a, void* b) {
    igS32 offset = *(igS32*)((char*)self + 8);
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        igObject* x = *(igObject**)((char*)a + offset + i * 4);
        igObject* y = *(igObject**)((char*)b + offset + i * 4);
        if (!x && !y)
            return;
        if (x && y)
            fn_8005A028(x, y);
        else if (!x)
            fn_8005C66C(self, a, i, fn_8005A4DC(y, 1));
        else if (!y) {
            x->release();
            fn_8005C66C(self, a, i, 0);
        }
    }
}
