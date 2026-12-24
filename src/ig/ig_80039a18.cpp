// ig unit .text 0x80039A18-0x80039BB4: meta field table setup with callbacks hooked into two slots.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80069550(void* field, const char* name);
void fn_80031D30(void* field, const char* name);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_80039C10(void);
void fn_80039BB4(void);
void fn_80039B68(void);
extern void* lbl_80232F98;
extern char lbl_801F5CF0[];
}

extern "C" void fn_80039A18(void) {
    void* meta = lbl_80232F98;
    char* base = lbl_801F5CF0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x8, 8);
    fn_80069550(fn_80056674(meta, n), base + 0x110);
    void* f = fn_80056674(meta, n + 1);
    fn_80031D30(f, base + 0x108);
    *(void**)((char*)f + 0x34) = (void*)fn_80039C10;
    f = fn_80056674(meta, n + 2);
    fn_80031D30(f, base + 0x10C);
    *(void**)((char*)f + 0x34) = (void*)fn_80039BB4;
    *(igU8*)((char*)fn_80056674(meta, n + 3) + 0x26) = 0;
    fn_80045A94(fn_80056674(meta, n + 4), 0x100000);
    fn_80045A94(fn_80056674(meta, n + 5), 0x100000);
    fn_80045A94(fn_80056674(meta, n + 6), 0x1000);
    *(igU8*)((char*)fn_80056674(meta, n + 7) + 0x26) = 0;
    fn_80056738(meta, base + 0xA8, base + 0xC8, base + 0xE8, n);
    *(void**)((char*)lbl_80232F98 + 0x3C) = (void*)fn_80039B68;
}
