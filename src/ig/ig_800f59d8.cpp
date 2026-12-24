// ig unit .text 0x800F59D8-0x800F5A48: forwards vf 0x64 to every object of the list at +0x20.

#include "ig/ig_object.h"

struct Node800F59D8 : igObject {
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void update(); /* vtable +0x64 */
};

struct PtrList800F59D8 {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igObject** _10;
};

struct Holder800F59D8 {
    igU8 _00[0x20];
    PtrList800F59D8* _20;
};

extern "C" void fn_800F59D8(Holder800F59D8* self) {
    igU32 n = self->_20->_08;
    for (igU32 i = 0; i < n; i++) {
        ((Node800F59D8*)self->_20->_10[i])->update();
    }
}
