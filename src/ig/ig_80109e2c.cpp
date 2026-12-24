// ig unit .text 0x80109E2C-0x80109F98
// Releases every entry of the two object lists, then runs the base reset.
#include "ig/ig_object.h"

struct ObjList {
    igU8 _00[8];
    igS32 count;
    igU8 _0C[4];
    igObject** data;
};

struct ListOwner {
    igU8 _00[0x40];
    ObjList* listA; // 0x40
    ObjList* listB; // 0x44
};

extern "C" {
igS32 fn_8005645C(void* meta, igS32 value);
void fn_80112FA0(void* self);
}

#define VT(obj, off) ((*(void***)(obj))[(off) / 4])

static inline void clearList(ObjList* list) {
    igS32 n = list->count;
    for (igS32 i = 0; i < n; i++) {
        if (list->data[i])
            list->data[i]->release();
    }
    for (igS32 j = 0; j < list->count; j++)
        list->data[j] = 0;
    list->count = 0;
}

extern "C" void fn_80109E2C(ListOwner* self) {
    clearList(self->listA);
    clearList(self->listB);
    void* meta = ((void* (*)(void*))VT(self, 0x4C))(self);
    if (fn_8005645C(meta, 1) == 0)
        ((void (*)(void*))VT(self, 0xBC))(self);
    fn_80112FA0(self);
}
