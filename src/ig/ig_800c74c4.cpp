// Engine unit .text 0x800C74C4..0x800C75F4 (fn_800C74C4): the field setup of
// one class. It reads the class meta object from lbl_8023AA10, asks it for
// the field count n (fn_80056B18), then adds the fields n+1..n+8 with their
// names, types and defaults from the string table lbl_8020D648. The default
// object of the last field is the cached meta lbl_8023AA08 (created through
// fn_800575B0 on the first call). Ends with the field list fn_80056738.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

struct FieldDefault {
    igU8 _00[0x34];
    igU8 _34;
    igU8 _35[0x38 - 0x35];
    void* _38;
};

extern "C" {
extern igMetaObject* lbl_8023AA08;
extern igMetaObject* lbl_8023AA10;
extern char lbl_8020D648[];
void* fn_80056674(igMetaObject* meta, igS32 index);
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, void* names, igS32 count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 first);
void fn_80069550(void* field, const char* name);
void fn_80071A18(void* field, igS32 value);
void fn_80045A94(void* field, igS32 value);
void* fn_800575B0(void* context);
}

extern "C" void fn_800C74C4(void) {
    igMetaObject* meta = lbl_8023AA10;
    char* base = lbl_8020D648;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 9);
    fn_80069550(fn_80056674(meta, n + 1), base + 0x138);
    fn_80071A18(fn_80056674(meta, n + 2), 1);
    fn_80071A18(fn_80056674(meta, n + 3), 4);
    fn_80071A18(fn_80056674(meta, n + 5), 1);
    FieldDefault* last = (FieldDefault*)fn_80056674(meta, n + 6);

    if (lbl_8023AA08 == 0)
        lbl_8023AA08 = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    last->_38 = lbl_8023AA08;
    last->_34 = 1;
    fn_80045A94(fn_80056674(meta, n + 8), -1);
    fn_80056738(meta, base + 0xCC, base + 0xF0, base + 0x114, n);
}
