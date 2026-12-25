// ig unit .text 0x80038B0C-0x80038D54 (1 function): adds to a directory a named
// entry that refers to an object of one of the directory's dependencies.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_directory.h"

extern "C" {
extern void* lbl_802333A8; /* string table */
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
char* fn_800468DC(void* table, const char* text);
void* fn_8005A8B4(void* self);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
}

/* Releases the held reference on scope exit; construction adds none. */
struct LinkHolder {
    DirEntry* p;
    ~LinkHolder() {
        if (p)
            p->release();
    }
};

extern "C" DirEntry* fn_80038D64(void* pool);

/* What the entry is built from. */
struct LinkSource : igObject {
    char* _08;       /* name */
    DirEntry* _0C;   /* dependency */
};

struct DependencyList : DirEntryList {
    /* The engine's list searches any 4-byte element as a raw word. */
    igS32 find4(const igU32* key) const {
        for (igS32 i = 0; i < _08; i++)
            if (*key == ((const igU32*)_10)[i])
                return i;
        return -1;
    }
    igS32 indexOf(DirEntry* const& e) const { return find4((const igU32*)&e); }
};

static inline char* intern(const char* text) {
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    return fn_800468DC(lbl_802333A8, text);
}

/* Takes over the reference of `text` and drops the old one. */
static inline void setString(void*& slot, char* text) {
    if (slot) {
        igStringHeader* h = (igStringHeader*)((char*)slot - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    slot = text;
}

extern "C" igS32 fn_80038B0C(Directory* self, LinkSource* source, const char* name,
                             igObject* obj) {
    igS32 index = fn_8005C0B0(self, lbl_80232B98, obj);
    if (index >= 0 && index < self->_08 && fn_8002AC84(self, index) == obj)
        return 0;

    LinkHolder hold;
    hold.p = fn_80038D64(fn_8005A8B4(self));
    void* ref;
    DependencyList* deps = (DependencyList*)((DirRoot*)self)->_18;
    DirEntry* key = source->_0C;
    hold.p->_20 = (char*)deps->indexOf(key); /* +0x20 holds an index here */
    DirEntry* e = hold.p;
    setString(*(void**)&e->_24, intern(source->_08));
    e = hold.p;
    setString(e->_1C, intern(name));
    ((igObjectVt*)hold.p)->v0x050(obj);
    hold.p->_0C = (void*)index;
    ref = hold.p;
    if (hold.p)
        hold.p->addRef();
    fn_800286D8(self, index, 1, &ref);
    return 1;
}
