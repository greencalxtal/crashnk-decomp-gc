// ig unit .text 0x8010CE28-0x8010CFEC: reset, state setup and handler
// registration of the culling traversal (its tests are in igA_8010D00C.cpp).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Owner;
class igCullObject;
class igCullTarget;

extern "C" {
extern igObject* lbl_80240388;
extern igMetaObject* lbl_80240A60;
extern igMetaObject* lbl_80240E60;
void fn_800FCF88(Owner* self);
void fn_800FCDF0(void* self, igU8 flag);
void fn_800FCB18(void* self, void* meta);
void fn_8011D270();
void fn_8011ED90();
igS32 fn_8005695C(void* self, void* target);
void* fn_801361E0(void* list, void* object, void* handler);
int fn_8010E1A8(igCullObject* self, igCullTarget* obj);
int fn_8010E2A8(igCullObject* self, igCullTarget* obj);
}

struct Traversal {
    igU8 _00[0x1C];
    igObject* _1C;
    igU8 _20[0xE4 - 0x20];
    igU32 _E4;
    igU8 _E8[0x21C - 0xE8];
    void* _21C; // sources of the cached matrix (fn_8010D00C)
    void* _220;
    igObject* _224;
};

template <class T>
static inline T load(T& slot) { return slot; }

extern "C" void fn_8010CE28(void* a) {
    Traversal* self = (Traversal*)a;
    fn_800FCF88((Owner*)a);
    self->_21C = 0;
    self->_220 = 0;
}

extern "C" void fn_8010CE60(Traversal* self, igU8 flag) {
    fn_800FCDF0(self, flag);
    if (flag)
        return;
    igObject* p = lbl_80240388;
    if (p)
        p->addRef();
    if (self->_1C)
        self->_1C->release();
    self->_1C = p;
    self->_E4 |= 0x200;
    ((igObjectVt*)self->_224)->v0x074(0);
}

extern "C" void fn_8010CF0C(void* self, void* meta) {
    fn_800FCB18(self, meta);
    if (load(lbl_80240A60) == 0 || !(load(lbl_80240A60)->_flags & 4))
        fn_8011D270();
    if ((igU8)fn_8005695C(meta, load(lbl_80240A60)))
        fn_801361E0(self, meta, (void*)fn_8010E1A8);
    if (load(lbl_80240E60) == 0 || !(load(lbl_80240E60)->_flags & 4))
        fn_8011ED90();
    if ((igU8)fn_8005695C(meta, load(lbl_80240E60)))
        fn_801361E0(self, meta, (void*)fn_8010E2A8);
}
