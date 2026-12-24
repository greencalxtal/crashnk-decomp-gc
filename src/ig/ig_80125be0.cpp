// ig unit .text 0x80125BE0-0x80125E54 (2 functions): field setup of one class with cached
// field classes, and a handler that swaps in a pooled node for one call.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241B98;
extern char lbl_8021B178[];
extern void* lbl_802392D8;
extern void* lbl_80242508;
extern void* lbl_80240A80;

void* fn_800575B0(void* p);
void* fn_8005A8B4(void* self);
igObject* fn_8008829C(void* pool);
}

struct Target : igObject {
    virtual void v50();
    virtual void v54(igObject* a, igObject* b, igS32 c);
    virtual void v58();
};

struct Owner : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    igU8 _08[0x24 - 0x08];
    Target* target;  // +0x24
};

/* Takes over the reference the creator returned. */
struct Owned {
    igObject* p;
    Owned(igObject* o) : p(o) {}
    ~Owned() {
        if (p)
            p->release();
    }
};

extern "C" void fn_80125BE0() {
    igMetaObject* meta = lbl_80241B98;
    char* const base = lbl_8021B178;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 4);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_802392D8 == 0)
        lbl_802392D8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_802392D8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_802392D8 == 0)
        lbl_802392D8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_802392D8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_80242508 == 0)
        lbl_80242508 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80242508;

    f = (char*)fn_80056674(meta, n + 3);
    if (lbl_80240A80 == 0)
        lbl_80240A80 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80240A80;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x68, base + 0x78, base + 0x88, n);
}

extern "C" igS32 fn_80125DA0(void* self, Owner* owner) {
    Target* target = owner->target;
    Owned node(fn_8008829C(fn_8005A8B4(self)));
    target->v58();
    target->v54(node.p, node.p, 0);
    owner->v70();
    return 1;
}
