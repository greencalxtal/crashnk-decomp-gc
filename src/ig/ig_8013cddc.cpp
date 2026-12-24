// fn_8013CDDC: copies one field between the objects held by a binding; fn_8013CFA0: resolves
// the binding's field from a class name and a field name.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern signed char lbl_80242504;
extern void* lbl_80242500; // field, looked up on first use
extern void* lbl_802335F8; // meta object
extern char lbl_8021DF40[];
igU8 fn_8005695C(void* meta, void* parent);
void* fn_80056688(void* meta, const char* name);
void* fn_80056AE8(const char* name);
}

struct Binding {
    igU8 _00[8];
    void* _08;         // 0x08: destination
    void* _0C;         // 0x0C: field
    const char* _10;   // 0x10: class name
    const char* _14;   // 0x14: field name
    void* _18;         // 0x18: source object
};

static inline void* slot(void* o, int off) { return (*(void***)o)[off / 4]; }
static inline void release(void* p) {
    if (p)
        ((igObject*)p)->release();
}

extern "C" igS32 fn_8013CDDC(Binding* self, igS32 unused, void* a, void* b) {
    if (!lbl_80242504) {
        lbl_80242504 = 1;
        lbl_80242500 = 0;
    }
    void* obj = ((void* (*)(void*))slot(self->_18, 0x50))(self->_18);
    if (obj)
        ((igObject*)obj)->addRef();
    void* wanted = ((void* (*)(void*))slot(self->_0C, 0x4C))(self->_0C);
    void* actual = ((void* (*)(void*))slot(obj, 0x4C))(obj);
    if (!fn_8005695C(actual, wanted)) {
        release(obj);
        return 0;
    }
    // retail leaves r4 undefined in this call
    ((void (*)(void*, igS32, void*, void*))slot(self->_18, 0x54))(self->_18, 0, a, b);
    ((void (*)(void*, void*, void*))slot(self->_0C, 0x54))(
        self->_0C, self->_08, (char*)self->_18 + *(igS32*)((char*)obj + 8));
    if (!lbl_80242500)
        lbl_80242500 = fn_80056688(lbl_802335F8, lbl_8021DF40);
    void (*notify)(void*) =
        *(void (**)(void*))((char*)self->_0C + *(igS32*)((char*)lbl_80242500 + 8));
    if (notify)
        notify(self->_08);
    release(obj);
    return 1;
}

extern "C" void fn_8013CFA0(Binding* self) {
    void* meta = 0;
    void* found = fn_80056AE8(self->_10);
    if (found)
        ((igObject*)found)->addRef();
    release(meta);
    meta = found;
    if (found) {
        void* field = fn_80056688(found, self->_14);
        if (field)
            ((igObject*)field)->addRef();
        release(self->_0C);
        self->_0C = field;
    }
    release(meta);
}
