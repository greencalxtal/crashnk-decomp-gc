// Engine unit .text 0x80054A14..0x80054B20: constructor of the igObject-derived
// class whose vtable is lbl_801F9E10: runs the base constructor, clears the
// members and installs the empty interned name (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9E10[];
extern void* lbl_802333A8;
void fn_800589A4(void* self);
void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
}

extern "C" void* fn_80054A14(void* self) {
    fn_800589A4(self);
    *(void**)self = (void*)lbl_801F9E10;
    *(void**)((char*)self + 0xC) = 0;
    *(void**)((char*)self + 0x18) = 0;
    *(void**)((char*)self + 8) = 0;
    *(igU8*)((char*)self + 0x25) = 0;
    *(igS16*)((char*)self + 0x12) = 0;
    *(void**)((char*)self + 0x20) = 0;
    *(void**)((char*)self + 0x1C) = 0;
    if (!lbl_802333A8) {
        void* table = fn_80046988(0x10);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    char* s = (char*)fn_800468DC(lbl_802333A8, 0);
    char* old = *(char**)((char*)self + 0xC);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *(char**)((char*)self + 0xC) = s;
    *(void**)((char*)self + 0x18) = 0;
    *(void**)((char*)self + 0x30) = 0;
    *(igU8*)((char*)self + 0x24) = 0;
    *(igU8*)((char*)self + 0x27) = 0;
    *(igU8*)((char*)self + 0x28) = 0;
    *(igU8*)((char*)self + 0x29) = 0;
    *(igU8*)((char*)self + 0x2A) = 0;
    *(igU8*)((char*)self + 0x2B) = 1;
    *(igU8*)((char*)self + 0x2C) = 2;
    *(igU8*)((char*)self + 0x26) = 1;
    return self;
}
