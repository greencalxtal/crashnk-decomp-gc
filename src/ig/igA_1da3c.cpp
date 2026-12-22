// Engine unit .text 0x8001DA3C..0x8001E068: shutdown of the object started by
// fn_8001D3FC (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py, lowered to optimization level 1.
//
// EQUIVALENT: same translation unit shape as igA_1d258.cpp.

#include "ig/ig_object.h"

#pragma optimization_level 1
#pragma peephole on

extern "C" {
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* table, const char* text);
extern void* lbl_802333A8;
extern void* lbl_802334EC;
extern void* lbl_802334F0;
extern void* lbl_802335F0;
extern igObject* lbl_80233CF8;

void fn_800657C8(void* self);
void fn_80064CCC(void*);
void fn_8001E068(void* self);
void fn_8006B5DC(int value);
void fn_800656E8(void* self);
void fn_8004B2E0(void* memory);
void fn_800648C8();
void fn_8005E138(int value);
void fn_8005E1AC(int value);
}

#define FIELD(p, type, off) (*(type*)((char*)(p) + (off)))

/* Virtual slots reached by this unit, named by vtable offset (slot 0 is at
 * +0x08). */
#define V(n) virtual void v##n();
class Pool : public igObject {
public:
    virtual void vf_050();
    virtual igResult vf_054(void* memory, igU64 size, int flag);
    V(20)
    virtual void* vf_05C();
    V(22) V(23) V(24) V(25) V(26)
    virtual void vf_074();
};
class Service : public igObject {
public:
    V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25)
    virtual void vf_070();
    virtual void vf_074();
};
class Listener : public igObject {
public:
    V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28)
    virtual igResult vf_07C(int value);
};
#undef V

struct ListenerList {
    Listener** data;
    igS32 count;
};

struct ObjectList {
    char _00[8];
    igObject** data; /* 0x08 */
    igS32 count;     /* 0x0C */
};

typedef void (*Callback)();

inline void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

inline char* intern(const char* s) {
    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    return fn_800468DC(lbl_802333A8, s);
}

/* Drops a counted reference and clears the slot. */
#define RESET(owner, off)                         \
    {                                             \
        void* o = (owner);                        \
        if (FIELD(o, igObject*, off))             \
            FIELD(o, igObject*, off)->release();  \
        FIELD(o, igObject*, off) = 0;             \
    }

inline void notify(ListenerList*& list) {
    int count = list->count;
    for (int i = 0; i < count; i++) {
        Listener* listener = list->data[i];
        if (listener)
            listener->vf_07C(0);
    }
}

extern "C" void fn_8001DA3C(void* self) {
    fn_800657C8(FIELD(self, void*, 0x40));
    if (FIELD(FIELD(self, void*, 0x40), igU8, 0x18))
        fn_80064CCC(FIELD(self, void*, 0x40));
    RESET(FIELD(self, void*, 0x40), 0x34);
    RESET(FIELD(self, void*, 0x40), 0x3C);
    RESET(FIELD(self, void*, 0x40), 0x38);
    fn_8001E068(self);
    fn_8006B5DC(0);

    notify(*(ListenerList**)&lbl_802334F0);
    notify(*(ListenerList**)&lbl_802334EC);

    for (int i = FIELD(self, ObjectList*, 0x28)->count; --i >= 0;)
        ((Callback*)FIELD(self, ObjectList*, 0x28)->data)[i]();
    ((igObject*)FIELD(self, void*, 0x28))->release();
    FIELD(self, void*, 0x28) = 0;

    fn_800656E8(FIELD(self, void*, 0x40));
    FIELD(self, igU8, 0x16) = 1;
    FIELD(self, igObject*, 0x3C)->release();
    lbl_80233CF8->release();

    {
        ObjectList*& list = *(ObjectList**)&lbl_802335F0;
        for (int i = FIELD(self, igS32, 0x10); i < list->count; i++)
            list->data[i]->release();
    }
    for (int j = FIELD(self, ObjectList*, 0x18)->count - 1; j >= FIELD(self, igS32, 0xC); j--)
        FIELD(self, ObjectList*, 0x18)->data[j]->release();

    FIELD(self, igObject*, 0x4C)->release();
    FIELD(self, igObject*, 0x4C) = 0;

    if (FIELD(self, Pool*, 0x44)) {
        FIELD(self, Pool*, 0x44)->vf_074();
        void* memory = FIELD(self, Pool*, 0x44)->vf_05C();
        if (memory) {
            FIELD(self, Pool*, 0x44)->vf_054(0, 0, 0);
            fn_8004B2E0(memory);
        }
        RESET(FIELD(self, void*, 0x40), 0x34);
        FIELD(self, igObject*, 0x44)->release();
        FIELD(self, igObject*, 0x44) = 0;
    }
    if (FIELD(self, Service*, 0x60)) {
        FIELD(self, Service*, 0x60)->vf_070();
        FIELD(self, Service*, 0x60)->vf_074();
        FIELD(self, igObject*, 0x60)->release();
        FIELD(self, igObject*, 0x60) = 0;
    }
    if (FIELD(self, Service*, 0x58)) {
        FIELD(self, Service*, 0x58)->vf_070();
        FIELD(self, Service*, 0x58)->vf_074();
        FIELD(self, igObject*, 0x58)->release();
        FIELD(self, igObject*, 0x58) = 0;
    }
    if (FIELD(self, igObject*, 0x68)) {
        FIELD(self, igObject*, 0x68)->release();
        FIELD(self, igObject*, 0x68) = 0;
    }
    if (FIELD(self, igObject*, 0x50)) {
        FIELD(self, igObject*, 0x50)->release();
        FIELD(self, igObject*, 0x50) = 0;
    }
    FIELD(self, igObject*, 0x38)->release();
    FIELD(self, igObject*, 0x40)->release();
    fn_800648C8();
    fn_8005E138(0);
    fn_8005E1AC(0);

    char* v = intern(0);
    releaseString(FIELD(self, char*, 0x394));
    FIELD(self, char*, 0x394) = v;
    v = intern(0);
    releaseString(FIELD(self, char*, 0x398));
    FIELD(self, char*, 0x398) = v;
}
