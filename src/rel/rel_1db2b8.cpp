// REL unit .text 0x1DB2B8..0x1DB4C0 (VV rendering: hooks the class's override
// of a method and the override itself).
//
// Type and member names are local placeholders: only offsets and call targets
// are verified from retail.
#include "rel/vv_smoke_ref.h"

typedef unsigned long long u64;

struct Meta {
    u8 pad0[0x8];
    s32 index;        // 0x08
    u8 pad0C[0x14];
    u8* list;         // 0x20 (unused here)
    u32 state;        // 0x24
};

typedef u64 (*GetTimeFn)(void* self);
typedef void (*SetTimeFn)(void* self, u64 t);
typedef void* (*UpdateFn)(void* self, void* obj);

extern "C" {
extern Meta* lbl_1_bss_53BAC;
extern Meta* lbl_80242120;
extern void* lbl_1_bss_84C0;
extern UpdateFn lbl_1_bss_53F00;
Rt* fn_80100948(int zero);
void fn_1_1DAEAC();
void fn_8012FF28();
void fn_801361BC(Rt* method, Meta* meta, void* fn);
u8 fn_8005A5AC(void* obj, Meta* meta);
void* fn_1_1DB3A0(u8* self, u8* obj);

void fn_1_1DB2B8() {
    Ref h;
    h.p = fn_80100948(0);
    if (lbl_1_bss_53BAC == 0 || (lbl_1_bss_53BAC->state & 4) == 0) fn_1_1DAEAC();
    fn_801361BC(h.p, lbl_1_bss_53BAC, (void*)fn_1_1DB3A0);
    if (lbl_80242120 == 0 || (lbl_80242120->state & 4) == 0) fn_8012FF28();
    // h->[0x1C]->[0x10] is a table indexed by the meta's method index
    u8* table = *(u8**)(*(u8**)((u8*)h.p + 0x1C) + 0x10);
    lbl_1_bss_53F00 = ((UpdateFn*)table)[lbl_80242120->index];
}

// Runs the saved method with the object's time set from the global frame count
// (microseconds), then restores the old time and flag.
void* fn_1_1DB3A0(u8* self, u8* obj) {
    u8* cast = (obj && fn_8005A5AC(obj, lbl_1_bss_53BAC)) ? obj : 0;
    u8 flag = self[0x18];
    u64 old = ((GetTimeFn)(*(void***)self)[0x5C / 4])(self);
    u32 t = *(u32*)(*(u8**)(*(u8**)((u8*)lbl_1_bss_84C0 + 4) + 0xC));
    u64 now = (u64)t * 1000000;
    self[0x18] = 1;
    ((SetTimeFn)(*(void***)self)[0x60 / 4])(self, now);
    *(u64*)(cast + 0x58) = now;
    void* result = lbl_1_bss_53F00(self, obj);
    ((SetTimeFn)(*(void***)self)[0x60 / 4])(self, old);
    self[0x18] = flag;
    return result;
}
}
