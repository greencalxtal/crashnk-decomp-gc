// ig unit .text 0x800E0250-0x800E0510: visual context helpers: a call made
// with the current object of slot 0xEC unbound (fn_800E0250), the lookup of
// the first context of the class (fn_800E02FC) and the driver-database
// set-up of a new context (fn_800E03A0).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#pragma auto_inline off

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
    virtual void v0D8(); virtual void v0DC(); virtual void v0E0();
    virtual void v0E4(void* object);
    virtual void v0E8();
    virtual void* v0EC();
    virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108();
    virtual void v10C(void* a, void* b, void* c);
};

extern "C" void fn_800282F4(void* array, igS32 count, igS32 elementSize);

struct ObjectArray : igContainer {
    igObject** _10;

    void append(igObject* object) {
        igS32 n = _08;
        if (n < _0C)
            _08 = n + 1;
        else
            fn_800282F4(this, n + 1, 4);
        _10[n] = object;
    }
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
extern ObjectArray* lbl_8023AFA0;
extern igMetaObject* lbl_8023B010;
extern char lbl_80211E28[];  // "ignoreDriverDatabase"
extern char lbl_80211E40[];  // ""
igU8 fn_8005A5AC(void* object, void* meta);
void* fn_800DF1D0(void* self);
ObjectArray* fn_80023F30(void* pool);
void fn_800627B4(void* config, igS32 section, const char* name, void* out, igS32 value, igS32 flag);
void fn_8002D6AC(void* database, ObjectArray* objects);
igU8 fn_800617B0();
igU8 fn_8002D828(void* database, const char* a, const char* b);
void fn_8002DF40(void* database, void* config, igS32 section, igS32 flag);
void fn_8002E030(void* database, void* config, igS32 section, igS32 flag);

void fn_800E0250(ContextView* self, void* a, void* b, void* c) {
    void* current = self->v0EC();
    if (current)
        self->v0E4(0);
    self->v10C(a, b, c);
    if (current)
        self->v0E4(current);
}

igObject* fn_800E02FC() {
    igObject* found = 0;
    if (lbl_8023AFA0) {
        for (igS32 i = 0; i < lbl_8023AFA0->_08; i++) {
            if (fn_8005A5AC(lbl_8023AFA0->_10[i], lbl_8023B010)) {
                found = lbl_8023AFA0->_10[i];
                break;
            }
        }
    }
    return found;
}

void fn_800E03A0(igObject* self) {
    void* config = lbl_802329D0->_38;
    void* database = *(void**)lbl_802329D0->_3C;
    OwnedRef<ObjectArray> objects;
    objects._p = fn_80023F30(fn_800DF1D0(self));
    igU8 ignore = 0;
    fn_800627B4(config, 4, lbl_80211E28, &ignore, 0, 1);
    if (ignore)
        return;
    ObjectArray* list = objects._p;
    list->append(self);
    fn_8002D6AC(database, objects._p);
    if (fn_800617B0() && fn_8002D828(database, lbl_80211E40, lbl_80211E40))
        fn_8002DF40(database, config, 4, 0);
    fn_8002E030(database, config, 4, 0);
}
}
