// main_rel unit .text 0x225FCC-0x226194
// fn_1_22607C (re)creates the timer object lbl_1_bss_5F654 and registers
// fn_1_225FCC as a callback on lbl_1_bss_5F0E4; the callback type checks both
// objects, calls vtable 0x64 on the target and draws it with fn_1_226634.
#include "rel/twins.h"

struct Ref225 {
    u32 f0;    // 0x00
    u32 refs;  // 0x04
};

struct Obj225 {
    u8 pad0[0x24];
    u32 state; // 0x24
};

typedef void (*VtInt)(void*, s32);
typedef void (*VtIntInt)(void*, s32, s32);

extern "C" {
extern void* lbl_8023F728;
extern Obj225* lbl_1_bss_5F0E4;
extern void* lbl_1_bss_5F654;
extern u8 fn_8005A5AC(void* obj, void* meta);
extern void* fn_8004E1C0();
extern void* fn_8013FA4C(void* pool);
extern void* fn_80100948(void* pool);
extern void fn_800590E4(void* obj);
extern void fn_801361BC(void* object, void* arg, void* callback);
extern void fn_1_2232AC();
extern void fn_1_226634(void* self, void* info);
}

static inline void release225(void* p) {
    Ref225* r = (Ref225*)p;
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

static inline void* cast225(void* obj, void* meta) {
    if (obj != 0 && fn_8005A5AC(obj, meta)) {
        return obj;
    }
    return 0;
}

extern "C" s32 fn_1_225FCC(void* info, void* target) {
    info = cast225(info, lbl_8023F728);
    target = cast225(target, lbl_1_bss_5F0E4);
    (*(VtIntInt*)(*(char**)target + 0x64))(target, 12, 0);
    fn_1_226634(target, info);
    return 0;
}

extern "C" void fn_1_22607C() {
    void* pool = fn_8004E1C0();
    release225(lbl_1_bss_5F654);
    lbl_1_bss_5F654 = fn_8013FA4C(pool);
    (*(VtInt*)(*(char**)lbl_1_bss_5F654 + 0x50))(lbl_1_bss_5F654, 0x1234);

    void* h = fn_80100948(fn_8004E1C0());
    if (lbl_1_bss_5F0E4 == 0 || (lbl_1_bss_5F0E4->state & 4) == 0) {
        fn_1_2232AC();
    }
    fn_801361BC(h, lbl_1_bss_5F0E4, (void*)fn_1_225FCC);
    release225(h);
    h = 0;
}
