// Engine unit .text 0x800EF240..0x800EF6E8: removal of one playback entry from
// the animation combiner (fn_800EF240), queueing with a blend (fn_800EF5A4,
// fn_800EF6B8) and small accessors. Class layouts as in igA_800ECE48.cpp.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef unsigned long long u64;
typedef float f32;

struct Obj {
    void** vtable; // 0x00
    igU32 refCount; // 0x04
};

struct List {
    igU8 _00[8];
    igS32 count; // 0x08
    igU8 _0C[4];
    void** items; // 0x10
};

struct Entry : Obj { // playback entry
    igU8 _08[4];
    igS32 flag0C; // 0x0C
    igU8 _10[0x38];
    u64 start48;  // 0x48
    f32 blend50;  // 0x50
    f32 range54;  // 0x54
    u64 v58;      // 0x58
    u64 len60;    // 0x60
    igU8 _68[0x14];
    igU8 flag7C;  // 0x7C
};

struct Track : Obj {
    igS32 id08;    // 0x08
    Entry* owner0C; // 0x0C
    Obj* eval10;   // 0x10
    f32 quat14[4]; // 0x14
    f32 trans24[3]; // 0x24
    igS32 key30;   // 0x30
    igU8 flag34;   // 0x34
    igU8 _35[3];
    igS32 mirror38; // 0x38
};

struct Group : Obj {
    igS32 count08; // 0x08
    igU8 _0C[4];
    Track** items10; // 0x10
};

struct Self : Obj { // the combiner
    igU8 _08[4];
    Obj* p0C; // 0x0C (vtable slot 0x54 returns the group count)
    List* p10; // 0x10 (Group*)
    List* p14; // 0x14 (s32)
    List* p18; // 0x18 (Entry*)
    igU8 _1C[0x14];
    igU8 valid30; // 0x30
};

extern "C" {
extern Obj* lbl_8023E60C;
extern Obj* lbl_8023E61C;

void fn_800590E4(void* object);
void fn_800288A4(void* list, igS32 index);
void fn_8012E3F0(void* pool, void* object);
void fn_800EEA1C(void* self, void* entry);
igS32 fn_800EEF78(void* self, void* obj, int a, int b, int c, void* d, int e);
void fn_800EF004(void* self);
void fn_80058A3C(void* self);
}

static inline void release(Obj* o) {
    if (o != 0) {
        o->refCount--;
        if ((o->refCount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

extern "C" igS32 fn_800EF240(Self* self, Entry* entry) {
    igS32 groups = ((igS32(*)(Obj*))self->p0C->vtable[0x54 / 4])(self->p0C);
    List* entries = self->p18;
    Entry* item = 0;
    igS32 n = entries->count;
    igU8 found = 0;
    igS32 index;
    for (index = 0; index < n; index++) {
        item = (Entry*)entries->items[index];
        if (item == entry) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    if (item->flag7C != 0) {
        fn_800EEA1C(self, item);
    }
    self->valid30 = 0;
    for (igS32 i = 0; i < groups; i++) {
        Group* group = (Group*)self->p10->items[i];
        igS32 count = group->count08;
        for (igS32 j = 0; j < count; j++) {
            Track* t = group->items10[j];
            if (t->owner0C != entry) {
                continue;
            }
            release(t->owner0C);
            t->owner0C = 0;
            release(t->eval10);
            t->eval10 = 0;
            t->quat14[0] = 0.0f;
            t->quat14[1] = 0.0f;
            t->quat14[2] = 0.0f;
            t->quat14[3] = 0.0f;
            t->trans24[0] = 0.0f;
            t->trans24[1] = 0.0f;
            t->trans24[2] = 0.0f;
            t->key30 = 0;
            t->flag34 = 0;
            t->id08 = 1;
            t->mirror38 = -1;
            fn_8012E3F0(lbl_8023E60C, t);
            release(group->items10[j]);
            fn_800288A4(group, j);
            group->items10[group->count08] = 0;
            if (count - 1 > 0) {
                igU8 full = 0;
                for (igS32 k = count - 2; k >= 0; k--) {
                    if (group->items10[k]->owner0C->flag0C == 0) {
                        full = 1;
                        List* l = self->p14;
                        if (l->count != 0 && i >= 0 && i < l->count) {
                            ((igS32*)l->items)[i] = k;
                        }
                        self->valid30 = 0;
                        break;
                    }
                }
                if (!full) {
                    List* l = self->p14;
                    if (l->count != 0 && i >= 0 && i < l->count) {
                        ((igS32*)l->items)[i] = 0;
                    }
                    self->valid30 = 0;
                }
            }
            break;
        }
    }
    fn_8012E3F0(lbl_8023E61C, item);
    release((Obj*)entries->items[index]);
    fn_800288A4(entries, index);
    entries->items[entries->count] = 0;
    if (self->p18->count == 1) {
        ((Entry*)entries->items[0])->flag0C = 0;
    }
    return 1;
}

extern "C" igS32 fn_800EF5A4(Self* self, void* obj, int a, int b, int c, void* d,
                             int e, f32 start, f32 end, u64 v58, u64 len) {
    igS32 result = fn_800EEF78(self, obj, a, b, c, d, e);
    List* entries = self->p18;
    igS32 last = entries->count - 1;
    Entry* item = (Entry*)entries->items[last];
    item->len60 = len;
    item->blend50 = start;
    item->range54 = end - start;
    item->v58 = v58;
    item->start48 = 1;
    return result;
}

struct Combiner { // slot 0x50 is the 19th virtual
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual bool v50();
};

extern "C" void fn_800EF654(Combiner* self) {
    if (self->v50()) {
        fn_800EF004(self);
        fn_80058A3C(self);
    }
}

extern "C" igU8 fn_800EF6A4(void* self) {
    return *(igS32*)((char*)self + 0x20) != 0;
}

extern "C" igS32 fn_800EF6B8(void* self, void* obj, int a, int b, int c) {
    igS32 tmp = *(igS32*)((char*)obj + 0xC);
    return fn_800EEF78(self, obj, a, b, c, &tmp, 0);
}
