#ifndef REL_META_REG_H
#define REL_META_REG_H

// Shared by the class registration units at 0x188628..0x18A2AC: the once-flags
// of the registration block, the getMetaObject tail and the named list entries.
// Type and function names are placeholders; offsets and call targets are retail.

#include "rel/vv_smoke_ref.h"

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern u8 lbl_1_data_20160[];
extern void* lbl_802333A8;
void* fn_8004E1C0();
u32 fn_80046988(s32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_80054CEC(void* obj, void** name);
void fn_80054E54(void* obj);
void fn_8005B9F8(void* list, void* value);
}

// Once-flags at +0x1E9/+0x1EA of the registration block, set before the first build.
static inline void reg_once(u8* b) {
    if (*(s8*)(b + 0x1EA) == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

// Entry of a named list: the object's instance count at +4, a tag at +8.
struct RegEntry {
    void** vt;
    u32 rc;
    u32 tag;
};

// Name string of the class at lbl_1_data_20160 + off, from the string pool
// lbl_802333A8 (created on first use).
static inline void* reg_name(u32 off) {
    if (lbl_802333A8 == 0) {
        u32 m = fn_80046988(0x10);
        lbl_802333A8 = m ? fn_8004679C((void*)m) : 0;
    }
    return fn_800468DC(lbl_802333A8, (const char*)(lbl_1_data_20160 + off));
}

// Releases a counted string (header 8 bytes before the chars).
static inline void reg_release_name(void* p) {
    if (p) {
        Rt* h = (Rt*)((char*)p - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0) fn_8006BD54(h->vt, h);
    }
}

// Attaches obj to list as the entry `tag` named by lbl_1_data_20160 + nameOff,
// then drops the caller's reference to obj.
static inline void reg_entry(void* list, void* obj, u32 nameOff, u32 tag) {
    RegEntry* e = (RegEntry*)obj;
    void* name = reg_name(nameOff);
    fn_80054CEC(obj, &name);
    reg_release_name(name);
    e->tag = tag;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    e->rc = e->rc - 1;
    if ((e->rc & 0x7FFFFF) == 0) fn_800590E4(obj);
}

#endif
