// Engine unit .text 0x80112D54..0x801134E8: the child-link helpers of an
// igObject that owns a list of children (list at +0x1C, child list at +0x10,
// value at +0x14). Virtual calls are made through the retail slot offsets
// (vf_050 .. vf_080, named by offset). Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct Obj;

struct ListHdr {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igS32 count08;   // 0x08
    igS32 capacity0C; // 0x0C
    Obj** items10;   // 0x10
};

struct Obj {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[8];
    ListHdr* list10; // 0x10: child list of this node
    igU32 value14;   // 0x14
    igU8 _18[4];
    ListHdr* list1c; // 0x1C: list of children
};

extern "C" {
extern igU32 lbl_80219D10; // mask of the flag bits
void fn_800590E4(void* object);
void fn_800288A4(void* list, igS32 index);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_8011D0E4(void* self);
void fn_8011CD5C(void* self, void* value);
void fn_8011CDF8(void* self);
void fn_80113254(Obj* self, igU32 mask);
}

/* Calls the virtual at retail offset `off` of `o` (vptr + off). */
static inline void* vcall(void* o, igU32 off, void* a = 0, void* b = 0) {
    return ((void* (*)(void*, void*, void*))(((void**)*(void***)o)[off / 4]))(o, a, b);
}

static inline void releaseObj(Obj* o) {
    if (o != 0) {
        o->refCount--;
        if ((o->refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" {

void fn_80112D54(Obj* self) {
    fn_8011D0E4(self);
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    for (igS32 i = 0; i < n; i++) {
        Obj* child = self->list1c->items10[i];
        if (child == 0)
            continue;
        igS32 inSelf = 0; // occurrences of child in our list
        for (igS32 j = 0; j < n; j++)
            if (self->list1c->items10[j] == child)
                inSelf++;
        igS32 inChild = 0; // occurrences of self in the child's list
        igS32 m = child->list10->count08;
        for (igS32 j = 0; j < m; j++)
            if (child->list10->items10[j] == self)
                inChild++;
        for (igS32 k = inChild; k < inSelf; k++)
            vcall(child, 0x78, self);
        for (igS32 k = inSelf; k < inChild; k++)
            vcall(child, 0x7C, self);
    }
}

/* Appends child: vf_080(count, child) inserts it. New count, or -1. */
igS32 fn_80112E94(Obj* self, Obj* child) {
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    igU8 ok = (igU8)(igU32)vcall(self, 0x80, (void*)(igU32)n, child);
    return ok ? n + 1 : -1;
}

/* Inserts obj into self's list (when vf_078(self) accepts it) and reports the
 * insertion to fn_8011CD5C. */
igU32 fn_80112EF8(Obj* self, igS32 index, Obj* obj) {
    if (obj == 0)
        return 0;
    if (!(igU8)(igU32)vcall(obj, 0x78, self))
        return 0;
    Obj* tmp = obj;
    obj->refCount++;
    fn_800286D8(self->list1c, index, 1, (void**)&tmp);
    fn_8011CD5C(self, (void*)obj->value14);
    return 1;
}

/* Calls vf_07C(self) on every child, then fn_8011CDF8. */
void fn_80112FA0(Obj* self) {
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    for (igS32 i = 0; i < n; i++)
        vcall(self->list1c->items10[i], 0x7C, self);
    fn_8011CDF8(self);
}

/* Moves child `index` of self into *out (takes a reference) and removes it
 * from the list. */
void fn_8011302C(Obj** out, Obj* X, igS32 index) {
    igS32 count = X->list1c ? X->list1c->count08 : 0;
    if (index >= count) {
        *out = 0;
        return;
    }
    Obj* temp = X->list1c->items10[index];
    if (temp)
        temp->refCount++;
    vcall(temp, 0x7C, X);
    releaseObj(X->list1c->items10[index]);
    fn_800288A4(X->list1c, index);
    X->list1c->items10[X->list1c->count08] = 0;
    fn_80113254(X, (igU32)temp->value14);
    *out = temp;
    if (temp)
        temp->refCount++;
    releaseObj(temp);
}

/* Index of obj among self's children (-1 when absent); the child is taken
 * out through fn_8011302C and released again. */
igS32 fn_8011318C(Obj* self, Obj* obj) {
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    igS32 i = 0;
    igS32 found = 0;
    for (; i < n; i++) {
        if (self->list1c->items10[i] == obj) {
            found = 1;
            break;
        }
    }
    if (!found)
        return -1;
    Obj* tmp = 0;
    fn_8011302C(&tmp, self, i);
    releaseObj(tmp);
    return i;
}

/* Propagates the flag bits of `mask` (masked by lbl_80219D10 and the
 * complement of vf_06C) to the children not yet holding them, recursively. */
void fn_80113254(Obj* self, igU32 mask) {
    igU32 vf6c = (igU32)vcall(self, 0x6C);
    igU32 m = mask & lbl_80219D10;
    m &= ~vf6c;
    if (m == 0)
        return;
    igU32 acc = 0;
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    for (igS32 i = 0; i < n; i++)
        acc |= self->list1c->items10[i]->value14;
    igU32 m2 = m & ~acc & lbl_80219D10 & ~vf6c;
    if (m2 == 0)
        return;
    vcall(self, 0x64, (void*)m2, 0);
    for (igS32 i = 0; i < (igS32)(igU32)vcall(self, 0x50); i++) {
        Obj* child = (Obj*)vcall(self, 0x54, (void*)(igU32)i);
        fn_80113254(child, m2);
    }
}

/* 1 when vf_050 <= 1 and every child answers vf_05C (true). */
igU32 fn_8011336C(Obj* self) {
    if ((igS32)(igU32)vcall(self, 0x50) > 1)
        return 0;
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    for (igS32 i = 0; i < n; i++)
        if (!(igU8)(igU32)vcall(self->list1c->items10[i], 0x5C))
            return 0;
    return 1;
}

/* 1 when vf_050 returns a value <= 1 (signed). */
igS32 fn_80113420(Obj* self) {
    return (igS32)(igU32)vcall(self, 0x50) <= 1;
}

/* Calls vf_060(x) on every child. */
void fn_80113460(Obj* self, igU32 x) {
    igS32 n = self->list1c ? self->list1c->count08 : 0;
    for (igS32 i = 0; i < n; i++)
        vcall(self->list1c->items10[i], 0x60, (void*)x);
}

}
