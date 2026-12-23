// REL unit .text 0x1E8FEC..0x1E94E8: vvDBGeometryAttr meta field registration
// and its methods, which forward to the two buffered geometry attributes.
#include "rel/vv_dbgeom.h"
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58950;
extern u32 lbl_8023ADA8;
extern char lbl_1_data_2A498[];
void* fn_8005A8B4(void* self);
Rt* fn_800DE390(void* pool);
void fn_800D84C8(Rt* dst, u32 dstIndex, Rt* src, u32 srcIndex, u32* value);
void fn_8008E8B8(DBGeom* self, void* ctx);
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1E8FEC();
#pragma opt_propagation reset

extern "C" Rt* fn_1_1E90B8(DBGeom* self, void* a, void* b, void* c, void* d);

extern "C" Rt* fn_1_1E9238(DBGeom* self, void* a, void* b, void* c, void* d);

extern "C" void fn_1_1E92BC(DBGeom* self, void* lock, s32 a);

extern "C" void fn_1_1E92FC(DBGeom* self, void* lock, s32 a);

struct Buffer1E933C {
    u8 pad0[0xC];
    u32 count;  // +0x0C
};

// Copies buffer `index` (-1: the current one) into the other buffer.
extern "C" void fn_1_1E933C(DBGeom* self, s32 index) {
    if (index == -1) index = lbl_1_bss_58960;
    Rt* src = (Rt*)self->buffer[index];
    Rt* dst = (Rt*)self->buffer[(index + 1) & 1];
    u32 value = *self->buffer[0]->format();
    for (u32 i = 0; i < ((Buffer1E933C*)src)->count; i++) {
        fn_800D84C8(dst, i, src, i, &value);
    }
    dbAssign(&self->current, (Rt*)dbCurrent(self));
}

extern "C" void fn_1_1E9438() {
    lbl_1_bss_58960 = (lbl_1_bss_58960 + 1) & 1;
}

extern "C" void fn_1_1E9454(DBGeom* self, void* ctx);
