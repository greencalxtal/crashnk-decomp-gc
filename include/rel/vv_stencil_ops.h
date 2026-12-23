#ifndef REL_VV_STENCIL_OPS_H
#define REL_VV_STENCIL_OPS_H

// Views of the objects the SsManager methods (REL .text 0x230F80..0x2321F8)
// touch. Names are placeholders.
#include "rel/vv_stencil.h"

struct SsDeletable {
    virtual ~SsDeletable();  // vtable 0x08
};

struct SsSkin {
    u8 pad0[0xF8];
    void** f0F8;  // 0xF8
};

struct SsHostList {
    u8 pad0[0x24];
    s32 count;            // 0x24
    SsDeletable** items;  // 0x28
};

struct SsHost : SsDeletable {
    u8 pad4[0x10 - 4];
    SsHostList* f10;  // 0x10
    void* f14;        // 0x14
    u8 pad18[0x20 - 0x18];
    SsSkin* f20;      // 0x20 (deleted through the same vtable slot)
};

extern "C" {
void* fn_1_253160(void* a, void* b);
void fn_1_23C880(void* obj, void* item);
}

static inline int ssFind(const SsManager* self, const void* key) {
    for (int i = 0; i < self->arr.size; i++) {
        if (self->arr.data[i].obj == key) return i;
    }
    return -1;
}

#endif
