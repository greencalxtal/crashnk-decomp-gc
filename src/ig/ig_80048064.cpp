// ig unit .text 0x80048064-0x800480F0
// Engine unit: field setup of a class (fn_80048064).
#include "ig/ig_twins.h"

extern "C" {
extern void* lbl_802333E8;
extern char lbl_801F7F50[];
void* fn_80056674(void* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(void* meta);
void fn_80045A94(void* field, igS32 value);
}

extern "C" void fn_80048064() {
    void* meta = lbl_802333E8;
    char* base = lbl_801F7F50;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
