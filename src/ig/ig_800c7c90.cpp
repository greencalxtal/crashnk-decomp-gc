// ig unit .text 0x800C7C90-0x800C7D1C (fn_800C7C90): registers the field table of
// the meta object in lbl_8023AA48 (index, two name lists, one field).
#include "ig/ig_types.h"

extern "C" void* lbl_8023AA48;
extern "C" char lbl_8020D908[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_800566BC(void* meta, const char* name, int n);
extern "C" void fn_80069550(void* field, const char* name);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);

extern "C" void fn_800C7C90() {
    void* meta = lbl_8023AA48;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8020D908 + 0x20, 2);
    fn_80069550(fn_80056674(meta, idx), lbl_8020D908 + 0x50);
    fn_80056738(meta, lbl_8020D908 + 0x38, lbl_8020D908 + 0x40, lbl_8020D908 + 0x48, idx);
}
