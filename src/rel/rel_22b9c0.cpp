// REL unit .text 0x22B9C0..0x22BA80: fn_1_22B9C0. Allocates a 0x38-byte
// igObject, constructs it, zeroes its members at +0x8/+0xC/+0x10/+0x1C/
// +0x20/+0x24/+0x2C/+0x30, sets the final vtable, reads the meta pointer at
// obj + ctx->0x390 and calls fn_1_22BA80(obj, 1). Intermediate vtable stores
// are dead and not repeated. Shortcut: NULL allocation returns 0 (retail reads
// address 0 + offset).
#include "rel/twins.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_1_22BA80(void* obj, s32 mode);
extern void* lbl_802329D0;
extern char lbl_1_data_3375C[];
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

extern "C" void* fn_1_22B9C0() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    void* meta = 0;
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        FIELD(u32, obj, 0x8) = 0;
        FIELD(u32, obj, 0xC) = 0;
        FIELD(u32, obj, 0x10) = 0;
        FIELD(u32, obj, 0x1C) = 0;
        FIELD(u32, obj, 0x20) = 0;
        FIELD(u32, obj, 0x24) = 0;
        FIELD(u32, obj, 0x2C) = 0;
        FIELD(u32, obj, 0x30) = 0;
        FIELD(void*, obj, 0) = (void*)lbl_1_data_3375C;
        u32 off = FIELD(u32, lbl_802329D0, 0x390);
        meta = FIELD(void*, obj, off);
    }
    fn_1_22BA80(obj, 1);
    return meta;
}
