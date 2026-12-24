// ig unit .text 0x801254F4-0x801258E0 (5 functions): field setup of one class and the
// resize, append, clear and sync operations of its three parallel lists.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241B88;
extern char lbl_8021B0A8[];

void fn_80058A64();
void fn_8005B960(void* list);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, igS32 newCount);
}

struct ObjList : igObject {
    igS32 count;  // +0x08
    igS32 _0C;
    igObject** data;  // +0x10

    void set(igS32 i, igObject* o) {
        if (data[i])
            data[i]->release();
        if (count != 0 && i >= 0 && i < count)
            data[i] = o;
    }
    void clear() {
        igS32 n = count;
        for (igS32 i = 0; i < n; i++) {
            if (data[i])
                data[i]->release();
        }
        n = count;
        for (igS32 i = 0; i < n; i++)
            data[i] = 0;
        count = 0;
    }
};

struct Holder : igObject {
    ObjList* _08;
    ObjList* _0C;
    igObject* _10;
    ObjList* _14;
};

extern "C" void fn_801254F4() {
    igMetaObject* meta = lbl_80241B88;
    char* const base = lbl_8021B0A8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0xC, 3);
    char* f = (char*)fn_80056674(meta, n + 1);
    f[0x26] = 0;
    f = (char*)fn_80056674(meta, n + 2);
    f[0x26] = 0;
    fn_80056738(meta, base + 0x48, base + 0x54, base + 0x60, n);
}

extern "C" void fn_80125594(Holder* self, igS32 newCount) {
    fn_8005BAB8(self->_08, newCount);
    fn_8005BAB8(self->_0C, newCount);
    igS32 oldCount = self->_14->count;
    fn_8005BAB8(self->_14, newCount);
    for (igS32 i = oldCount; i < newCount; i++)
        self->_14->set(i, 0);
}

extern "C" void fn_80125660(Holder* self, void* a, void* b, void* c) {
    fn_8005B9F8(self->_08, a);
    fn_8005B9F8(self->_0C, b);
    fn_8005B9F8(self->_14, c);
}

extern "C" void fn_801256B8(Holder* self) {
    ObjList* list = self->_08;
    list->clear();
    list = self->_0C;
    list->clear();
    list = self->_14;
    list->clear();
    if (self->_10)
        self->_10->release();
    self->_10 = 0;
}

extern "C" void fn_80125890(Holder* self) {
    fn_80058A64();
    if (self->_14->count != self->_08->count) {
        fn_8005BAB8(self->_14, self->_08->count);
        fn_8005B960(self->_14);
    }
}
