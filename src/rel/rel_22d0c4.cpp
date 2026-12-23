// REL unit .text 0x22D0C4..0x22D2E8: copy the two lists of another
// vvLightingInfo-typed object into a holder, and empty the holder's lists.
// Names are placeholders; offsets and call targets come from retail.
#include "rel/vv_particle.h"

struct List {
    u8 pad0[8];
    s32 count; // 0x08
    u8 pad0C[4];
    Rt** data; // 0x10

    void removeAll() {
        s32 n = count;
        for (s32 i = 0; i < n; i++) {
            Rt* o = data[i];
            if (o) {
                o->rc = o->rc - 1;
                if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
            }
        }
        s32 m = count;
        for (s32 j = 0; j < m; j++) data[j] = 0;
        count = 0;
    }
};

struct Holder {
    u8 pad0[0x10];
    List* a; // 0x10
    List* b; // 0x14
};
struct Source {
    u8 pad0[0x14];
    List* a; // 0x14
    List* b; // 0x18
};
struct Meta {
    u8 pad0[0x24];
    u32 flags; // 0x24
};

extern "C" {
extern Meta* lbl_1_bss_60978;
void fn_1_22CC40();
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* item);
}

static inline Source* castSource(void* o) {
    if (o && fn_8005A5AC(o, lbl_1_bss_60978)) return (Source*)o;
    return 0;
}

extern "C" bool fn_1_22D0C4(Holder* self, void* obj) {
    if (!lbl_1_bss_60978 || !(lbl_1_bss_60978->flags & 4)) fn_1_22CC40();
    if (fn_8005A5AC(obj, lbl_1_bss_60978)) {
        Source* src = castSource(obj);
        List* a = src->a;
        List* b = src->b;
        for (s32 i = 0; i < b->count; i++) {
            fn_8005B9F8(self->a, a->data[i]);
            fn_8005B9F8(self->b, b->data[i]);
        }
        return true;
    }
    return false;
}

extern "C" void fn_1_22D1BC(Holder* self) {
    self->a->removeAll();
    self->b->removeAll();
}
