// REL unit .text 0x1E94E8..0x1E9718: vvDBGeometryAttr copy from another one:
// shares its first buffer and builds the second as a copy of it.
#include "rel/vv_dbgeom.h"

extern "C" {
void* fn_8005A8B4(void* self);
Rt* fn_800DE390(void* pool);
void fn_800D84C8(Rt* dst, u32 dstIndex, Rt* src, u32 srcIndex, u32* value);
void fn_8008E524(void* self, void* value);
}

struct GeomSource1E94E8 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual s32 get(u32 index);  // 0x98
    u8 pad04[8];
    Rt* attr;       // +0x0C
    void* f10;      // +0x10
    s32 a;          // +0x14
    u32 count;      // +0x18
    s32 c;          // +0x1C
};

extern "C" void fn_1_1E94E8(DBGeom* self, GeomSource1E94E8* src) {
    dbAssign((Rt**)&self->buffer[0], src->attr);
    if (src->f10) fn_8008E524(self, src->f10);
    ((DBAttr*)self)->create(src->a, src->count, src->c);
    if (src->a == 4) {
        for (u32 i = 0; i < src->count; i++) {
            s32 value = src->get(i);
            ((DBAttr*)self)->range(i, value);
        }
    }
    void* pool = fn_8005A8B4(self);
    dbRelease((Rt*)self->buffer[1]);
    self->buffer[1] = (DBAttr*)fn_800DE390(pool);

    DBAttr* from = self->buffer[0];
    DBAttr* to = self->buffer[1];
    u32* format = from->format();
    to->setup(format, *(void**)((u8*)from + 0xC), *(void**)((u8*)from + 0x14), 0);

    Rt* s = (Rt*)self->buffer[0];
    Rt* d = (Rt*)self->buffer[1];
    u32 value = *self->buffer[0]->format();
    for (u32 i = 0; i < *(u32*)((u8*)s + 0xC); i++) {
        fn_800D84C8(d, i, s, i, &value);
    }
    dbAssign(&self->current, (Rt*)dbCurrent(self));
}
