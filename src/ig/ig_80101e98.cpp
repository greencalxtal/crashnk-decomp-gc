// Engine unit .text 0x80101E98..0x80102050: releases the references held by
// the traversal's per-frame lists at +0x1D8/+0x1DC/+0x1F8 and empties them
// and the list at +0x1EC (retail fn_80101E98, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct List {
    igU8 _00[8];
    igS32 count;
    igS32 capacity;
    igObject** items;
};

struct Traversal {
    igU8 _00[0x1D8];
    List* _1D8;
    List* _1DC;
    igU8 _1E0[4];
    igU8 _1E4;
    igU8 _1E5[0x1EC - 0x1E5];
    List* _1EC;
    igU8 _1F0;
    igU8 _1F1[0x1F8 - 0x1F1];
    List* _1F8;
};

static inline void listClear(List* list) {
    igS32 n = list->count;
    for (igS32 i = 0; i < n; i++) {
        if (list->items[i])
            list->items[i]->release();
    }
    n = list->count;
    for (igS32 i = 0; i < n; i++)
        list->items[i] = 0;
    list->count = 0;
}

extern "C" void fn_80101E98(Traversal* self) {
    listClear(self->_1D8);
    listClear(self->_1DC);
    self->_1EC->count = 0;
    listClear(self->_1F8);
    self->_1E4 = 0;
    self->_1F0 = 0;
}
