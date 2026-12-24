// Engine unit .text 0x8002A9D4..0x8002AF94: enum getters, class preload and directory reference helpers.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_directory.h"
#include "ig/ig_meta_object.h"
#pragma auto_inline off

extern "C" {
void* fn_80054328(void* a, void* b, void* c, int n);
extern void* lbl_80232BA0;
extern void* lbl_80232BA8;
extern char lbl_801F30B0[];
extern char lbl_801F30F8[];
extern void* lbl_80233850;
void fn_80065520(char* reg, char* name);
void fn_80058A5C(void* self);
igS32 fn_80056B18(void* meta);
void* fn_80056674(void* meta, igS32 index);
void fn_8005D484(void* self, void* data, igObject* value);
void fn_800590E4(igObject* object);
igS32 fn_8002BB8C(DirRoot* self);
DirEntry* fn_8002B130(DirRoot* self, igS32 index);
extern igMetaObject* lbl_80232B88;
void fn_8002A720();
void fn_8005B620();
extern igMetaObject* lbl_80233468;
void fn_8004CD8C();
extern igMetaObject* lbl_80232F48;
void fn_80038358();
extern igMetaObject* lbl_80232F60;
void fn_80038824();
extern igMetaObject* lbl_80232F80;
void fn_80038F04();
extern igMetaObject* lbl_80233368;
void fn_80044F80();
extern igMetaObject* lbl_80233990;
void fn_8006619C();
}

extern "C" void* fn_8002A9D4() {
    char* data = lbl_801F30B0;
    if (lbl_80232BA0 == 0)
        lbl_80232BA0 = fn_80054328(data + 0x34, data + 0x1C, data + 0x28, 3);
    return lbl_80232BA0;
}

extern "C" void* fn_8002AA30() {
    char* data = lbl_801F30F8;
    if (lbl_80232BA8 == 0)
        lbl_80232BA8 = fn_80054328(data + 0x38, data + 0x20, data + 0x2C, 3);
    return lbl_80232BA8;
}

static inline void preload(igMetaObject* meta, void (*ark)()) {
    if (meta == 0 || !(meta->_flags & 4))
        ark();
}

extern "C" void fn_8002AA8C() {
    preload(lbl_80232B88, fn_8002A720);
    preload((igMetaObject*)lbl_80233818, fn_8005B620);
    preload(lbl_80233468, fn_8004CD8C);
    preload(lbl_80232F48, fn_80038358);
    preload(lbl_80232F60, fn_80038824);
    preload(lbl_80232F80, fn_80038F04);
    preload(lbl_80233368, fn_80044F80);
    preload(lbl_80233990, fn_8006619C);
}

extern "C" void fn_8002ABC8(DirRoot* self) {
    if (self->_20) {
        for (igS32 i = 0; i < self->_18->_08; i++)
            fn_80065520(self->_20, *(char**)((char*)self->_18->_10[i] + 0x14));
    }
    igS32 n = fn_8002BB8C(self);
    for (igS32 j = 0; j < n; j++) {
        DirEntry* e = fn_8002B130(self, j);
        if (e->_0C == self)
            e->_0C = 0;
    }
    fn_80058A5C(self);
}

extern "C" igObject* fn_8002AC84(Directory* self, igS32 index) {
    if (self->_28)
        return self->_28->_10[index];
    return self->_10[index]->_18;
}

extern "C" DirEntry* fn_8002ACB4(Directory* self, igS32 index) {
    if (self->_28) {
        DirEntry* e = self->_10[index];
        ((igObjectVt*)e)->v0x050(fn_8002AC84(self, index));
        e->_0C = (void*)index;
        return e;
    }
    return self->_10[index];
}

extern "C" igS32 fn_8002AD30(Directory* self, igObject** from, igObject** to) {
    igS32 changed = 0;
    for (igS32 i = 0; i < self->_08; i++) {
        if (fn_8002AC84(self, i) == *from) {
            if (self->_28) {
                if (*from)
                    (*from)->release();
                if (*to)
                    (*to)->addRef();
                DirObjectList* list = self->_28;
                igObject* v = *to;
                igS32 n = list->_08;
                if (n != 0 && i >= 0 && i < n)
                    list->_10[i] = v;
            } else {
                ((igObjectVt*)self->_10[i])->v0x050(*to);
            }
            changed++;
        }
        DirEntry* e = fn_8002ACB4(self, i);
        if (!(e && fn_8005A5AC(e, lbl_80233818)))
            e = 0;
        if (e) {
            igRef<igObject> ref(e->_18);
            if (!ref._p)
                continue;
            igS32 count = fn_80056B18(ref._p->getMeta());
            for (igS32 j = 0; j < count; j++) {
                void* f = fn_80056674(ref._p->getMeta(), j);
                if (!(f && fn_8005A5AC(f, lbl_80233850)))
                    f = 0;
                if (f && *(igObject**)((char*)ref._p + *(igS32*)((char*)f + 8)) == *from) {
                    fn_8005D484(f, ref._p, *to);
                    changed++;
                }
            }
        }
    }
    return changed;
}
