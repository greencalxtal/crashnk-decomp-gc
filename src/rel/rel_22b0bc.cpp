// REL unit .text 0x22B0BC..0x22B270: fn_1_22B0BC. Allocates a 0x28-byte
// igObject, constructs it, reads the meta pointer stored at
// obj + ctx->0x390, then tears the object down (refcounted members at
// +0x1C/+0x10/+0xC, a counted array at +0x8) and deletes it. Returns the meta
// pointer. Intermediate vtable stores after __ct__ are dead and not repeated.
// Shortcut: a NULL allocation returns 0 here; retail reads from address 0.
#include "rel/twins.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* chunk);
void fn_800590E4(void* p);
extern void* lbl_802329D0;
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_3360C[];
extern char lbl_80218EC0[];
extern char lbl_80219D14[];
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

static void rc_release(void* p) {
    u32* refs = &FIELD(u32, p, 4);
    *refs -= 1;
    if ((*refs & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}

static void rc_release_opt(void* p) {
    if (p != 0) {
        rc_release(p);
    }
}

extern "C" void* fn_1_22B0BC() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (obj == 0) {
        return 0;
    }
    __ct__8igObjectFv(obj);
    FIELD(u32, obj, 0x8) = 0;
    FIELD(u32, obj, 0xC) = 0;
    FIELD(u32, obj, 0x10) = 0;
    FIELD(u32, obj, 0x1C) = 0;
    FIELD(void*, obj, 0) = (void*)lbl_1_data_3360C;

    u32 off = FIELD(u32, lbl_802329D0, 0x390);
    void* meta = FIELD(void*, obj, off);

    FIELD(void*, obj, 0) = (void*)lbl_80218EC0;
    rc_release_opt(FIELD(void*, obj, 0x1C));
    FIELD(void*, obj, 0) = (void*)lbl_80219D14;
    rc_release_opt(FIELD(void*, obj, 0x10));
    rc_release_opt(FIELD(void*, obj, 0xC));
    FIELD(void*, obj, 0) = (void*)lbl_1_data_1E2F8;

    void* arr = FIELD(void*, obj, 0x8);
    if (arr != 0) {
        u32 n = FIELD(u32, arr, -4) - 1;
        FIELD(u32, arr, -4) = n;
        if (n == 0) {
            fn_8006BD54(FIELD(void*, arr, -8), (char*)arr - 8);
        }
    }
    __dl__8igObjectFPv(obj);
    return meta;
}
