// ig unit .text 0x80148448-0x801485D8
// Attach/detach of a component's registrations.
#include "ig/ig_twins.h"

extern "C" void fn_80151E38(void* object, void* arg);
extern "C" void fn_80058A3C(void* self);

struct IgAttachTarget {
    char _00[0xC];
    void* _0C;
    char _10[0x10];
    void* _20;
};

struct IgAttachment {
    char _00[0xC];
    void* _0C;
    IgAttachTarget* _10;
    igObject* _14;
    char _18[4];
    void* _1C;
    igU8 attached; // +0x20
};

extern "C" void fn_80148448(IgAttachment* self, igObject* obj) {
    if (obj)
        obj->addRef();
    if (self->_14)
        self->_14->release();
    self->_14 = obj;
}

extern "C" void fn_801484B8(IgAttachment* self) {
    if (!self->attached) {
        self->_10->_20 = self;
        fn_80151E38(self->_0C, self->_10);
        if (self->_14) {
            ((IgAttachTarget*)self->_14)->_0C = self->_1C;
            fn_80151E38(self->_14, self->_10);
        }
        self->attached = 1;
    }
}

extern "C" void fn_80148528(IgAttachment* self) {
    if (self->attached) {
        if (self->_14) {
            fn_80151E38(self->_14, 0);
            ((IgAttachTarget*)self->_14)->_0C = 0;
        }
        fn_80151E38(self->_0C, 0);
        self->_10->_20 = 0;
        self->attached = 0;
    }
}

#pragma dont_inline on
extern "C" void fn_80148598(IgAttachment* self) {
    fn_80058A3C(self);
    if (self->attached)
        fn_80148528(self);
}
#pragma dont_inline reset
