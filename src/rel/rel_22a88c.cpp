// REL unit .text 0x22A88C..0x22AA6C: fn_1_22A88C (drops the owned refs at
// +0x18/+0x28/+0x2C/+0x64/+0x68, then fn_800CF36C) and fn_1_22AA2C (vtable
// slot 0x8C, then fn_80058A30). Equivalent: offsets from retail, vtable
// slots addressed by byte offset.
#include "rel/twins.h"

extern "C" {
void fn_800590E4(void* p);
void fn_800CF36C(void* self);
void fn_80058A30(void* self);
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

typedef void* (*VtCall0)(void* self);
typedef void (*VtCall1)(void* self, u32 a);

static void* vcall0(void* obj, u32 off) {
    return (*(VtCall0*)((char*)(*(void**)obj) + off))(obj);
}

static void vcall1(void* obj, u32 off, u32 a) {
    (*(VtCall1*)((char*)(*(void**)obj) + off))(obj, a);
}

// refcount at +4; the low 23 bits hit zero when the last reference goes
static void rc_release(void* p) {
    u32* refs = &FIELD(u32, p, 4);
    *refs -= 1;
    if ((*refs & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}

extern "C" void fn_1_22A88C(void* self) {
    void* owner = FIELD(void*, self, 0x30);
    if (owner != 0) {
        void* p = FIELD(void*, owner, 0x18);
        if (p != 0 && (p == FIELD(void*, self, 0x64) || p == FIELD(void*, self, 0x68))) {
            rc_release(p);
            FIELD(void*, owner, 0x18) = 0;
        }
    }

    if (FIELD(void*, self, 0x2C) != 0) {
        void* saved = FIELD(void*, self, 0x28);
        if (vcall0(FIELD(void*, self, 0x2C), 0xE8) == saved) {
            vcall1(FIELD(void*, self, 0x2C), 0xE0, 0);
        }
    }

    void* p64 = FIELD(void*, self, 0x64);
    if (p64 != 0) {
        vcall0(p64, 0xD8);
        p64 = FIELD(void*, self, 0x64);
        if (p64 != 0) {
            rc_release(p64);
        }
        FIELD(void*, self, 0x64) = 0;
    }

    void* p68 = FIELD(void*, self, 0x68);
    if (p68 != 0) {
        vcall0(p68, 0xD8);
        p68 = FIELD(void*, self, 0x68);
        if (p68 != 0) {
            rc_release(p68);
        }
        FIELD(void*, self, 0x68) = 0;
    }

    void* p28 = FIELD(void*, self, 0x28);
    if (p28 != 0) {
        rc_release(p28);
    }
    FIELD(void*, self, 0x28) = 0;
    fn_800CF36C(self);
}

extern "C" void fn_1_22AA2C(void* self) {
    vcall0(self, 0x8C);
    fn_80058A30(self);
}
