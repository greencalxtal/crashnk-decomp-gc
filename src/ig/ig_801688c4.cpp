// Engine unit .text 0x801688C4..0x80168A70: a one-time init flag and the
// find-or-create of a named entry in the list at self+8.
#include "ig/ig_object.h"

struct Entry {
    void* _00;       // vptr
    igU32 _04;       // refcount
    igObject* _08;   // key
};

struct List {
    igU8 _00[8];
    igS32 count;     // 0x08
    igU32 _0C;
    Entry** items;   // 0x10
};

struct Registry {
    igU8 _00[8];
    List* list;      // 0x08
};

extern "C" {
extern signed char lbl_80242979;
extern igU8 lbl_80242978;
Entry* fn_80169358(void* pool);
void fn_8005B9F8(void* list, void* value);
}

extern "C" void fn_801688C4() {
    if (lbl_80242979 == 0) {
        lbl_80242979 = 1;
        lbl_80242978 = 0;
    }
    if (lbl_80242978 == 0)
        lbl_80242978 = 1;
}

extern "C" Entry* fn_80168908(Registry* self, igObject* key) {
    List* list = self->list;
    for (igS32 i = 0; i < list->count; i++) {
        if (key == list->items[i]->_08)
            return list->items[i];
    }
    return 0;
}

// Returns a counted reference through `out`.
extern "C" void fn_80168944(igObject** out, Registry* self, igObject* key) {
    igObject* entry = (igObject*)fn_80168908(self, key);
    if (entry)
        entry->addRef();
    if (!entry) {
        Entry* created = fn_80169358(0);
        entry = (igObject*)created;
        if (key)
            key->addRef();
        if (created->_08)
            created->_08->release();
        created->_08 = key;
        fn_8005B9F8(self->list, entry);
    }
    *out = entry;
    if (*out)
        (*out)->addRef();
    if (entry)
        entry->release();
}
