// ig unit .text 0x8011A580-0x8011A9FC
// Temporary-probe creator and destructor of the morph class (0x50 bytes).

#include "ig/ig_object.h"

#pragma auto_inline off

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* header);
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_802196A8[];
}

struct StringHeader {
    void* block;
    igS32 refs;
};

extern "C" StringHeader* fn_800FA804(void* ref);

struct Ptr {
    igObject* p;
    void release() {
        if (p)
            p->release();
    }
};

struct MorphObject {
    void* vt;
    igU32 refCount;
    void* name;
    Ptr _0C;
    Ptr _10;
    igU8 _14[8];
    Ptr _1C;
    Ptr _20;
    igU8 _24[4];
    Ptr _28;
    Ptr _2C;
    Ptr _30;
    Ptr _34;
    Ptr _38;
    Ptr _3C;
    Ptr _40;
    Ptr _44;
    Ptr _48;
    Ptr _4C;
};

extern "C" void* fn_8011A668(void* self_, int flags);

extern "C" void* fn_8011A580() {
    MorphObject* o = (MorphObject*)__nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = __vt__13igNamedObject;
        o->name = 0;
        o->vt = lbl_80219D14;
        o->_0C.p = 0;
        o->_10.p = 0;
        o->vt = lbl_80218990;
        o->_1C.p = 0;
        o->vt = lbl_802155B8;
        o->_20.p = 0;
        o->vt = lbl_80218628;
        o->_28.p = 0;
        o->vt = lbl_802196A8;
        o->_2C.p = 0;
        o->_30.p = 0;
        o->_34.p = 0;
        o->_38.p = 0;
        o->_3C.p = 0;
        o->_40.p = 0;
        o->_44.p = 0;
        o->_48.p = 0;
        o->_4C.p = 0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    fn_8011A668(o, 1);
    return result;
}

extern "C" void* fn_8011A668(void* self_, int flags) {
    MorphObject* self = (MorphObject*)self_;
    if (self != 0) {
        self->vt = lbl_802196A8;
        if (&self->_4C != 0) {
            self->_4C.release();
        }
        if (&self->_48 != 0) {
            self->_48.release();
        }
        if (&self->_44 != 0) {
            self->_44.release();
        }
        if (&self->_40 != 0) {
            self->_40.release();
        }
        if (&self->_3C != 0) {
            self->_3C.release();
        }
        if (&self->_38 != 0) {
            self->_38.release();
        }
        if (&self->_34 != 0) {
            self->_34.release();
        }
        if (&self->_30 != 0) {
            self->_30.release();
        }
        if (&self->_2C != 0) {
            self->_2C.release();
        }
        if (self != 0) {
            self->vt = lbl_80218628;
            if (&self->_28 != 0) {
                self->_28.release();
            }
            if (self != 0) {
                self->vt = lbl_802155B8;
                if (&self->_20 != 0) {
                    self->_20.release();
                }
                if (self != 0) {
                    self->vt = lbl_80218990;
                    if (&self->_1C != 0) {
                        self->_1C.release();
                    }
                    if (self != 0) {
                        self->vt = lbl_80219D14;
                        if (&self->_10 != 0) {
                            self->_10.release();
                        }
                        if (&self->_0C != 0) {
                            self->_0C.release();
                        }
                        if (self != 0) {
                            self->vt = __vt__13igNamedObject;
                            if (&self->name != 0 && self->name != 0) {
                                StringHeader* h = fn_800FA804(&self->name);
                                igS32 n = h->refs - 1;
                                h->refs = n;
                                if (n == 0)
                                    fn_8006BD54(h->block, h);
                            }
                        }
                    }
                }
            }
        }
        if ((short)flags > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
