// Engine unit .text 0x8001E258..0x8001E83C: engine exit. Releases the objects
// registered after start-up, then the meta system itself (1 function). Retail
// name unknown; it keeps its fn_ symbol. Flags: cflags_engine in
// configure.py, lowered to optimization level 1.
//
// EQUIVALENT: same translation unit shape as igA_1d258.cpp.

#include "ig/ig_object.h"

#pragma optimization_level 1
#pragma peephole on

#define FIELD(p, type, off) (*(type*)((char*)(p) + (off)))

#define V(n) virtual void v##n();
/* The object a module returns for its meta class. */
class Module {
public:
    V(0) V(1) V(2) V(3) V(4) V(5) V(6)
    virtual void vf_024();
    V(8) V(9) V(10) V(11) V(12) V(13)
    virtual void vf_040();
};
/* The global at lbl_802334F8. */
class Host {
public:
    V(0) V(1) V(2) V(3) V(4)
    virtual void vf_01C(int value);
    V(6) V(7) V(8)
    virtual void vf_02C();
    V(10)
    virtual void vf_034();
};
#undef V

struct ObjectList : public igObject {
    igObject** data; /* 0x08 */
    igS32 count;     /* 0x0C */
};

struct String {
    char* _p;
    String() : _p(0) {}
    ~String() {
        if (_p) {
            igStringHeader* h = (igStringHeader*)(_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

struct Self {
    igU8 _00;        /* cleared once the registered objects are gone */
    igS32 _04;       /* first object registered by this instance */
    igS32 _08;       /* first entry of lbl_802335F0 to release */
    igS32 _0C;       /* end of the registered objects */
    igS32 _10;       /* end of the lbl_802335F0 entries */
    igU8 _14;
    ObjectList* _18; /* every registered meta object */
    char _1C[0x24 - 0x1C];
    ObjectList* _24;
    char _28[0x2C - 0x28];
    igObject* _2C;
    void* _30;
};

extern "C" {
extern void* lbl_802334E0;
extern void* lbl_802334E4;
extern Host* lbl_802334F8;
extern ObjectList* lbl_802335F0;
extern void* lbl_80233618;
extern void* lbl_802333A8;
extern char lbl_801F0BE8[]; /* class name of the first meta class kept to the end */
extern char lbl_801F0D08[]; /* "igObjectRefMetaField" */

int strcmp(const char* a, const char* b);
void* memcpy(void* dst, const void* src, unsigned long size);

void fn_80039420(int value);
Module* fn_800569A0(void* meta);
unsigned long fn_8004B34C(void* memory);
void* fn_8004B0E8(unsigned long size);
void fn_8004B2E0(void* memory);
void fn_80045F98(void* list, int count);
int fn_80056B18(void* meta);
void* fn_80056674(void* meta, int index);
void fn_80054CEC(void* field, String* out);
void fn_800564E0(void* meta, void* name);
void fn_8001E1E4(void* meta, int start, int end);
void fn_8001E15C(void* meta);
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
void fn_8004683C(void* table, int value);
void fn_8006F950();
}

/* Releases the fields a meta class adds to its parent's. */
inline void releaseOwnFields(void* meta) {
    int end = fn_80056B18(meta);
    fn_8001E1E4(meta, fn_80056B18(FIELD(meta, void*, 0x38)), end);
}

extern "C" void fn_8001E258(Self* self) {
    int i;

    lbl_802334E0 = self->_30;
    lbl_802334E4 = self->_30;
    int count = self->_24->count;
    for (i = 0; i < count; i++)
        self->_24->data[i]->release();
    self->_24->release();
    fn_80039420(0);
    self->_2C->release();
    for (i = self->_08; i < self->_10; i++)
        lbl_802335F0->data[i]->release();

    for (i = self->_0C - 1; i >= 0; i--) {
        void* meta = self->_18->data[i];
        Module* module = fn_800569A0(meta);
        if (module) {
            module->vf_040();
            module->vf_024();
            FIELD(meta, igObject*, 0x34)->release();
            FIELD(meta, igObject*, 0x34) = 0;
        }
    }
    if (lbl_802334F8)
        lbl_802334F8->vf_034();
    for (i = self->_0C - 1; i >= self->_04; i--)
        self->_18->data[i]->release();
    self->_00 = 0;

    /* Truncate the list to the objects that were there before. */
    ObjectList* list = self->_18;
    int first = self->_04;
    unsigned long capacity = 0;
    if (list->data)
        capacity = fn_8004B34C(list->data) >> 2;
    if (first >= (int)capacity)
        fn_80045F98(list, first);
    list->count = first;

    FIELD(lbl_80233618, igS32, 0x3C) = 0;
    for (i = 0; i < self->_08; i++)
        lbl_802335F0->data[i]->release();
    lbl_802335F0->release();

    /* The meta classes release each other, so work from a private copy of
     * the pointer array. */
    void* meta30 = 0;
    void* meta29 = 0;
    igObject** data = self->_18->data;
    int total = self->_18->count;
    unsigned long bytes = fn_8004B34C(data);
    void** copy = (void**)fn_8004B0E8(bytes);
    memcpy(copy, data, bytes);
    self->_18->release();

    for (i = 0; i < total; i++) {
        void* meta = copy[i];
        for (int j = 0; j < fn_80056B18(meta); j++) {
            String value;
            fn_80054CEC(fn_80056674(meta, j), &value);
        }
    }
    for (i = total - 1; i > 2; i--) {
        igObject* meta = (igObject*)copy[i];
        if (strcmp(FIELD(meta, char*, 0x1C), lbl_801F0BE8) != 0 &&
            strcmp(FIELD(meta, char*, 0x1C), lbl_801F0D08) != 0) {
            fn_800564E0(meta, 0);
            meta->release();
        } else if (strcmp(FIELD(meta, char*, 0x1C), lbl_801F0BE8) == 0) {
            meta30 = meta;
        } else {
            meta29 = meta;
        }
    }

    void* meta2 = copy[2];
    void* meta1 = copy[1];
    void* meta0 = copy[0];
    releaseOwnFields(meta30);
    fn_8001E1E4(meta29, 22, 24);
    releaseOwnFields(meta2);
    releaseOwnFields(meta1);
    fn_8001E1E4(meta0, 0, fn_80056B18(meta0));
    fn_8001E15C(meta2);
    fn_8001E15C(meta1);
    fn_8001E15C(meta0);
    fn_8001E15C(meta30);
    fn_8001E15C(meta29);

    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    fn_8004683C(lbl_802333A8, 1);
    fn_8004B2E0(copy);
    self->_14 = 0;
    if (lbl_802334F8) {
        lbl_802334F8->vf_02C();
        if (lbl_802334F8)
            lbl_802334F8->vf_01C(1);
        lbl_802334F8 = 0;
    }
    fn_8006F950();
}
