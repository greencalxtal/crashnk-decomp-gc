// Engine unit .text 0x800225A8..0x8002261C: pass an argument to every element
// of a list (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct List {
    char _00[8];
    int count;
    char _0C[4];
    void** data;
};

struct Owner {
    char _00[0x34];
    List* list;
};

class Element {
public:
#define V(n) virtual void v##n(void*);
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35)
    V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
#undef V
    virtual void target(void*);
};

extern "C" void fn_800225A8(Owner* self, void* arg) {
    for (int i = 0; i < self->list->count; i++)
        ((Element*)self->list->data[i])->target(arg);
}

// fn_8002261C: parse an offset from the string, pass it and the remaining
// string to every element, then parse a second number and return their sum.

struct Inner {
    char _00[0x34];
    List* list;
};

class VtSelf {
public:
#define V(n) virtual void* v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17)
#undef V
    virtual Inner* target();
};

class Element2 : public igObject {
public:
    igU32 _08;
#define V(n) virtual void v##n(void*, void*, int);
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32)
#undef V
    virtual void target(void*, void*, int);
};

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" char lbl_801F14E8[];
extern "C" char lbl_801F14EC[];

extern "C" int fn_8002261C(VtSelf* self, char* a, char* str, int d) {
    int v1;
    int v0 = 0;
    sscanf(str, lbl_801F14E8, &v0);
    List* list = self->target()->list;
    for (int i = 0; i < list->count; i++) {
        Element2* e = (Element2*)list->data[i];
        e->target(a + e->_08, str + v0, d);
    }
    sscanf(str, lbl_801F14EC, &v1);
    return v0 + v1;
}
