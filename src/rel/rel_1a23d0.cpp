// REL unit .text 0x1A23D0..0x1A29F0 (fn_1_1A23D0): guarded by the global
// at lbl_1_bss_4C070. Pops three ref objects from the pools at
// lbl_1_bss_502AC+0x338/+0x34C/+0x360 (next slot, else the first entry
// whose refcount masked with 0x7FFFFF is 1), stores arg4/arg0 into the
// first object's +8/+0xC words, assigns global+0x60 and the first
// object into the second object's +8/+0xC ref slots, calls
// fn_80127974(third, second), finds the insertion position in the
// global+0x54 list by comparing fn_8013672C(elem, 0)+0xC/+8 against
// arg4, inserts (third, arg3, arg2, arg1) at pos..pos+3 through
// fn_800286D8, then releases the three locals.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores; the
// igRef locals are spelled out explicitly, so register allocation and
// scheduling differ (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800590E4(void* p);
void fn_80127974(void* a, void* b);
void* fn_8013672C(void* a, s32 b);
void fn_800286D8(void* list, s32 pos, s32 one, void* slot);
}

struct RefObj {
    u32 pad0;
    u32 refs;       // 0x04
    void* f8;       // 0x08 (word when plain)
    RefObj* fC;     // 0x0C (word when plain)
};

struct Pool {
    s32 capacity;     // 0x00
    s32 index;        // 0x04
    u8 pad8[4];
    RefObj** array;   // 0x0C
};

struct Pools {
    u8 pad0[0x338];
};

struct Global {
    u8 pad0[0x54];
    void* f54;     // 0x54 list
    u8 pad58[8];
    RefObj* f60;   // 0x60
};

extern "C" {
extern Global* lbl_1_bss_4C070;
extern Pools* lbl_1_bss_502AC;
}

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs = o->refs - 1;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

static inline void assignRef(RefObj** slot, RefObj* nv) {
    if (nv != 0) {
        nv->refs = nv->refs + 1;
    }
    releaseRef(*slot);
    *slot = nv;
}

static inline RefObj* popPool(Pool* pool) {
    RefObj* result = 0;
    s32 idx = pool->index;
    if (idx < pool->capacity) {
        pool->index = idx + 1;
        result = pool->array[idx];
        if (result != 0) {
            result->refs = result->refs + 1;
        }
    } else {
        for (s32 i = 0; i < pool->capacity; i++) {
            RefObj* e = pool->array[i];
            if ((s32)(e->refs & 0x7FFFFF) == 1) {
                if (e != 0) {
                    e->refs = e->refs + 1;
                }
                result = e;
                break;
            }
        }
    }
    return result;
}

struct List {
    u8 pad0[8];
    s32 f8;        // 0x08
    u8 padC[4];
    void* array;   // 0x10
};

struct KeyObj {
    u8 pad0[0xC];
    void* fC;  // 0x0C
};

struct KeyHolder {
    u8 pad0[8];
    s32 f8;  // 0x08
};

extern "C" void fn_1_1A23D0(s32 arg0, RefObj* arg1, RefObj* arg2, RefObj* arg3, s32 arg4) {
    if (lbl_1_bss_4C070 != 0) {
        Pools* pools = lbl_1_bss_502AC;
        Pool* poolA = pools != 0 ? (Pool*)((char*)pools + 0x338) : 0;
        RefObj* a = popPool(poolA);
        *(s32*)&a->f8 = arg4;
        *(s32*)&a->fC = arg0;
        Pool* poolB = pools != 0 ? (Pool*)((char*)pools + 0x34C) : 0;
        RefObj* b = popPool(poolB);
        assignRef((RefObj**)&b->f8, lbl_1_bss_4C070->f60);
        assignRef(&b->fC, a);
        Pool* poolC = pools != 0 ? (Pool*)((char*)pools + 0x360) : 0;
        RefObj* c = popPool(poolC);
        fn_80127974(c, b);
        List* list = (List*)lbl_1_bss_4C070->f54;
        s32 pos = 0;
        s32 off = 0;
        while (pos < list->f8) {
            void* elem = *(void***)((char*)list->array + off);
            KeyObj* ko = (KeyObj*)fn_8013672C(elem, 0);
            s32 key = ((KeyHolder*)ko->fC)->f8;
            if (!(key < arg4)) {
                break;
            }
            pos += 4;
            off += 0x10;
        }
        RefObj* slotC = c;
        if (slotC != 0) {
            slotC->refs = slotC->refs + 1;
        }
        fn_800286D8(list, pos, 1, &slotC);
        RefObj* slot3 = arg3;
        if (slot3 != 0) {
            slot3->refs = slot3->refs + 1;
        }
        fn_800286D8(list, pos + 1, 1, &slot3);
        RefObj* slot2 = arg2;
        if (slot2 != 0) {
            slot2->refs = slot2->refs + 1;
        }
        fn_800286D8(list, pos + 2, 1, &slot2);
        RefObj* slot1 = arg1;
        if (slot1 != 0) {
            slot1->refs = slot1->refs + 1;
        }
        fn_800286D8(list, pos + 3, 1, &slot1);
        releaseRef(c);
        releaseRef(b);
        releaseRef(a);
    }
}
