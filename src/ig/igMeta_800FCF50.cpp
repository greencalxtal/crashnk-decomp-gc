// Engine unit .text 0x800FCF50..0x800FE7FC: a slot-reference owner class
// (21 functions). It forwards calls to its +0x44/+0x34 engine objects,
// assigns its two counted references (+0x20/+0x24) through the manager at
// +0x34, registers slot references (at +0x150) with the manager's entries,
// keeps a named-object map (+0x104 keys / +0x108 value stacks, compared by
// fn_800FD854), and creates pooled items (fn_800FE118 / fn_800FE6E4) from
// the three pools of a second object. Manager/Entry/Array/Pool layouts are
// the ones from src/ig/igMeta_800F61A8.cpp (same subsystem).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. EQUIVALENT, not matching (see docs/EQUIVALENT.md).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_800288A4(void* array, igS32 index);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void* fn_8006AF4C(void* pool);
void fn_8006A5D0(void* handle, void* name);
void fn_8006A798(void* self);
void fn_8008A43C();
igObject* fn_8008E2E8(void* context);
void fn_80093924();
void fn_80094CA0();
void fn_8009A3FC();
void fn_8009BEF8();
igObject* fn_800C4048(void* context);
igObject* fn_800E07C8(void* context);
igObject* fn_8009DA58(void* context);
void fn_800A67F4(void* dst, void* src, void* proto);
void fn_800A6E3C(void* dst, void* src);
void fn_800A82D4(void* out, void* dst, void* src);
void fn_800AD8E4(igF32* out, igF32* in, void* matrix);
igS32 fn_800FF100(void* self, void* arg);
void fn_80119898(void* arg, long long time);
void fn_8011A52C(void* arg, long long time);
void fn_8011BF54(void* arg, igF32 value);
igObject* fn_8011D55C(void* pool);
void fn_8012973C(void* object, void* value);
void fn_8012E2EC(void* pool, void* callback);
igS32 fn_80136080(void* self, void* value);
void fn_8013614C(void* self, void* arg);
void fn_80136150(void* self, void* arg);
igS32 fn_801362B8(void* object, void* holder);
int strcmp(const char*, const char*);

extern char* lbl_801FC674; /* empty-string fallback */
extern igMetaObject* lbl_802392B8;
extern igMetaObject* lbl_80239358;
extern igMetaObject* lbl_80239590;
extern igMetaObject* lbl_802395D0;
extern igMetaObject* lbl_80239738;
extern igMetaObject* lbl_8023973C;
extern igMetaObject* lbl_802397B0;
extern igMetaObject* lbl_802397B4;
extern igF32 lbl_801E7B50;
extern igF32 lbl_801E7B68;
extern igF64 lbl_801E7B58;
extern igF64 lbl_801E7B60;
}

/* Engine array object: count +8, capacity +0xC, elements +0x10
 * (src/ig/igMeta_800F61A8.cpp). */
struct Array {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    void** _10;
};

/* Per-slot entry of a manager: an Array over its values, a default value
 * at +0x14, a current index at +0x18 and an edit callback at +0x1C that
 * receives (last value, manager +0x30). */
struct Entry {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    void** _10;
    void* _14;
    igS32 _18;
    void (*_1C)(void* value, void* context);
};

/* Slot manager (the object at owner +0x34): entries container at +0x10,
 * context word at +0x30, offsets table at +0x44. */
struct Manager {
    igU8 _00[0x10];
    Array* _10;
    igU8 _14[0x30 - 0x14];
    void* _30;
    igObject* _34;
    igU8 _38[0x44 - 0x38];
    igS32* _44;
};

/* Wrapper pool: capacity at +8, slots at +0x10, cursor at +0x14. */
struct Pool {
    igU8 _00[8];
    igS32 _08;
    igU8 _0C[4];
    void** _10;
    igS32 _14;
};

/* Slot reference (manager helpers read the two s16 id halves at +8/+0xA). */
struct Ref {
    igU8 _00[8];
    union {
        igS32 word8;
        igS16 short8[2];
    } id;
};

/* The reference stored at owner +0x150: id halves plus the two words
 * returned by the owner's v0x05C. */
struct Ref150 {
    igU8 _00[8];
    igS16 _08;
    igS16 _0A;
    void* _10;
    void* _14;
};

/* Key object of the named map: name pointer at +8, length at +0xC. */
struct KeyObj {
    void* _00;
    igU32 _04;
    char* _08;
    igU32 _0C;
};

/* Object with a zeroed word at +0x14 / +8 (cleared by fn_800FCF88). */
struct Zero14 {
    igU8 _00[0x14];
    igS32 _14;
};
struct Zero8 {
    igU8 _00[8];
    igS32 _08;
};

/* The +0x44 engine object: a flag byte at +0x80. */
struct Sub44 {
    igU8 _00[0x80];
    igU8 _80;
};

/* Owner of the map, pools and references handled by most of these
 * functions. Only the members the retail code touches are named. */
struct Owner {
    igU8 _00[0x10];
    void* _10; /* argument of the owner's v0x074 */
    void* _14;
    igU8 _18; /* flag: run v0x074/v0x078 on detach */
    igU8 _19[0x20 - 0x19];
    igObject* _20;
    igObject* _24;
    igU8 _28[0x30 - 0x28];
    igU8 _30;
    igU8 _31[3];
    Manager* _34;
    igU8 _38[0x3C - 0x38];
    igObject* _3C;
    igU8 _40[4];
    Sub44* _44;
    Pool* _48;
    Pool* _4C;
    Pool* _50;
    Pool* _54;
    Pool* _58;
    Pool* _5C;
    Pool* _60;
    igU8 _64[0xA4 - 0x64]; /* embedded subobject, address handed to helpers */
    igU8 _A4[0xEC - 0xA4];
    Ref* _EC;
    Array* _F0; /* (first, second) pairs, 8-byte elements */
    void* _F4;
    Zero8* _F8;
    Zero8* _FC;
    igU8 _100[4];
    Array* _104; /* map keys */
    Array* _108; /* map value stacks */
    Pool* _10C;
    igU8 _110[0x150 - 0x110];
    Ref150* _150;
};

/* Second object of fn_800FDD9C/fn_800FDE10/fn_800FDEA8. */
struct CurveArg {
    igU8 _00[0x14];
    igU32 _14; /* bit 0x20: already applied */
    igU8 _18[0x48 - 0x18];
    igS32 _48; /* interpolation mode for fn_800FDEA8 */
    igF32 _4C;
    igF32 _50;
    igF32 _54;
    igF32 _58; /* low distance */
    igF32 _5C; /* high distance */
};

/* Second object of fn_800FDCE0. */
struct BitsetArg {
    igU8 _00[0x1C];
    Array* _1C; /* values */
    Array* _20; /* bit words at its +0x10 */
};

/* Mode holder of fn_800FE118 (first object) and fn_800FE6E4 (second):
 * creation mode at +0x60, current item at +0x64, init data at +0x20. */
struct ModeSelf {
    igU8 _00[0x60];
    igS32 _60;
    igObject* _64;
};

/* Second object of fn_800FE118: the manager and the three item pools. */
struct PoolHolder {
    igU8 _00[0x34];
    Manager* _34;
    igU8 _38[0x48 - 0x38];
    Pool* _48;
    igU8 _4C[4];
    Pool* _50;
    Pool* _54;
};

/* Wrapped object created by fn_8009DA58/fn_800E07C8: counted reference at
 * +8, assigned from the object argument of fn_800FD168. */
struct WrapObj {
    igU8 _00[8];
    igObject* _08;
};

/* Two-word value returned in r3:r4 by the v0x05C of Owner, CurveArg's
 * counterpart and the pool holder. */
struct Pair {
    void* first;
    void* second;
};

/* The pair as the 64-bit time it holds: first is the high word. */
static inline long long pairTime(const Pair& p) {
    return (long long)(((unsigned long long)(igU32)p.first << 32) | (igU32)p.second);
}

class PairVt {
public:
#ifdef PORT
    virtual void _mwcc_header0();
    virtual void _mwcc_header1();
#endif
    virtual void* s008();
    virtual void* s00C();
    virtual void* s010();
    virtual void* s014();
    virtual void* s018();
    virtual void* s01C();
    virtual void* s020();
    virtual void* s024();
    virtual void* s028();
    virtual void* s02C();
    virtual void* s030();
    virtual void* s034();
    virtual void* s038();
    virtual void* s03C();
    virtual void* s040();
    virtual void* s044();
    virtual void* s048();
    virtual void* s04C();
    virtual void* s050();
    virtual void* s054();
    virtual void* s058();
    virtual Pair s05C();
};

typedef igS32 (*KeyCmp)(KeyObj**, KeyObj**);
extern "C" igS32 fn_80028924(void* container, KeyObj** key, KeyCmp cmp);
extern "C" igS32 fn_800289FC(void* container, KeyObj** key, KeyCmp cmp);

extern "C" void fn_800FD098(Owner* self, igObject* first, igObject* second);
extern "C" void* fn_800FD42C(Owner* self, void* arg);
extern "C" void fn_800FD4C4(Owner* self);
extern "C" igS32 fn_800FF100(void* self, void* arg);

extern "C" void fn_800F6938(Manager* manager, void* unused, igObject* source38, igObject* source34);
extern "C" void fn_800F77D4(Manager* manager, Ref* ref);
extern "C" void fn_800F787C(Manager* manager, Ref* ref);
extern "C" void fn_800F791C(Manager* manager, Ref* ref);
extern "C" void fn_800F7BCC(Manager* manager, Entry* entry, igS32 index);

static void addRefObject(igObject* object) {
    if (object)
        object->_refCount++;
}

static void releaseObject(igObject* object) {
    if (object) {
        object->_refCount--;
        if ((object->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

/* releaseObject without the null test, as retail releases the named-map
 * key and value. */
static void releaseHeld(igObject* object) {
    object->_refCount--;
    if ((object->_refCount & 0x7FFFFF) == 0)
        fn_800590E4(object);
}

static void assignObject(igObject** slot, igObject* object) {
    addRefObject(object);
    releaseObject(*slot);
    slot[0] = object;
}

static igS32 metaIndex(igMetaObject* meta) {
    return *(igS32*)((char*)meta + 8);
}

static void appendPtr(Array* array, void* value) {
    igS32 count = array->_08;
    if (count < array->_0C)
        array->_08 = count + 1;
    else
        fn_800282F4(array, count + 1, 4);
    array->_10[count] = value;
}

/* The entry's current value: the indexed slot when +0x18 is set, else the
 * last value, else the +0x14 default. */
static void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    if (entry->_08 != 0)
        return entry->_10[entry->_08 - 1];
    return entry->_14;
}

static void* poolAlloc(Pool* pool, void* creator, igS32* indexOut) {
    if (pool->_14 >= pool->_08)
        fn_8012E2EC(pool, creator);
    igS32 index = pool->_14;
    pool->_14 = index + 1;
    *indexOut = index;
    return pool->_10[index];
}

/* sqrt through frsqrte and three Newton steps, as retail inlines it
 * (constants are the rodata doubles it loads). */
static igF32 sqrtRetail(igF32 x) {
    igF64 y = __frsqrte((igF64)x);
    y = (lbl_801E7B58 * y) * (lbl_801E7B60 - (igF64)x * y * y);
    y = (lbl_801E7B58 * y) * (lbl_801E7B60 - (igF64)x * y * y);
    y = (lbl_801E7B58 * y) * (lbl_801E7B60 - (igF64)x * y * y);
    return (igF32)((igF64)x * y);
}

extern "C" void fn_800FCF50(Owner* self) {
    ((igObjectVt*)self->_44)->v0x050(self->_34);
}

extern "C" void fn_800FCF88(Owner* self) {
    if (self->_44->_80 == 0)
        fn_8012973C(self->_44, self->_34);
    self->_30 = 0;
    ((igObjectVt0*)self->_34)->v0x050();
    ((igObjectVt0*)self->_44)->v0x054();
    self->_48->_14 = 0;
    self->_50->_14 = 0;
    self->_54->_14 = 0;
    self->_58->_14 = 0;
    self->_10C->_14 = 0;
    self->_5C->_14 = 0;
    self->_60->_14 = 0;
    self->_4C->_14 = 0;
    self->_F8->_08 = 0;
    self->_FC->_08 = 0;
}

extern "C" void fn_800FD04C(Owner* self, void* arg) {
    fn_800A6E3C((char*)self + 0x64, arg);
    igU8 local[0x18];
    fn_800A82D4(local, (char*)self + 0xA4, arg);
}

extern "C" void fn_800FD098(Owner* self, igObject* first, igObject* second) {
    assignObject(&self->_20, second);
    assignObject(&self->_24, first);
    fn_800F6938(self->_34, lbl_802392B8, self->_24, self->_20);
}

extern "C" void fn_800FD168(Owner* self, igObject* object) {
    assignObject(&self->_3C, object);
    bool changed = false;
    if (object == 0) {
        void* context = fn_8005A8B4(self);
        releaseObject(self->_24);
        self->_24 = fn_8008E2E8(context);
        context = fn_8005A8B4(self);
        releaseObject(self->_20);
        self->_20 = fn_800C4048(context);
        changed = true;
    } else {
        if (self->_24 == 0) {
            WrapObj* made = (WrapObj*)fn_8009DA58(fn_8005A8B4(self));
            /* igRef temporary: the assignment to _24 transfers the factory
             * reference (addref, release old, store, release temporary). */
            assignObject(&made->_08, object);
            addRefObject((igObject*)made);
            releaseObject(self->_24);
            changed = true;
            self->_24 = (igObject*)made;
            releaseObject((igObject*)made);
        }
        if (self->_20 == 0) {
            WrapObj* made = (WrapObj*)fn_800E07C8(fn_8005A8B4(self));
            assignObject(&made->_08, object);
            addRefObject((igObject*)made);
            releaseObject(self->_20);
            changed = true;
            self->_20 = (igObject*)made;
            releaseObject((igObject*)made);
        }
    }
    if (changed)
        fn_800FD098(self, self->_24, self->_20);
}

extern "C" void* fn_800FD42C(Owner* self, void* arg) {
    igS32 index;
    void* item = poolAlloc(self->_48, (void*)&fn_80093924, &index);
    ((igObjectVt2*)item)->v0x074(arg, (void*)index);
    fn_800F77D4(self->_34, (Ref*)item);
    return item;
}

extern "C" void fn_800FD4C4(Owner* self) {
    fn_800F791C(self->_34, (Ref*)lbl_80239590);
}

extern "C" void fn_800FD4F4(Owner* self, void* arg) {
    if (self->_3C != 0) {
        Manager* manager = self->_34;
        if (lbl_80239358 == 0 || !(lbl_80239358->_flags & 4))
            fn_8008A43C();
        Entry* entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_80239358)]];
        ((igObjectVt3*)entry->_14)->v0x05C(self->_3C, manager->_10->_10, manager);
        if (lbl_802395D0 == 0 || !(lbl_802395D0->_flags & 4))
            fn_80094CA0();
        entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_802395D0)]];
        ((igObjectVt3*)entry->_14)->v0x05C(self->_3C, manager->_10->_10, manager);
    } else {
        fn_800FD42C(self, (char*)self + 0x64);
    }
    if (self->_18 != 0) {
        /* Retail passes in r4 the pointer set up for the fn_800FD42C call
         * above (self+0x64); it is never stored again before this call. */
        ((igObjectVt3*)self)->v0x074((char*)self + 0x64, self->_10, self->_14);
    }
    Pair pair = ((PairVt*)self)->s05C();
    Ref150* ref = self->_150;
    ref->_14 = pair.second;
    ref->_10 = pair.first;
    Manager* manager = self->_34;
    igS32 slot = ref->_0A + manager->_44[ref->_08];
    Entry* entry = (Entry*)manager->_10->_10[slot];
    appendPtr((Array*)entry, ref);
    fn_800F7BCC(manager, entry, slot);
    fn_8013614C(self, arg);
}

extern "C" void fn_800FD6EC(Owner* self, void* unused, void* first, void* second) {
    (void)unused; /* r4 is never read in retail */
    Array* array = self->_F0;
    igS32 count = array->_08;
    if (count < array->_0C)
        array->_08 = count + 1;
    else
        fn_800282F4(array, count + 1, 8);
    Pair* pair = (Pair*)((char*)array->_10 + count * 8);
    pair->second = second;
    pair->first = first;
}

extern "C" void fn_800FD764(Owner* self, void* arg) {
    fn_800FD4C4(self);
    if (self->_18 != 0)
        ((igObjectVt0*)self)->v0x078();
    Manager* manager = self->_34;
    Ref150* ref = self->_150;
    igS32 slot = ref->_0A + manager->_44[ref->_08];
    Entry* entry = (Entry*)manager->_10->_10[slot];
    if (entry->_1C != 0)
        entry->_1C(entry->_10[entry->_08 - 1], manager->_30);
    entry->_08--;
    fn_800F7BCC(manager, entry, slot);
    fn_80136150(self, arg);
}

extern "C" igS32 fn_800FD840(Owner* self) {
    Array* array = self->_F0;
    igS32 count = array->_08;
    array->_08 = count - 1;
    return count;
}

extern "C" igS32 fn_800FD854(KeyObj** first, KeyObj** second) {
    char* name1 = (*first)->_08;
    if (name1 == 0)
        name1 = lbl_801FC674;
    char* name2 = (*second)->_08;
    if (name2 == 0)
        name2 = lbl_801FC674;
    return strcmp(name1, name2);
}

extern "C" void fn_800FD8AC(Owner* self, void* keyArg, void* valueArg) {
    KeyObj* key = (KeyObj*)fn_8006AF4C(0);
    fn_8006A5D0(key, keyArg);
    fn_8006A798(key);
    KeyObj* keyRef = key;
    igS32 found = fn_80028924(self->_104, &keyRef, fn_800FD854);
    igObject* result;
    if (found < 0) {
        KeyObj* inserted = key;
        addRefObject((igObject*)key);
        igS32 at = fn_800289FC(self->_104, &inserted, fn_800FD854);
        fn_800286D8(self->_104, at, 1, (void**)&inserted);
        igObject* made = fn_8011D55C(0);
        igObject* madeRef = made;
        addRefObject(made);
        fn_800286D8(self->_108, at, 1, (void**)&madeRef);
        releaseHeld(made);
        result = made;
    } else {
        result = (igObject*)self->_108->_10[found];
    }
    fn_8005B9F8(result, valueArg);
    releaseHeld((igObject*)key);
}

extern "C" igObject* fn_800FD9FC(Owner* self, void* keyArg) {
    KeyObj* key = (KeyObj*)fn_8006AF4C(0);
    fn_8006A5D0(key, keyArg);
    fn_8006A798(key);
    KeyObj* keyRef = key;
    igS32 found = fn_80028924(self->_104, &keyRef, fn_800FD854);
    if (found < 0)
        return 0; /* retail does not release the key on this path */
    Array* stack = (Array*)self->_108->_10[found];
    igS32 last = stack->_08 - 1;
    igObject* popped = (igObject*)stack->_10[last];
    releaseObject(popped);
    fn_800288A4(stack, last);
    stack->_10[stack->_08] = 0;
    if (stack->_08 == 0) {
        releaseObject((igObject*)self->_104->_10[found]);
        fn_800288A4(self->_104, found);
        self->_104->_10[self->_104->_08] = 0;
        releaseObject((igObject*)self->_108->_10[found]);
        fn_800288A4(self->_108, found);
        self->_108->_10[self->_108->_08] = 0;
    }
    releaseHeld((igObject*)key);
    return popped;
}

extern "C" void* fn_800FDBB0(Owner* self, void* keyArg) {
    KeyObj* key = (KeyObj*)fn_8006AF4C(fn_8005A8B4(self));
    fn_8006A5D0(key, keyArg);
    fn_8006A798(key);
    if (key->_0C == 0) {
        releaseObject((igObject*)key);
        return 0;
    }
    KeyObj* keyRef = key;
    igS32 found = fn_80028924(self->_104, &keyRef, fn_800FD854);
    if (found < 0) {
        releaseObject((igObject*)key);
        return 0;
    }
    Array* stack = (Array*)self->_108->_10[found];
    void* top = stack->_10[stack->_08 - 1];
    releaseObject((igObject*)key);
    return top;
}

extern "C" igS32 fn_800FDCE0(void* self, BitsetArg* arg) {
    Array* values = arg->_1C;
    /* Retail indexes the bit words at byte offset ((i >> 3) & ~3) into the
     * storage at +0x10 of the _20 object, i.e. words[i >> 5]. */
    igU32* words = (igU32*)arg->_20->_10;
    igS32 count = values != 0 ? values->_08 : 0;
    for (igS32 i = 0; i < count; i++) {
        if ((1U << (i & 31)) & words[i >> 5]) {
            igS32 result = fn_80136080(self, values->_10[i]);
            if (result == 1)
                return 0;
            if (result == 2)
                return 2;
        }
    }
    return 0;
}

extern "C" igS32 fn_800FDD9C(Owner* self, CurveArg* arg) {
    if (arg->_14 & 0x20)
        return 0;
    Pair pair = ((PairVt*)self)->s05C();
    fn_80119898(arg, pairTime(pair));
    return fn_800FF100(self, arg);
}

extern "C" igS32 fn_800FDE10(Owner* self, CurveArg* arg) {
    if (arg->_14 & 0x20)
        return 0;
    Pair pair = ((PairVt*)self)->s05C();
    fn_8011A52C(arg, pairTime(pair));
    fn_800F77D4(self->_34, self->_EC);
    igS32 result = fn_800FF100(self, arg);
    fn_800F787C(self->_34, self->_EC);
    return result;
}

extern "C" igS32 fn_800FDEA8(Owner* self, CurveArg* arg) {
    igF32 in[3];
    in[0] = arg->_4C;
    in[1] = arg->_50;
    in[2] = arg->_54;
    Manager* manager = self->_34;
    Entry* entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_80239590)]];
    void* proto = entryValue(entry);
    if (arg->_14 & 0x20)
        return 0;
    igF32 out[3];
    fn_800AD8E4(out, in, (char*)proto + 0xC);
    igF32 dist = out[0] * out[0] + out[1] * out[1] + out[2] * out[2];
    if (dist > lbl_801E7B50)
        dist = sqrtRetail(dist);
    if (dist <= arg->_58 || arg->_48 == 3) {
        fn_8011BF54(arg, lbl_801E7B68);
    } else if (dist >= arg->_5C) {
        fn_8011BF54(arg, lbl_801E7B50);
    } else {
        igF32 t = (arg->_5C - dist) / (arg->_5C - arg->_58);
        switch (arg->_48) {
        case 0:
            fn_8011BF54(arg, t);
            break;
        case 1:
            fn_8011BF54(arg, t * t);
            break;
        case 2:
            if (t > lbl_801E7B50)
                t = sqrtRetail(t);
            fn_8011BF54(arg, t);
            break;
        }
    }
    return fn_800FF100(self, arg);
}

/* Copy the prototype into a fresh pool item (or run its v0x074), register
 * it with the manager and make it the current item. Returns the item data
 * pointer at copyOffset. */
static void* finishPoolItem(ModeSelf* self, Manager* manager, void* item, igS32 copyOffset,
                            void* proto, bool useV58, igS16 shortIndex, igS32 poolIndex) {
    if (useV58)
        ((igObjectVt2*)item)->v0x058((void*)(igS32)shortIndex, (void*)poolIndex);
    if (proto != 0)
        fn_800A67F4((char*)item + copyOffset, (char*)self + 0x20, proto);
    else
        ((igObjectVt*)item)->v0x074((char*)self + 0x20);
    Ref* ref = (Ref*)item;
    igS32 slot = ref->id.short8[1] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[slot];
    appendPtr((Array*)entry, item);
    fn_800F7BCC(manager, entry, slot);
    addRefObject((igObject*)item);
    releaseObject(self->_64);
    self->_64 = (igObject*)item;
    return (char*)item + copyOffset;
}

static void* lastValue(Entry* entry) {
    return entry->_08 != 0 ? entry->_10[entry->_08 - 1] : 0;
}

extern "C" void* fn_800FE118(ModeSelf* self, PoolHolder* holder) {
    Pair pair = ((PairVt*)holder)->s05C();
    ((igObjectVt3*)self)->v0x090(pairTime(pair));
    Manager* manager = holder->_34;
    igS32 mode = self->_60;
    if (mode < 9 && mode == 0) {
        Entry* entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_80239590)]];
        void* protoObj = lastValue(entry);
        void* proto = protoObj != 0 ? (char*)protoObj + 0xC : 0;
        igS32 poolIndex;
        void* item = poolAlloc(holder->_48, (void*)&fn_80093924, &poolIndex);
        return finishPoolItem(self, manager, item, 0xC, proto, false, 0, poolIndex);
    }
    if (mode >= 9 && mode < 0x11) {
        igS16 shortIndex = (igS16)(mode - 9);
        Entry* entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_80239738)] + shortIndex];
        void* protoObj = lastValue(entry);
        igS32 offset = metaIndex(lbl_8023973C);
        void* proto = protoObj != 0 ? (char*)protoObj + 0xC : 0;
        igS32 poolIndex;
        void* item = poolAlloc(holder->_54, (void*)&fn_8009A3FC, &poolIndex);
        return finishPoolItem(self, manager, item, offset, proto, true, shortIndex, poolIndex);
    }
    {
        igS16 shortIndex = (igS16)(mode - 1);
        Entry* entry = (Entry*)manager->_10->_10[manager->_44[metaIndex(lbl_802397B0)] + shortIndex];
        void* protoObj = lastValue(entry);
        igS32 offset = metaIndex(lbl_802397B4);
        void* proto = protoObj != 0 ? (char*)protoObj + offset : 0;
        igS32 poolIndex;
        void* item = poolAlloc(holder->_50, (void*)&fn_8009BEF8, &poolIndex);
        return finishPoolItem(self, manager, item, offset, proto, true, shortIndex, poolIndex);
    }
}

extern "C" igS32 fn_800FE6E4(void* unused, ModeSelf* modeHolder, Owner* owner) {
    (void)unused; /* r3 is never read in retail */
    igS32 mode = modeHolder->_60;
    Manager* manager = owner->_34;
    igS32 result2 = fn_801362B8(owner, modeHolder);
    igS32 shortIndex = 0;
    igMetaObject* meta;
    if (mode < 9 && mode == 0) {
        meta = lbl_80239590;
    } else if (mode >= 9 && mode < 0x11) {
        shortIndex = mode - 9;
        meta = lbl_80239738;
    } else {
        shortIndex = mode - 1;
        meta = lbl_802397B0;
    }
    igS32 slot = shortIndex + manager->_44[metaIndex(meta)];
    Entry* entry = (Entry*)manager->_10->_10[slot];
    if (entry->_1C != 0)
        entry->_1C(entry->_10[entry->_08 - 1], manager->_30);
    entry->_08--;
    fn_800F7BCC(manager, entry, slot);
    return result2 == 2 ? 2 : 0;
}
