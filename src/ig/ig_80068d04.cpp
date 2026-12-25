// ig unit .text 0x80068D04-0x80068EDC: string-array field helpers. fn_80068D04
// reads and fn_80068D84 writes self+0x3C serialised strings (igA_80069550);
// fn_80068E0C resets the field's slots to the interned empty string.
#include "ig/ig_types.h"

struct StrObj {
    void* vt;  // 0
    int ref;   // 4
};

struct CountedStr;

extern "C" {
extern void* lbl_802333A8;
void* fn_80046988(igU32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* table, void* key);
void fn_8006BD54(void* p, void* chunk);
igU32 fn_80069688(void* self, void** out, CountedStr* cs, void* unused, igU8 flag);
int fn_800698E4(void* self, void** src, char* buf, void* unused, igU8 flag);
}

static void ensureTable() {
    if (lbl_802333A8 == 0) {
        void* mem = fn_80046988(16);
        if (mem != 0)
            mem = fn_8004679C(mem);
        lbl_802333A8 = mem;
    }
}

static void releaseStr(void* s) {
    StrObj* h = (StrObj*)((char*)s - 8);
    if (--h->ref == 0)
        fn_8006BD54(h->vt, h);
}

static void setSlot(void** slot, void* s) {
    if (*slot != 0)
        releaseStr(*slot);
    *slot = s;
}

extern "C" int fn_80068D04(void* self, void** out, char* buf, void* unused, igU8 flag) {
    char* start = buf;
    int i;
    for (i = 0; i < *(int*)((char*)self + 0x3C); out++, i++)
        buf += fn_80069688(self, out, (CountedStr*)buf, unused, flag);
    return (int)(buf - start);
}

extern "C" int fn_80068D84(void* self, void** src, char* buf, void* unused, igU8 flag) {
    char* start = buf;
    for (int i = 0; i < *(int*)((char*)self + 0x3C); src++, i++)
        buf += fn_800698E4(self, src, buf, unused, flag);
    return (int)(buf - start + 3) & ~3;
}

extern "C" void fn_80068E0C(void* self, char* obj) {
    if (*(igU8*)((char*)self + 0x35) != 0) {
        void** slot = (void**)(obj + *(int*)((char*)self + 8));
        for (int i = 0; i < *(int*)((char*)self + 0x3C); slot++, i++) {
            ensureTable();
            setSlot(slot, fn_800468DC(lbl_802333A8, 0));
        }
    }
}
