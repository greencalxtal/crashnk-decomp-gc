// ig unit .text 0x80117C74-0x80118020
// Field registration (seven fields) and the temporary-probe creator of one
// class.

#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
}

/* A registered meta field: only the bytes this unit writes. */
struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    void* _34; /* a function, or a flag byte for reference fields */
    void* _38; /* meta object of a reference field */
};

/* Meta object of the referenced class, looked up on first use. */
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" {
extern igMetaObject* lbl_80240950;
extern char lbl_80219160[];
extern void* lbl_80232AB0;
extern igMetaObject* lbl_80240A60;
extern const igF32 lbl_801E7C68;
void fn_80045A94(void* field, igS32 value);
void fn_8003A1D4(void* field, igF32 value);
void fn_800ADC60(void* field, const igF32* v);
}

extern "C" void fn_80117C74() {
    igMetaObject* meta = lbl_80240950;
    char* desc = lbl_80219160;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x14, 7);
    Field* f = (Field*)fn_80056674(meta, n);
    f->_38 = cached(lbl_80232AB0);
    *(igU8*)&f->_34 = 1;
    f = (Field*)fn_80056674(meta, n + 1);
    f->_38 = cached(*(void**)&lbl_80240A60);
    f->_26 = 0;
    f = (Field*)fn_80056674(meta, n + 2);
    fn_80045A94(f, -1);
    f->_26 = 0;
    f = (Field*)fn_80056674(meta, n + 3);
    fn_8003A1D4(f, lbl_801E7C68);
    f->_26 = 0;
    f = (Field*)fn_80056674(meta, n + 4);
    fn_8003A1D4(f, lbl_801E7C68);
    f->_26 = 0;
    f = (Field*)fn_80056674(meta, n + 5);
    igF32 v[3];
    v[0] = lbl_801E7C68;
    v[1] = lbl_801E7C68;
    v[2] = lbl_801E7C68;
    fn_800ADC60(f, v);
    f = (Field*)fn_80056674(meta, n + 6);
    f->_38 = cached(lbl_80232AB0);
    fn_80056738(meta, desc + 0x84, desc + 0xA0, desc + 0xBC, n);
}

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];
extern "C" char lbl_802192C4[];
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

struct Probe {
    void* vtable;     /* 0x00 */
    igU32 refCount;   /* 0x04 */
    igStringRef name; /* 0x08 */
    igObject* _0C;
    igObject* _10;
    igU8 _14[8];
    igObject* _1C;
    igU8 _20[4];
};

extern "C" void* fn_80117E6C() {
    Probe* p = (Probe*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        p->vtable = __vt__13igNamedObject;
        p->name._p = 0;
        p->vtable = lbl_80219D14;
        p->_0C = 0;
        p->_10 = 0;
        p->vtable = lbl_80218990;
        p->_1C = 0;
        p->vtable = lbl_802192C4;
    }
    void* result = *(void**)((igU8*)p + lbl_802329D0->_390);
    if (p) {
        p->vtable = lbl_802192C4;
        p->vtable = lbl_80218990;
        releaseRef(p->_1C);
        p->vtable = lbl_80219D14;
        releaseRef(p->_10);
        releaseRef(p->_0C);
        p->vtable = __vt__13igNamedObject;
        p->name.~igStringRef();
        __dl__8igObjectFPv(p);
    }
    return result;
}
