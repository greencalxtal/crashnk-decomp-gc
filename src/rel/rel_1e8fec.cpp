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
extern "C" void fn_1_1E8FEC() {
    void* m = loadSlot(&lbl_1_bss_58950);
    char* str = lbl_1_data_2A498;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x1C, 1);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_8023ADA8);
    f->f40 = 2;
    fn_80056738(m, str + 0x2C, str + 0x30, str + 0x34, idx);
}
#pragma opt_propagation reset

extern "C" Rt* fn_1_1E90B8(DBGeom* self, void* a, void* b, void* c, void* d) {
    if (!self->buffer[0]) {
        void* pool = fn_8005A8B4(self);
        dbRelease((Rt*)self->buffer[0]);
        self->buffer[0] = (DBAttr*)fn_800DE390(pool);
    }
    Rt* result = self->buffer[0]->setup(a, b, c, d);
    if (!self->buffer[1]) {
        void* pool = fn_8005A8B4(self);
        dbRelease((Rt*)self->buffer[1]);
        self->buffer[1] = (DBAttr*)fn_800DE390(pool);
    }
    self->buffer[1]->setup(a, b, c, d);
    dbAssign(&self->current, (Rt*)dbCurrent(self));
    return result;
}

extern "C" Rt* fn_1_1E9238(DBGeom* self, void* a, void* b, void* c, void* d) {
    Rt* result = self->buffer[0]->reload(a, b, c, d);
    self->buffer[1]->reload(a, b, c, d);
    return result;
}

extern "C" void fn_1_1E92BC(DBGeom* self, void* lock, s32 a) {
    dbCurrent(self)->lock(lock, a);
}

extern "C" void fn_1_1E92FC(DBGeom* self, void* lock, s32 a) {
    dbCurrent(self)->unlock(lock, a);
}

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

extern "C" void fn_1_1E9454(DBGeom* self, void* ctx) {
    dbAssign(&self->current, (Rt*)dbCurrent(self));
    fn_8008E8B8(self, ctx);
}
