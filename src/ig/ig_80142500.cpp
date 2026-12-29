// Child list of a container: append/insert, remove, and neighbour/focus lookup.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Item {
    igU8 _00[0x18];
    void* parent; // 0x18
};

struct Children {
    igU8 _00[8];
    igS32 count;  // 0x08
    igS32 cap;    // 0x0C
    void** items; // 0x10

    igS32 indexOf(void* p) const {
        for (igS32 i = 0; i < count; i++)
            if (items[i] == p)
                return i;
        return -1;
    }
};

struct Container {
    igU8 _00[0x20];
    void* _20;          // parent handed to new children
    Children* list;     // 0x24
};

struct Query {
    igU8 _00[8];
    Container* target;  // 0x08
    igS32 prevKey;      // 0x0C
    igS32 nextKey;      // 0x10
};

struct Msg {            // message passed to fn_8014F1B4
    igU32 type;
    void* a;
    igU32 tag;
    igS32 index;
};

extern "C" {
extern igU32 lbl_802425FC;
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_800288A4(void* list, igS32 index);
void fn_8014F1B4(void* self, void* msg);
igU8 fn_801486D8(void* item);
void fn_8014252C(Container* self, igS32 index, Item* item);
void fn_80142630(Container* self, igS32 index);
}

extern "C" void fn_80142500(Container* self, Item* item) {
    fn_8014252C(self, self->list->count, item);
}

extern "C" void fn_8014252C(Container* self, igS32 index, Item* item) {
#ifdef PORT
    if (item)
#endif
    item->parent = self->_20;
    void* ref = item; // this reference is handed to the list
    if (item)
        ((igObject*)item)->addRef();
    fn_800286D8(self->list, index, 1, &ref);
    Msg m;
    m.type = 3;
    m.a = 0;
    m.tag = lbl_802425FC;
    m.index = index;
    fn_8014F1B4(self, &m);
}

extern "C" void fn_801425C0(Container* self, void* item) {
    igS32 i = self->list->indexOf(item);
    if (i >= 0)
        fn_80142630(self, i);
}

extern "C" void fn_80142630(Container* self, igS32 index) {
    Item* item = (Item*)self->list->items[index];
    if (item)
        ((igObject*)item)->addRef();
    Children* list = self->list;
    void* old = list->items[index];
    if (old)
        ((igObject*)old)->release();
    fn_800288A4(list, index);
    list->items[list->count] = 0;
    Msg m;
    m.type = 4;
    m.a = 0;
    m.tag = lbl_802425FC;
    m.index = index;
    fn_8014F1B4(self, &m);
#ifdef PORT
    // shortcut: fn_1_1C30BC appends items[0] of an empty source list (null, see the
    // guard in fn_8014252C); find why that list is empty in the port.
    if (item)
#endif
    item->parent = 0;
    if (item)
        ((igObject*)item)->release();
}

extern "C" void* fn_8014273C(Query* self, void* item, igS32 key) {
    Container* c = self->target;
    Children* list = c->list;
    igS32 n = list->count;
    if (n < 1)
        return 0;
    if (key == self->prevKey) {
        if (!item)
            return list->items[n - 1];
        igS32 i = list->indexOf(item);
        if (i <= 0)
            return 0;
        return c->list->items[i - 1];
    }
    if (key == self->nextKey) {
        if (!item)
            return list->items[0];
        igS32 i = list->indexOf(item);
        if (i < 0 || i == n - 1)
            return 0;
        return c->list->items[i + 1];
    }
    if (item)
        return 0;
    for (igS32 i = 0; i < n; i++) {
        void* x = c->list->items[i];
        if (fn_801486D8(x))
            return x;
    }
    return 0;
}
