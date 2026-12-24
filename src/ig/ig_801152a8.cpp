// Engine unit .text 0x801152A8..0x801153AC: resets the traversal state: the
// matrix stack (+0x20) gets one copy of lbl_802399F0 and the reference list
// (+0x24) is emptied. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Matrix {
    igU8 _[0x40];
};

struct MatrixStack {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    Matrix* _10;
};

struct RefList {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igObject** _10;
};

struct Self {
    igU8 _00[0x20];
    MatrixStack* _20;
    RefList* _24;
};

extern "C" {
extern char lbl_802399F0[];
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void fn_800A6E3C(void* dst, void* src);
}

extern "C" void fn_801152A8(Self* self) {
    self->_20->_08 = 0;
    MatrixStack* s = self->_20;
    igS32 n = s->_08;
    if (n < s->_0C)
        s->_08 = n + 1;
    else
        fn_800282F4(s, n + 1, sizeof(Matrix));
    fn_800A6E3C(&s->_10[n], lbl_802399F0);

    RefList* list = self->_24;
    igS32 count = list->_08;
    igS32 i;
    for (i = 0; i < count; i++)
        if (list->_10[i])
            list->_10[i]->release();
    for (i = 0; i < list->_08; i++)
        list->_10[i] = 0;
    list->_08 = 0;
}
