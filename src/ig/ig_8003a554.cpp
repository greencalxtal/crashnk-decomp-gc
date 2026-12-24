// ig unit .text 0x8003A554-0x8003A658: query a virtual object, intern its text into self+8.
#include "ig/ig_object.h"

extern "C" {
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
void fn_8006BD54(void* block, void* header);
void fn_800590E4(igObject* object);
extern char lbl_801FC674[];
extern igU32 lbl_802333A8;
}

static void releaseStr(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" void fn_8003A554(char* self, igS32 arg) {
    void* out = 0;
    ((void (*)(void*, void*, igS32))(*(void***)self)[0x50 / 4])(&out, self, arg);
    char* text = *(char**)((char*)out + 0x8);
    if (!text)
        text = lbl_801FC674;
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, text);
    releaseStr(*(char**)(self + 0x8));
    *(igU32*)(self + 0x8) = interned;
    if (out) {
        igS32 c = *(igS32*)((char*)out + 0x4) - 1;
        *(igS32*)((char*)out + 0x4) = c;
        if (!(c & 0x7FFFFF))
            fn_800590E4((igObject*)out);
    }
}
