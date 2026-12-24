// ig unit .text 0x80039FD0-0x8003A05C: meta field init with one flag set.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232FD0;
extern char lbl_801F6028[];
}

extern "C" void fn_80039FD0(void) {
    void* meta = lbl_80232FD0;
    char* base = lbl_801F6028;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
