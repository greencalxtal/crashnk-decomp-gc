// Engine unit .text 0x8005E598..0x8005E698: records a named value on a new
// entry and appends it to the owner's list (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802333A8;
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
void* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
void* fn_8005EC4C(void*);
void fn_80057B94(void* obj, void* a);
void fn_8005B9F8(void* list, void* value);
void fn_8006BD54(void* block, void* chunk);
}

struct Entry : igObject {
    igU8  _08[4];
    char* _0C;
    void* _10;
};

extern "C" void fn_8005E598(void* self, void* a, const char* b, void* value) {
    Entry* entry = (Entry*)fn_8005EC4C(fn_8005A8B4(self));
    fn_80057B94(entry, a);
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    char* text = (char*)fn_800468DC(lbl_802333A8, b);
    if (entry->_0C) {
        igStringHeader* h = (igStringHeader*)(entry->_0C - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    entry->_0C = text;
    entry->_10 = value;
    fn_8005B9F8(*(void**)((char*)self + 0xC), entry);
    if (entry)
        entry->release();
}
