// REL unit .text 0x1BB4C4..0x1BB508 + 0x1BB508..0x1BBAF8 +
// 0x1BBAF8..0x1BBBE8:
//   fn_1_1BB4C4(arg0, arg1): byte at arg0+0x24 = arg1; fires
//     fn_8014F1B4(arg0, &{2, 0, lbl_80242864}, 0, 2, arg0) (retail
//     leaves the data register as the incoming pass-through).
//   fn_1_1BB508(arg0, arg1): pops three refs from the pools at
//     lbl_1_bss_502AC+0x1BC/+0xE0/+0x1D0, stores arg0+0x10 at
//     third+0xC and (arg1 ? 1 : -1) at third+0x10, calls
//     fn_1_1A5C84 on addref'd copies of the three, assigns the first
//     into arg0+0x34 (arg1) or arg0+0x30, releases the three locals.
//   fn_1_1BBAF8(arg0, arg1, arg2): mode switch on
//     *(lbl_1_bss_28B0+0x60) picks (size, count) pairs
//     (10: 0x44C00/0x1AE, 2: 0x10E000/0x32FA, 6: 0x89800/0x1036,
//     default 0/0) for fn_1_1B1AC4; byte 1 at lbl_1_bss_4D0F1,
//     allocates 0x6C through fn_1_1B8D58 and constructs it with
//     fn_1_1A3D74 when non-null, stores it at arg0+0x10, calls
//     fn_1_1A4628(obj, arg1, arg2), byte 0 at lbl_1_bss_4D0F1.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;

extern "C" {
extern s32 lbl_80242864;
extern u8 lbl_1_bss_4D0F1;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_502AC;
void fn_8014F1B4(void* obj, void* ev, s32 a, s32 b, void* data);
void fn_800590E4(void* p);
void fn_1_1A5C84(void** a, void** b, void** c, void** d);
void fn_1_1B1AC4(s32 a, s32 b);
void* fn_1_1B8D58(s32 size);
void* fn_1_1A3D74(void* a);
void fn_1_1A4628(void* a, s32 b, s32 c);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Pool {
    s32 capacity;     // 0x00
    s32 index;        // 0x04
    u8 pad8[4];
    RefObj** array;   // 0x0C
};

struct Pools {
    u8 pad0[0xE0];
};

struct Entry508 {
    u32 pad0;
    u32 refs;     // 0x04
    u8 pad8[4];
    void* fC;     // 0x0C
    s32 f10;      // 0x10
};

struct Holder508 {
    u8 pad0[0x10];
    void* f10;  // 0x10
    u8 pad14[0x1C];
    RefObj* f30;  // 0x30
    RefObj* f34;  // 0x34
};

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs = o->refs - 1;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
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

extern "C" void fn_1_1BB4C4(char* arg0, s8 arg1) {
    *(u8*)(arg0 + 0x24) = arg1;
    s32 ev[3];
    ev[0] = 2;
    ev[1] = 0;
    ev[2] = lbl_80242864;
    fn_8014F1B4(arg0, ev, 0, 2, arg0);
}

extern "C" void fn_1_1BB508(Holder508* arg0, u8 arg1) {
    Pools* pools = (Pools*)lbl_1_bss_502AC;
    RefObj* first = popPool(pools != 0 ? (Pool*)((char*)pools + 0x1BC) : 0);
    RefObj* second = popPool(pools != 0 ? (Pool*)((char*)pools + 0xE0) : 0);
    Entry508* third = (Entry508*)popPool(pools != 0 ? (Pool*)((char*)pools + 0x1D0) : 0);
    third->fC = arg0->f10;
    third->f10 = (arg1 != 0) ? 1 : -1;
    RefObj* sp14 = first;
    if (sp14 != 0) {
        sp14->refs = sp14->refs + 1;
    }
    RefObj* sp10 = second;
    if (sp10 != 0) {
        sp10->refs = sp10->refs + 1;
    }
    RefObj* spC = (RefObj*)third;
    if (spC != 0) {
        spC->refs = spC->refs + 1;
    }
    RefObj* sp8 = 0;
    fn_1_1A5C84((void**)&sp14, (void**)&sp10, (void**)&spC, (void**)&sp8);
    releaseRef(sp8);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    if (arg1 != 0) {
        if (first != 0) {
            first->refs = first->refs + 1;
        }
        releaseRef(arg0->f34);
        arg0->f34 = first;
    } else {
        if (first != 0) {
            first->refs = first->refs + 1;
        }
        releaseRef(arg0->f30);
        arg0->f30 = first;
    }
    releaseRef((RefObj*)third);
    releaseRef(second);
    releaseRef(first);
}

struct HolderAF8 {
    u8 pad0[0x10];
    void* f10;  // 0x10
};

extern "C" void fn_1_1BBAF8(HolderAF8* arg0, s32 arg1, s32 arg2) {
    s32 mode = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
    s32 size = 0;
    s32 count = 0;
    switch (mode) {
    case 10:
        size = 0x44C00;
        count = 0x1AE;
        break;
    case 2:
        size = 0x10E000;
        count = 0x32FA;
        break;
    case 6:
        size = 0x89800;
        count = 0x1036;
        break;
    }
    fn_1_1B1AC4(size, count);
    lbl_1_bss_4D0F1 = 1;
    void* obj = fn_1_1B8D58(0x6C);
    if (obj != 0) {
        obj = fn_1_1A3D74(obj);
    }
    arg0->f10 = obj;
    fn_1_1A4628(obj, arg1, arg2);
    lbl_1_bss_4D0F1 = 0;
}
