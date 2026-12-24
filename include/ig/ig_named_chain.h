// Class chain shared by the temporary objects of 0x8012DE9C, 0x8012F73C and 0x8012FD50:
// named object -> lbl_80219D14 -> lbl_80218990 -> leaf, each with counted references.
#ifndef IG_NAMED_CHAIN_H
#define IG_NAMED_CHAIN_H

#include "ig/ig_object.h"

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];

namespace named_chain {

struct Counted {
    void* vt;
    igU32 rc;
};

struct Ref {
    Counted* p;
    ~Ref() {
        Counted* o = p;
        if (o) {
            o->rc--;
            if ((o->rc & 0x7FFFFF) == 0)
                fn_800590E4((igObject*)o);
        }
    }
};

// Counted string: the {block, count} header sits 8 bytes before the text.
struct Str {
    char* p;
    ~Str() {
        if (p) {
            igStringHeader* h = (igStringHeader*)(p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

struct Base {
    void* vt;
    igU32 rc;
    Base() { __ct__8igObjectFv(this); }
    static void* operator new(igSize size) { return __nw__8igObjectFUlP12igMemoryPool(size, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

template <class S>
struct Named : Base {
    S name;
    Named() {
        vt = __vt__13igNamedObject;
        name.p = 0;
    }
    ~Named() { vt = __vt__13igNamedObject; }
};

template <class S>
struct Mid : Named<S> {
    Ref fC, f10;
    Mid() {
        this->vt = lbl_80219D14;
        fC.p = 0;
        f10.p = 0;
    }
    ~Mid() { this->vt = lbl_80219D14; }
};

template <class S>
struct Upper : Mid<S> {
    igU8 pad14[8];
    Ref f1C;
    Upper() {
        this->vt = lbl_80218990;
        f1C.p = 0;
    }
    ~Upper() { this->vt = lbl_80218990; }
};

}  // namespace named_chain

#endif
