// Engine unit .text 0x8010013C..0x80100378 (2 functions).
// fn_8010013C appends one element to the list at self+0x4C, fills it from two
// virtual calls and runs the manager hooks; fn_80100264 drives a second
// object through its virtual slots and returns the slot-148 result.
// Retail names are unknown, so both keep their fn_ symbols.
//
// Virtual slots are retail offsets: slot n of an mwcc vtable sits at 8 + 4n
// (ig_vtable.h). Each view class below derives from one dummy base, so its
// first declared slot lands on the offset written in its name.

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

// The dummies up to 0x58 are shared by every view; the classes below add the
// slots they call. Nothing here is instantiated, so no vtable is emitted.
class igA8010013CPad {
public:
    IG_MWCC_VT_HEADER();
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C(); virtual void d50(); virtual void d54();
    virtual void d58();
};

// Object whose slots 0x5C, 0x74 and 0x78 are called on self, and whose
// fields the function reads at 0x34 (manager) and 0x4C (element list).
class igA8010013CSelf : public igA8010013CPad {
public:
    virtual igU64 v5C();     // 0x5C: 64-bit value, returned in r3:r4
    virtual void d60(); virtual void d64(); virtual void d68(); virtual void d6C();
    virtual void d70();
    virtual void v74(igU64 value);
    virtual void v78();
    igU8  _04[0x30];
    void* _34;
    igU8  _38[0x14];
    struct igA8010013CList* _4C;
};

// Argument object: slot 0x98 takes a 64-bit value and returns one.
class igA8010013CArg : public igA8010013CPad {
public:
    virtual void d5C(); virtual void d60(); virtual void d64(); virtual void d68();
    virtual void d6C(); virtual void d70(); virtual void d74(); virtual void d78();
    virtual void d7C(); virtual void d80(); virtual void d84(); virtual void d88();
    virtual void d8C(); virtual void d90(); virtual void d94();
    virtual igU64 v98(igU64 value);
};

struct igA8010013CList {
    igU8   _00[8];
    igS32  _08;      // capacity
    igU8   _0C[4];
    void** _10;      // element storage
    igS32  _14;      // element count
};

struct igA8010013CElem {
    igU8  _00[0x10];
    igU32 _10;       // high word of the 64-bit value
    igU32 _14;       // low word
};

// First object of fn_80100264: plain data, read at 0x20 and 0x44.
struct igA8010013CFirst {
    igU8  _00[0x20];
    void* _20;
    igU8  _24[0x20];
    void* _44;
};

// Second object of fn_80100264: slots 0x88..0xA0.
class igA8010013CB : public igA8010013CPad {
public:
    virtual void d5C(); virtual void d60(); virtual void d64(); virtual void d68();
    virtual void d6C(); virtual void d70(); virtual void d74(); virtual void d78();
    virtual void d7C(); virtual void d80(); virtual void d84();
    virtual bool v88();
    virtual bool v8C(void* a);
    virtual void v90(igA8010013CFirst* a);
    virtual igS32 v94(igA8010013CFirst* a);
    virtual void* v98();
    virtual void d9C();
    virtual bool vA0();
};

extern "C" {
void fn_8012E2EC(void* list, void (*cb)());
void fn_800F77D4(void* mgr, void* elem);
void fn_800F787C(void* mgr, void* elem);
igS32 fn_801362B8(void* a, void* b);
void fn_8012B7F0(void* a, void* b, igS32 c);
void fn_8012B8F8(void* a);
void fn_8009B3EC();
}

extern "C" igS32 fn_8010013C(igA8010013CSelf* self, igA8010013CArg* arg) {
    void* mgr = self->_34;
    igA8010013CList* list = self->_4C;
    if (list->_14 >= list->_08) {
        fn_8012E2EC(list, fn_8009B3EC);
    }
    igS32 index = list->_14;
    list->_14 = index + 1;
    igA8010013CElem* elem = (igA8010013CElem*)list->_10[index];
    igU64 first = self->v5C();
    igU64 second = arg->v98(first);
    self->v74(second);
    elem->_14 = (igU32)second;
    elem->_10 = (igU32)(second >> 32);
    fn_800F77D4(mgr, elem);
    igS32 result = fn_801362B8(self, arg);
    fn_800F787C(mgr, elem);
    self->v78();
    if (result == 2) {
        return 2;
    }
    return 0;
}

extern "C" igS32 fn_80100264(void* first, igA8010013CB* b) {
    igA8010013CFirst* a = (igA8010013CFirst*)first;
    if (b->v88() && !b->v8C(a->_20)) {
        return fn_801362B8(a, b);
    }
    b->v90(a);
    bool flag = b->vA0();
    if (flag) {
        void* target = a->_44;
        fn_8012B7F0(target, b->v98(), 0);
    }
    igS32 result = b->v94(a);
    if (flag) {
        fn_8012B8F8(a->_44);
    }
    return result;
}
