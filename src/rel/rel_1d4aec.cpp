// REL unit .text 0x1D4AEC..0x1D6350 (VV rendering: six class registrations).
//
// Six classes (one ctor-chain "instantiate" function each, a meta-object
// registration, a singleton accessor, meta field registration where the class
// has fields). Meta registration shape: fn_80057157 hands the class's
// getMetaObject function to the registry; getMetaObject builds the meta
// object through fn_80057240 into a refcounted handle.
// Class names (strings at .data 0x27B48..) are not decoded here: the strings
// stay in the retail .data (extern symbols), so only code is reproduced.
// Type, member and helper names are local placeholders: only offsets,
// vtable addresses and call targets are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
Rt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* p, void* chunk);
void fn_80057158(void (*getMeta)(void*));
}

// Refcounted handle: copy and assignment add a reference, the destructor
// releases it.
struct Ref {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    Ref() { p = 0; }
    Ref(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
    }
    Ref& operator=(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
        return *this;
    }
    ~Ref() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

extern "C" Ref fn_80057240(int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

// Member handle inside objects (destroyed through the object's inline
// destructor chain).
struct RefT {
    Rt* p;
    // The weak deleting destructor mwcc emits for this class is never
    // called (the handle only lives inside objects); it must still resolve.
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~RefT() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

// String handle: the pointer is 8 bytes past a header {data, refcount}.
struct StrDeep {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrDeep() {
        if (p) {
            Rt* h = fn_1_19FE2C(this);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};
struct StrFlat {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrFlat() {
        if (p) {
            Rt* h = (Rt*)(p - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};

struct Glob {
    u8 pad0[0x390];
    s32 off;
};
extern Glob* lbl_802329D0;

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_27EEC[];
extern void* lbl_1_data_27E64[];
extern void* lbl_1_data_27DDC[];
extern void* lbl_1_data_28094[];
extern void* lbl_1_data_2811C[];
extern void* __vt__10igDataList[];
extern void* lbl_1_data_27D88[];
extern void* lbl_1_data_27D34[];

// ---- instantiate: allocate, construct, read one member, destroy ----

template <class S>
struct ChainA : ObjBase {
    S s;
    ChainA() {
        vt = lbl_1_data_1E2F8;
        s.p = 0;
    }
    ~ChainA() { vt = lbl_1_data_1E2F8; }
};
template <class S>
struct ChainB : ChainA<S> {
    RefT r1, r2;
    ChainB() {
        this->vt = lbl_80219D14;
        r1.p = 0;
        r2.p = 0;
    }
    ~ChainB() { this->vt = lbl_80219D14; }
};
template <class S>
struct ChainC : ChainB<S> {
    u32 pad14, pad18;
    RefT r3;
    ChainC() {
        this->vt = lbl_80218990;
        r3.p = 0;
    }
    ~ChainC() { this->vt = lbl_80218990; }
};

struct Cls3Deep : ChainC<StrDeep> {
    u32 pad20;
    Cls3Deep() { vt = lbl_1_data_27EEC; }
    ~Cls3Deep() { vt = lbl_1_data_27EEC; }
};
struct Cls1 : Cls3Deep {
    Cls1() { vt = lbl_1_data_27E64; }
    ~Cls1() { vt = lbl_1_data_27E64; }
};
struct Cls2 : Cls3Deep {
    Cls2() { vt = lbl_1_data_27DDC; }
    ~Cls2() { vt = lbl_1_data_27DDC; }
};
struct Cls3 : ChainC<StrFlat> {
    u32 pad20;
    Cls3() { vt = lbl_1_data_27EEC; }
    ~Cls3() { vt = lbl_1_data_27EEC; }
};
struct Cls5 : ChainC<StrFlat> {
    u32 pad20, pad24;
    RefT r28;
    u32 pad2C, pad30, pad34, pad38, pad3C;
    RefT r40;
    u32 pad44, pad48, pad4C, pad50, pad54;
    Cls5() {
        vt = lbl_1_data_28094;
        r28.p = 0;
        r40.p = 0;
    }
    ~Cls5() { vt = lbl_1_data_28094; }
};
struct Cls6 : ChainC<StrFlat> {
    Cls6() { vt = lbl_1_data_2811C; }
    ~Cls6() { vt = lbl_1_data_2811C; }
};

struct Cls4 : ObjBase {
    u32 pad8, padC, pad10;
    Cls4() {
        vt = __vt__10igDataList;
        vt = lbl_1_data_27D88;
        vt = lbl_1_data_27D34;
    }
};


#define INSTANTIATE(name, T)                                       \
    s32 name() {                                                   \
        T* p = new T;                                              \
        s32 r = *(s32*)((char*)p + lbl_802329D0->off);             \
        delete p;                                                  \
        return r;                                                  \
    }

// The unit's statics start at retail .bss 0x53060: 0x80 bytes that nothing in
// .text reads, then the 12 bytes of floats (float_statics.h). The code also
// reaches the start-up guard of metaOnce() and the class pointers through
// this symbol, which is how mwcc pools the file's statics; the object is
// only the first 0x80 bytes of the pool.
struct Pool53060 {
    u8 pad0[0x165];
    u8 flag;    // 0x165
    s8 guard;   // 0x166
    u8 pad167[5];
    Rt* slots[0x80];    // 0x16C
};
u8 lbl_1_bss_53060[0x80];
extern Rt* lbl_1_bss_531CC;
extern Rt* lbl_1_bss_531D0;
extern Rt* lbl_1_bss_531D4;
extern Rt* lbl_1_bss_531EC;
extern u8 lbl_1_bss_531F0[];
extern Rt* lbl_1_bss_53260;
extern Rt* lbl_1_bss_53290;
extern char lbl_1_data_27B48[];
extern char lbl_1_data_27B5C[];
extern char lbl_1_data_27B70[];
extern char lbl_1_data_27BA8[];
extern char lbl_1_data_27BB8[];
extern char lbl_1_data_27BC0[];
extern char lbl_1_data_27BCC[];
extern char lbl_1_data_27D28[];

// First use of the meta registry in this TU: a static local with a guard.
static inline void metaOnce(Pool53060* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" {
void fn_1_1D4CF8();
void fn_1_1D4D20(Ref* out);
Rt* fn_1_1D4E64();
Rt* fn_1_1D4EB8();
s32 fn_1_1D4B20();
s32 fn_1_1D4EC8();
void fn_1_1D50A0();
void fn_1_1D50C8(Ref* out);
Rt* fn_1_1D520C();
s32 fn_1_1D5260();
void fn_1_1D5414();
void fn_1_1D543C(Ref* out);
Rt* fn_1_1D5588();
void fn_1_1D55DC(void* meta);
void fn_1_1D5714();
void fn_1_1D573C(Ref* out);
Rt* fn_1_1D5888();
void fn_1_1D58DC(void* meta);
s32 fn_1_1D5694();
s32 fn_1_1D59B4();
void fn_1_1D5BD4();
void fn_1_1D5BFC(Ref* out);
Rt* fn_1_1D5D58();
void fn_1_1D5DAC(void* meta);
void fn_1_1D5EE4();
s32 fn_1_1D5F04();
void fn_1_1D60B8();
void fn_1_1D60E0(Ref* out);
Rt* fn_1_1D622C();
void fn_1_1D6280();
void fn_1_1D7BBC();
void fn_1_1D7C58();
Rt* fn_1_E9364();
Rt* fn_1_1887C8();
void igGroup_getMetaObject(Ref* out);
void igDataList_getMetaObject(Ref* out);
void fn_800281F0(void* a, s32 b, s32 c);
s32 fn_80056B18(void* meta, const char* name);
u32 fn_80056688(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
u8* fn_80056674(void* meta, s32 idx);
void fn_800565F4(void* meta, s32 idx, void* obj);
void* fn_800561D8(void* meta, s32 arg);
u32 fn_800575B0(u32 x);
void* fn_8005A4DC(u32 a, int n);
void fn_8006D7D4();
}
extern u32 lbl_80233838;
extern u32 lbl_80233B44;
extern u32 lbl_80239990;

#define GET_META(fname, SLOT, PARENT, PSLOT, ACC, NAME, SIZE, INST, FIELDS, A14, A18)          \
    void fname(Ref* out) {                                                                      \
        Pool53060* pool = (Pool53060*)lbl_1_bss_53060;                                                     \
        metaOnce(pool);                                                                         \
        Ref b = fn_80057240(0, (void*)&pool->slots[SLOT], (void*)PARENT, (void*)PSLOT,         \
                            (void*)ACC, NAME, SIZE, (void*)INST, 0, (void*)FIELDS, (void*)A14, \
                            (void*)A18);                                                        \
        *out = b;                                                                               \
    }

// Singleton accessor (twin group of fn_1_17A7A0): creates the meta object
// unless its slot holds one whose state bit 2 is set.
#define SINGLETON(fname, VAR, GETMETA)                                              \
    Rt* fname() {                                                                   \
        if (VAR == 0 || (((u32*)VAR)[9] & 4) == 0) {                                \
            fn_80057158((void (*)(void*))GETMETA);                                  \
        }                                                                           \
        return VAR;                                                                 \
    }

extern "C" {

void fn_1_1D4AEC() {
    fn_1_1D5414();
    fn_1_1D50A0();
    fn_1_1D4CF8();
    fn_1_1D5714();
    fn_1_1D5BD4();
    fn_1_1D60B8();
}

INSTANTIATE(fn_1_1D4B20, Cls1)
void fn_1_1D4CF8() { fn_80057158((void (*)(void*))fn_1_1D4D20); }
GET_META(fn_1_1D4D20, 0, fn_1_1D543C, fn_1_1D4EB8, fn_1_1D4E64, lbl_1_data_27B48, 0x24, fn_1_1D4B20, 0, 0, 0)
SINGLETON(fn_1_1D4E64, lbl_1_bss_531CC, fn_1_1D4D20)
Rt* fn_1_1D4EB8() { return lbl_1_bss_531D4; }

INSTANTIATE(fn_1_1D4EC8, Cls2)
void fn_1_1D50A0() { fn_80057158((void (*)(void*))fn_1_1D50C8); }
GET_META(fn_1_1D50C8, 1, fn_1_1D543C, fn_1_1D4EB8, fn_1_1D520C, lbl_1_data_27B5C, 0x24, fn_1_1D4EC8, 0, 0, 0)
SINGLETON(fn_1_1D520C, lbl_1_bss_531D0, fn_1_1D50C8)

INSTANTIATE(fn_1_1D5260, Cls3)
void fn_1_1D5414() { fn_80057158((void (*)(void*))fn_1_1D543C); }
GET_META(fn_1_1D543C, 2, igGroup_getMetaObject, fn_1_E9364, fn_1_1D5588, lbl_1_data_27B70, 0x24, fn_1_1D5260, fn_1_1D55DC, 0, 0)
SINGLETON(fn_1_1D5588, lbl_1_bss_531D4, fn_1_1D543C)


// Meta fields of class 3: "name" string slot and its type id.
void fn_1_1D55DC(void* meta) {
    char* str = lbl_1_data_27B48;
    void* m = lbl_1_bss_531D4;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x40, 1);
    fn_80056738(m, str + 0x54, str + 0x58, str + 0x5C, idx);
}

void* fn_1_1D5654(s32 arg) {
    fn_1_1D5714();
    return fn_800561D8(lbl_1_bss_531EC, arg);
}

INSTANTIATE(fn_1_1D5694, Cls4)

void fn_1_1D5714() { fn_80057158((void (*)(void*))fn_1_1D573C); }
GET_META(fn_1_1D573C, 8, igDataList_getMetaObject, fn_1_1887C8, fn_1_1D5888, lbl_1_data_27BA8, 0x14, fn_1_1D5694, fn_1_1D58DC, 0, 0)
SINGLETON(fn_1_1D5888, lbl_1_bss_531EC, fn_1_1D573C)


struct List {
    u8 pad0[8];
    u32* items;     // 0x08
    s32 count;      // 0x0C
};
static inline s32 findHash(List* list, u32 hash) {
    s32 n = list->count;
    u32* items = list->items;
    for (s32 i = 0; i < n; i++) {
        if (items[i] == hash) {
            return i;
        }
    }
    return -1;
}

// Meta fields of class 4: looks up the "_data" field and registers a
// 0x40-byte field descriptor for it.
void fn_1_1D58DC(void* meta) {
    void* m = lbl_1_bss_531EC;
    u32 hash = fn_80056688(m, lbl_1_data_27BB8);
    List* list = *(List**)((char*)m + 0x28);
    s32 idx = findHash(list, hash);
    u8* f = (u8*)fn_8005A4DC(hash, 1);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    *(u32*)(f + 0x3C) = lbl_80233B44;
    *(u32*)(f + 0x38) = 0;
    *(void**)(f + 0x1C) = lbl_1_bss_531F0;
    fn_800565F4(m, idx, f);
}

INSTANTIATE(fn_1_1D59B4, Cls5)

void fn_1_1D5BD4() { fn_80057158((void (*)(void*))fn_1_1D5BFC); }
GET_META(fn_1_1D5BFC, 37, igGroup_getMetaObject, fn_1_E9364, fn_1_1D5D58, lbl_1_data_27BCC, 0x58, fn_1_1D59B4, fn_1_1D5DAC, fn_1_1D5EE4, lbl_1_data_27BC0)
SINGLETON(fn_1_1D5D58, lbl_1_bss_53260, fn_1_1D5BFC)

// Meta fields of class 5: three fields (two typed through lazily created
// ids) and the field table.
void fn_1_1D5DAC(void* meta) {
    char* str = lbl_1_data_27B48;
    void* m = lbl_1_bss_53260;
    s32 idx = fn_80056B18(m, str);
    fn_800566BC(m, str + 0x90, 0xB);
    u8* f = fn_80056674(m, idx + 2);
    if (lbl_80233838 == 0) lbl_80233838 = fn_800575B0(*(u32*)((char*)lbl_802329D0 + 0x34));
    *(u32*)(f + 0x38) = lbl_80233838;
    *(u16*)(fn_80056674(m, idx + 7) + 0x14) = 4;
    f = fn_80056674(m, idx + 8);
    if (lbl_80239990 == 0) lbl_80239990 = fn_800575B0(*(u32*)((char*)lbl_802329D0 + 0x34));
    *(u32*)(f + 0x38) = lbl_80239990;
    *(u8*)(fn_80056674(m, idx + 10) + 0x26) = 0;
    fn_80056738(m, str + 0x15C, str + 0x188, str + 0x1B4, idx);
}

void fn_1_1D5EE4() { fn_1_1D7BBC(); }

INSTANTIATE(fn_1_1D5F04, Cls6)

void fn_1_1D60B8() { fn_80057158((void (*)(void*))fn_1_1D60E0); }
GET_META(fn_1_1D60E0, 49, igGroup_getMetaObject, fn_1_E9364, fn_1_1D622C, lbl_1_data_27D28, 0x20, fn_1_1D5F04, 0, fn_1_1D6280, 0)
SINGLETON(fn_1_1D622C, lbl_1_bss_53290, fn_1_1D60E0)

void fn_1_1D6280() { fn_1_1D7C58(); }

Rt* fn_1_1D62A0() { return lbl_1_bss_531EC; }
Rt* fn_1_1D62B0() { return lbl_1_bss_531D0; }
Rt* fn_1_1D62C0() { return lbl_1_bss_531CC; }
Rt* fn_1_1D62D0() { return lbl_1_bss_531D4; }
s32 fn_1_1D62E0() { return 0x58; }

void fn_1_1D62E8(s32* list) {
    if (list[3] > list[2]) fn_800281F0(list, list[2], 0x58);
}

}

#include "rel/float_statics.h"
