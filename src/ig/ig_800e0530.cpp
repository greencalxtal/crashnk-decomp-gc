// ig unit .text 0x800E0530-0x800E0664: binds a counted object to slot
// `index` of the context (+0xE8), creating its resource when it has none.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#pragma auto_inline off

class BoundObject {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01C(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034();
    virtual void v038(); virtual void v03C(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04C();
    virtual void v050(igS32 a, igS32 b, igS32 c, igS32 d);
    igU32 _refCount;
};

class ContextView {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01C(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034();
    virtual void v038(); virtual void v03C(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054();
    virtual void v058(); virtual void v05C(); virtual void v060(); virtual void v064();
    virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07C(); virtual void v080(); virtual void v084();
    virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094();
    virtual void v098(); virtual void v09C(); virtual void v0A0(); virtual void v0A4();
    virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4();
    virtual void v0B8(); virtual void v0BC(); virtual void v0C0(); virtual void v0C4();
    virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4();
    virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(igObject* resource);
    igU8 _04[0xE8 - 0x04];
    igObject* bound[1];  // 0xE8, length unknown
};

// Owned reference: released, not counted again, by its destructor.
template <class T>
struct OwnedRef {
    T* _p;
    ~OwnedRef() {
        if (_p) {
            _p->_refCount--;
            if ((_p->_refCount & 0x7FFFFF) == 0)
                fn_800590E4(_p);
        }
    }
};

extern "C" {
// Returns the counted resource of `object` (+0xC) through the hidden pointer.
void fn_800E0664(igObject** out, void* object);

void fn_800E0530(ContextView* self, BoundObject* object, igS32 index) {
    if (object)
        object->_refCount++;
    if (self->bound[index])
        self->bound[index]->release();
    self->bound[index] = (igObject*)object;
    if (object) {
        igObject* existing;
        {
            OwnedRef<igObject> resource;
            fn_800E0664(&resource._p, object);
            existing = resource._p;
        }
        if (!existing)
            object->v050(0, 0, 0, 0);
        OwnedRef<igObject> current;
        fn_800E0664(&current._p, object);
        self->v0E0(current._p);
    }
}
}
