//@ group: fn_1_220DC0
//@ reference: fn_1_220DC0
// 412 B, 2 copies. Item removal: takes the first item of self->0x20's array
// (addRef), ensures the global registry (calls fn_1_1E8E0C when it is missing
// or its +0x24 bit 2 is clear), and tries fn_8005A5AC(item, registry). On hit
// it releases the item through the registry; on miss it creates a key with
// fn_1_1E8B78(0), hands it to fn_1_1E94E8, drains the container (release each
// tail item, shrink, clear the slot) and registers the key. Both temporaries
// are released at the end.
#include "rel/twins.h"

struct Eq220DC0Ref {
    u32 f0;     // 0x00
    u32 refs;   // 0x04
};

struct Eq220DC0Mid {
    u32 f0;     // 0x00
    u32 f4;     // 0x04
    s32 f8;     // 0x08 count
    u32 fC;     // 0x0C
    u32* f10;   // 0x10 items
};

struct Eq220DC0Self {
    u8 pad0[0x20];
    Eq220DC0Mid* f20;   // 0x20
};

struct Eq220DC0Global {
    u8 pad0[0x24];
    u32 f24;            // 0x24 flags
};

extern "C" {
extern void ${s1}();
extern Eq220DC0Global* ${s2};
extern void ${s3}();
extern u8 ${s4}(void* a, void* b);
extern void* ${s5}(int v);
extern void ${s6}(void* a, void* b);
extern void ${s7}(void* obj);
extern void ${s8}(void* list, int index);
extern void ${s9}(void* list, void* item);
}

static void eq220dc0_release(Eq220DC0Ref* r) {
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s7}(r);
        }
    }
}

extern "C" void ${name}(Eq220DC0Self* self) {
    ${s1}();
    Eq220DC0Ref* tmp = (Eq220DC0Ref*)self->f20->f10[0];
    if (tmp != 0) {
        tmp->refs = tmp->refs + 1;
    }
    if (${s2} == 0 || (${s2}->f24 & 4) == 0) {
        ${s3}();
    }
    if (${s4}(tmp, ${s2}) != 0) {
        if (tmp != 0) {
            ${s4}(tmp, ${s2});
        }
    } else {
        void* key = ${s5}(0);
        ${s6}(key, self->f20->f10);
        Eq220DC0Mid* mid = self->f20;
        while (mid->f8 != 0) {
            Eq220DC0Ref* e = (Eq220DC0Ref*)mid->f10[mid->f8 - 1];
            eq220dc0_release(e);
            ${s8}(mid, mid->f8 - 1);
            mid->f10[mid->f8] = 0;
            mid = self->f20;
        }
        ${s9}(mid, key);
        eq220dc0_release((Eq220DC0Ref*)key);
    }
    eq220dc0_release(tmp);
}
