// ig unit .text 0x8012811C-0x80128328 (4 functions): searches in the entry list at +0x10,
// by name and by id (the id search is a virtual at 0x68 that advances a cursor).
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" int fn_8003D81C(const char* a, const char* b);

struct Entry : igObject {
    const char* name;  // +0x08
    igS32 id;          // +0x0C
};

struct EntryList : igObject {
    igS32 count;  // +0x08
    igS32 _0C;
    Entry** data;  // +0x10
};

struct Holder : igObject {
    virtual void v50();
    virtual igS32 count();  // 0x54
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual igS32 findNext(igS32 id, igS32* cursor);  // 0x68
    igU8 _08[0x10 - 0x08];
    EntryList* entries;  // +0x10
};

extern "C" igS32 fn_8012811C(Holder* self, const char* name) {
    for (igS32 i = 0; i < self->entries->count; i++)
        if (fn_8003D81C(self->entries->data[i]->name, name) == 0)
            return i;
    return -1;
}

extern "C" igS32 fn_8012819C(Holder* self, igS32 id, igS32* cursor) {
    while (*cursor < self->count()) {
        Entry* e = self->entries->data[*cursor];
        ++*cursor;
        if (e->id == id)
            return *cursor - 1;
    }
    return -1;
}

extern "C" igS32 fn_80128230(Holder* self, igS32 id, igS32 nth) {
    igS32 cursor = 0;
    igS32 n = 0;
    igS32 i;
    do {
        i = self->findNext(id, &cursor);
        if (i != -1 && n == nth)
            return i;
        n++;
    } while (i != -1);
    return -1;
}

extern "C" igS32 fn_801282B4(Holder* self, igS32 id) {
    igS32 cursor = 0;
    igS32 n = 0;
    igS32 i;
    do {
        i = self->findNext(id, &cursor);
        if (i != -1)
            n++;
    } while (i != -1);
    return n;
}
