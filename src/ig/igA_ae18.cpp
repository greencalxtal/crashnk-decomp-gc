// Engine unit .text 0x8005AE18..0x8005AF84: binds an owner object and
// installs the matching interned name, or the default one (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802333A8;
extern char lbl_801FA860[];
void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* block, void* header);
}

static inline void ensurePool() {
    if (!lbl_802333A8) {
        void* table = fn_80046988(0x10);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
}

static inline void releaseString(char* s) {
    if (!s)
        return;
    igStringHeader* h = (igStringHeader*)(s - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block, h);
}

extern "C" void fn_8005AE18(void* self, igObject* other) {
    if (other)
        other->addRef();
    igObject* old = *(igObject**)((char*)self + 0x1C);
    if (old)
        old->release();
    *(igObject**)((char*)self + 0x1C) = other;
    if (other) {
        char* name = *(char**)((char*)other + 0x1C);
        ensurePool();
        char* s = (char*)fn_800468DC(lbl_802333A8, name);
        releaseString(*(char**)((char*)self + 0x20));
        *(char**)((char*)self + 0x20) = s;
    } else {
        ensurePool();
        char* s = (char*)fn_800468DC(lbl_802333A8, lbl_801FA860);
        releaseString(*(char**)((char*)self + 0x20));
        *(char**)((char*)self + 0x20) = s;
    }
}
