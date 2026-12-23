#ifndef REL_VV_DBGEOM_H
#define REL_VV_DBGEOM_H

// vvDBGeometryAttr (0x3C bytes): a double-buffered pair of geometry attributes.
// Member names are placeholders: only offsets and call targets are verified.
#include "rel/vv_particle.h"

extern "C" {
extern s32 lbl_1_bss_58960;  // current buffer, 0 or 1
}

// Virtual interface of the buffered attributes (only the used slots are named).
struct DBAttr {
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
    virtual Rt* setup(void* a, void* b, void* c, void* d);  // 0x54
    virtual u32* format();  // 0x58
    virtual void v5C();
    virtual void lock(void* lock, s32 a);  // 0x60
    virtual void unlock(void* lock, s32 a);  // 0x64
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
    virtual void create(s32 a, s32 b, s32 c);  // 0x90
    virtual void range(s32 first, s32 count);  // 0x94
    virtual void attach(s32 index, s32 a);  // 0x98
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual Rt* reload(void* a, void* b, void* c, void* d);  // 0xDC
    u32 rc;  // +0x04: declared after the virtuals so the vtable pointer is at 0
};

struct DBGeom {
    void** vt;       // +0x00
    u32 rc;          // +0x04
    u8 pad08[4];
    Rt* current;     // +0x0C
    u8 pad10[0x24];
    DBAttr* buffer[2];  // +0x34
};

static inline DBAttr* dbCurrent(DBGeom* self) {
    s32 offset = lbl_1_bss_58960 * 4 + 0x34;
    return *(DBAttr**)((u8*)self + offset);
}

static inline void dbRelease(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

// Counted assignment: reference the new object, drop the old one.
static inline void dbAssign(Rt** slot, Rt* o) {
    if (o) o->rc = o->rc + 1;
    dbRelease(*slot);
    *slot = o;
}

#endif
