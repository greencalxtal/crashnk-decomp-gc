// Engine unit .text 0x8009D888..0x8009DA48: turns a lookup key into a
// reference-counted object, checks its class through fn_8005A5AC, dispatches
// two vtable slots and returns the result through an igRef (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS16 s16;
typedef igS32 s32;
typedef igU8 u8;

struct Vt {
    u8 _00[0x58];
    void (*f58)(void* self, s32 value);
    void (*f5c)(void* self, void* value);
};

struct Self {
    u8 _00[8];
    void* f08;
};

extern "C" {
extern void* lbl_802392B8;
extern void* fn_8005A8B4(void* self);
extern void fn_80055FB0(igRef<igObject>* out, void* arg, void* x);
extern int fn_8005A5AC(void* object, void* cls);
}

extern "C" void fn_8009D888(igRef<igObject>* out, Self* self, void* arg, s32 flag) {
    if (arg && self->f08) {
        void* x = fn_8005A8B4(self);
        igRef<igObject> keep;
        {
            igRef<igObject> tmp;
            fn_80055FB0(&tmp, arg, x);
            keep._p = tmp._p;
            if (keep._p)
                keep._p->addRef();
        }
        igObject* obj = keep._p;
        if (obj) {
            if (!fn_8005A5AC(obj, lbl_802392B8))
                obj = 0;
        } else {
            obj = 0;
        }
        igRef<igObject> local(obj);
        if (local._p) {
            Vt* vt = *(Vt**)local._p;
            vt->f58(local._p, (s16)flag);
            vt->f5c(local._p, self->f08);
        }
        out->_p = local._p;
        if (out->_p)
            out->_p->addRef();
    } else {
        out->_p = 0;
    }
}

#ifndef PORT
// 0x8009DA48: returns the global object pointer.
extern "C" {
extern void* lbl_80239818;
}

extern "C" void* fn_8009DA48() {
    return lbl_80239818;
}
#endif
