// ig unit .text 0x8010C580-0x8010CAEC: registers the environment map class
// fields.

#include "ig/ig_object.h"

/* Registered meta field: the members this unit writes. */
struct MetaField {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38; /* type of the referenced object */
};

struct Meta {
    igU8 _00[0x3C];
    void* _3C;
};

extern "C" {
extern void* lbl_802396E8;
extern void* lbl_802396C8;
extern void* lbl_80239688;
extern void* lbl_802392D8;
extern void* lbl_802396D8;
extern void* lbl_80239708;
extern void* lbl_80239350;
extern Meta* lbl_80240328;
extern char lbl_80217E50[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
MetaField* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);
void* fn_800575B0(void* pool);
void fn_8003A1D4(void* field, float value);
void* fn_8010CAEC();
}

static inline void* classMeta(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" void fn_8010C580() {
    Meta* meta = lbl_80240328;
    char* table = lbl_80217E50;
    igS32 index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x3C, 0x15);
    MetaField* f = fn_80056674(meta, index);
    f->_38 = classMeta(lbl_802396E8);
    f = fn_80056674(meta, index + 1);
    f->_38 = classMeta(lbl_802396C8);
    fn_8003A1D4(fn_80056674(meta, index + 3), 1.0f);
    f = fn_80056674(meta, index + 5);
    f->_38 = classMeta(lbl_80239688);
    fn_80056674(meta, index + 7)->_26 = 0;
    f = fn_80056674(meta, index + 8);
    f->_38 = classMeta(lbl_802392D8);
    f->_34 = 1;
    f->_26 = 0;
    f = fn_80056674(meta, index + 9);
    f->_38 = classMeta(lbl_802392D8);
    f->_34 = 1;
    f->_26 = 0;
    fn_80056674(meta, index + 10)->_26 = 0;
    fn_80056674(meta, index + 11)->_26 = 0;
    f = fn_80056674(meta, index + 12);
    f->_38 = classMeta(lbl_802396C8);
    f->_26 = 0;
    f = fn_80056674(meta, index + 13);
    f->_38 = classMeta(lbl_802396D8);
    f->_26 = 0;
    f = fn_80056674(meta, index + 14);
    f->_38 = classMeta(lbl_80239708);
    f->_26 = 0;
    f = fn_80056674(meta, index + 15);
    f->_38 = classMeta(lbl_802396D8);
    f->_26 = 0;
    f = fn_80056674(meta, index + 16);
    f->_38 = classMeta(lbl_80239708);
    f->_26 = 0;
    f = fn_80056674(meta, index + 17);
    f->_38 = classMeta(lbl_80239350);
    f->_26 = 0;
    f = fn_80056674(meta, index + 18);
    f->_38 = classMeta(lbl_802396C8);
    f->_26 = 0;
    f = fn_80056674(meta, index + 19);
    f->_38 = classMeta(lbl_802396D8);
    f->_26 = 0;
    f = fn_80056674(meta, index + 20);
    f->_38 = classMeta(lbl_80239708);
    f->_26 = 0;
    fn_80056738(meta, table + 0x238, table + 0x28C, table + 0x2E0, index);
    lbl_80240328->_3C = (void*)fn_8010CAEC;
}
