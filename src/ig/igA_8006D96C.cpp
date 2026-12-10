// Engine unit .text 0x8006D96C..0x8006DA74: register one engine meta field
// and install the per-index callback object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm (the first argument of fn_8005A4DC/fn_80072D28/
// fn_80045A94 is the previous call's return value, which stays in r3).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* field, igS32 count);
igU32 fn_80056688(void* meta, void* field);
void* fn_80056674(void* meta, igS32 index);
void fn_800565F4(void* meta, igS32 index, void* object);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 count);
void fn_80072D28(void* object, igS32 flag);
void fn_80045A94(void* field, igS32 flag);
void* fn_8005A4DC(igU32 value, igS32 flag);
extern void* lbl_80233B40;
extern igU8 lbl_80233B48[];
extern igU8 lbl_801FCB68[];
}

extern "C" void fn_8006D96C() {
    void* meta = lbl_80233B40;
    igS32 end = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801FCB68 + 0x1C, 1);
    igU32 value = fn_80056688(meta, lbl_801FCB68 + 0x38);
    void** list = *(void***)((char*)meta + 0x28);
    igS32 index = -1;
    igS32 count = *(igS32*)((char*)list + 0xC);
    void** items = *(void***)((char*)list + 8);
    if (count > 0) {
        igS32 i = 0;
        do {
            if (items[i] == (void*)value) {
                index = i;
                break;
            }
            ++i;
        } while (--count != 0);
    }
    void* object = fn_8005A4DC(value, 1);
    fn_80072D28(object, 1);
    *(void**)((char*)object + 0x1C) = lbl_80233B48;
    fn_800565F4(meta, index, object);
    void* field = fn_80056674(meta, end);
    fn_80045A94(field, 1);
    fn_80056738(meta, lbl_801FCB68 + 0x2C, lbl_801FCB68 + 0x30,
                 lbl_801FCB68 + 0x34, end);
}
