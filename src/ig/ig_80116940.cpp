// ig unit .text 0x80116940-0x80116AE0
// Child-list handlers and the point-transform update of one node class.

#include "ig/ig_object.h"

#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct Node : igObject {
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void update(); /* vtable +0x64 */
};

struct PtrList {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igObject** _10;
};

struct Holder {
    igU8 _00[0x1C];
    PtrList* _1C;
};

struct MatrixSource {
    igU8 _00[8];
    igS32 _08; /* byte offset of a point inside a child */
};

extern "C" {
extern MatrixSource* lbl_802394EC;
extern MatrixSource* lbl_802394FC;
void fn_8011CE18(void* self, igU8 flag);
void fn_800AD8E4(igF32* out, igF32* in, void* matrix);
void fn_800AD880(igF32* out, igF32* in, void* matrix);
}

extern "C" void fn_80116940(void* self, igU8 flag) {
    fn_8011CE18(self, flag);
    if (!flag)
        ((void (*)(void*, igS32, igS32))VFN(self, 0x64))(self, 1, 1);
}

extern "C" void fn_8011699C(Holder* self) {
    igU32 n = self->_1C->_08;
    for (igU32 i = 0; i < n; i++) {
        ((Node*)self->_1C->_10[i])->update();
    }
}

extern "C" void fn_80116A0C(Holder* self, void* matrix) {
    igU32 n = self->_1C->_08;
    for (igU32 i = 0; i < n; i++) {
        char* child = (char*)self->_1C->_10[i];
        igF32 v[3];
        fn_800AD8E4(v, (igF32*)(child + lbl_802394EC->_08), matrix);
        ((void (*)(void*, igF32*))VFN(child, 0x80))(child, v);
        igF32 w[3];
        fn_800AD880(w, (igF32*)(child + lbl_802394FC->_08), matrix);
        ((void (*)(void*, igF32*))VFN(child, 0x84))(child, w);
    }
}
