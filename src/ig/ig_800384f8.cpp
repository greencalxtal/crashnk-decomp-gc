// ig unit .text 0x800384F8-0x80038658: find an entry in meta's table, build a new object and register it.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
igU32 fn_80056688(void* meta, const char* name);
void fn_80069550(void* field, const char* name);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_800565F4(void* meta, igS32 index, void* field, igS32 flag);
void* fn_8004E1C0(void);
void* fn_8005DC80(void* pool);
void fn_80054B30(void* self, const char* a, const char* b, igS32 c, void* d);
extern void* lbl_80232F48;
extern char lbl_801F5840[];
extern char lbl_80232F4C[];
extern igU32 lbl_802337FC;
}

extern "C" void fn_800384F8(void) {
    void* meta = lbl_80232F48;
    char* base = lbl_801F5840;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 4);
    char* arr = *(char**)(*(char**)((char*)meta + 0x28) + 0x8);
    igS32 count = *(igS32*)(*(char**)((char*)meta + 0x28) + 0xC);
    igU32 want = fn_80056688(meta, base + 0x90);
    igS32 idx = -1;
    for (igS32 i = 0; i < count; ++i) {
        if (((igU32*)arr)[i] == want) {
            idx = i;
            break;
        }
    }
    char* obj = (char*)fn_8005DC80(fn_8004E1C0());
    fn_80054B30(obj, base + 0x90, lbl_80232F4C, 0x18, meta);
    *(igU32*)(obj + 0x38) = lbl_802337FC;
    *(igU8*)(obj + 0x26) = 0;
    *(char**)(obj + 0x1C) = lbl_80232F4C;
    fn_800565F4(meta, idx, obj, 0);
    fn_80069550(fn_80056674(meta, n), base + 0x98);
    fn_80069550(fn_80056674(meta, n + 1), base + 0xA4);
    char* f3 = (char*)fn_80056674(meta, n + 3);
    fn_80069550(f3, base + 0xAC);
    *(igU8*)(f3 + 0x26) = 0;
    fn_80056738(meta, base + 0x60, base + 0x70, base + 0x80, n);
}
