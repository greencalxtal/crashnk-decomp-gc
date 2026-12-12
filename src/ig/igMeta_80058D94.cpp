// Engine unit .text 0x80058D94..0x80058F80: registers the two fields of the
// object meta class (names "_refCount" and a second one) into the class at
// lbl_802336D8 (fn_80058D94).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_802336D8[];
extern char lbl_801FA778[];
extern char lbl_801FA784[];
extern igU32 lbl_802333A8;
}

extern "C" igU32 fn_80046988(igS32 size);
extern "C" igU32 fn_8004679C(void* self);
extern "C" char* fn_800468DC(igU32 pool, const char* value, ...);
extern "C" void* fn_80071A74(igS32 value);
extern "C" void fn_80071A18(void* field, igS32 value);
extern "C" void fn_80054C0C(void* self);
extern "C" void fn_80054CEC(void* self, void** value);
extern "C" void fn_800565AC(void* meta, void* field);

struct MetaField {
    igU8 _00[8];
    igS32 _08;      // +0x08
    igU8 _0C[0x1C - 0x0C];
    void* _1C;      // +0x1C
    igU8 _20[0x24 - 0x20];
    igU8 _24;       // +0x24
    igU8 _25;
    igU8 _26;       // +0x26
};

static char* intern(const char* value) {
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C((void*)pool);
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, value, &lbl_802333A8);
}

static void releaseString(char* p) {
    if (!p)
        return;
    igStringHeader* h = (igStringHeader*)(p - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block);
}

static void registerField(const char* name, igS32 nameOffset) {
    MetaField* field = (MetaField*)fn_80071A74(0);
    fn_80054C0C(field);
    field->_08 = 4;
    field->_1C = lbl_802336D8 + nameOffset;
    fn_80071A18(field, 0);
    char* spC = intern(name);
    fn_80054CEC(field, (void**)&spC);
    releaseString(spC);
    field->_26 = 0;
    field->_24 = 3;
    fn_800565AC(*(void**)(lbl_802336D8 + 0x124), field);
}

extern "C" void fn_80058D94(void) {
    registerField(lbl_801FA778, 0x128);
    registerField(lbl_801FA784, 0x12C);
}
