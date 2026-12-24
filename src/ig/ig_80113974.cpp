// Engine unit .text 0x80113974..0x80113CA0: a hashed list of user info
// entries (list at +0x20, a reused lookup entry at +0x24). fn_80113938
// compares the keys of two entries. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

#pragma auto_inline off

struct Entry : public igObject {
    igObject* _08;
};

struct EntryList {
    igU8 _00[8];
    igS32 _08;  // count
    igS32 _0C;
    Entry** _10; // data
};

struct Self {
    igU8 _00[0x20];
    EntryList* _20;
    Entry* _24;
};

typedef void* (*KeyCmp)(void*, void*);

extern "C" {
void* fn_8005A8B4(void* self);
Entry* fn_8012106C(void* pool);
void* fn_80113938(void* a, void* b);
igS32 fn_80028924(EntryList* list, Entry** key, KeyCmp cmp);
igS32 fn_800289FC(EntryList* list, Entry** key, KeyCmp cmp);
void fn_800286D8(EntryList* list, igS32 index, igS32 count, Entry** ref);
void fn_800288A4(EntryList* list, igS32 index);
}

extern "C" Entry* fn_80113974(Self* self) {
    if (self->_24 == 0) {
        void* pool = fn_8005A8B4(self);
        if (self->_24)
            self->_24->release();
        self->_24 = fn_8012106C(pool);
    }
    return self->_24;
}

static inline void setKey(Entry* e, igObject* key) {
    if (key)
        key->addRef();
    if (e->_08)
        e->_08->release();
    e->_08 = key;
}

extern "C" Entry* fn_801139F4(Self* self, igObject* key) {
    Entry* e = fn_80113974(self);
    setKey(e, key);
    Entry* k = e;
    igS32 i = fn_80028924(self->_20, &k, fn_80113938);
    if (i == -1)
        return 0;
    return self->_20->_10[i];
}

extern "C" igResult fn_80113AA8(Self* self, igObject* key) {
    Entry* e = fn_80113974(self);
    setKey(e, key);
    EntryList* list = self->_20;
    Entry* k = e;
    igS32 i = fn_80028924(list, &k, fn_80113938);
    if (i >= 0) {
        if (list->_10[i])
            list->_10[i]->release();
        fn_800288A4(list, i);
        list->_10[list->_08] = 0;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

extern "C" igResult fn_80113BC0(Self* self, Entry* entry) {
    EntryList* list = self->_20;
    igS32 before = list->_08;
    Entry* key = entry;
    igS32 i = fn_800289FC(list, &key, fn_80113938);
    if (i == list->_08 || fn_80113938(&key, &list->_10[i]) != 0) {
        Entry* ref = key;
        if (ref)
            ref->addRef();
        fn_800286D8(list, i, 1, &ref);
    }
    if (before == self->_20->_08)
        return lbl_802339D8;
    return lbl_802339DC;
}
