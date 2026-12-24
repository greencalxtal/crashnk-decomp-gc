// Engine unit .text 0x8002B400..0x8002BB98: directory entry creation (object, external and alias references) and queries.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_directory.h"
#include "ig/ig_meta_object.h"
#pragma auto_inline off

struct RefEntry : DirEntry {
    igU8 _28_[0x2C - 0x28];
    igS32 _2C;
    igU8 _30;
};

/* Releases the held reference on scope exit; construction adds none. */
struct EntryHolder {
    DirEntry* p;
    ~EntryHolder() {
        if (p)
            p->release();
    }
};

extern "C" {
extern void* lbl_80233274;
extern void* lbl_80232A44;
extern igU32 lbl_802333A8;
void fn_800590E4(igObject* object);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_8005AE18(void* self, igObject* other);
void* fn_8005A8B4(void* self);
DirEntry* fn_8005B480(void* pool);
DirEntry* fn_8004CC58(void* pool);
DirEntry* fn_8002A608(void* pool);
void fn_8004C214(void* self, void* value);
void fn_80021798();
igU32 fn_8004B34C(void* p);
DirEntry* fn_8002B95C(Directory* self, char* name);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
}

extern "C" igS32 fn_8002B400(Directory* self, igObject* obj, char* name, igS32 flags) {
    igS32 index = 0;
    if (!obj)
        return -1;
    if (self->_08 > 0) {
        index = fn_8005C0B0(self, lbl_80232B98, obj);
        if (index < self->_08 && fn_8002AC84(self, index) == obj)
            return -1;
    }
    if (obj) {
        ((igObjectVt0*)obj)->v0x040();
        if (fn_8005A5AC(self, lbl_80233274)) {
            igMetaObject* meta = obj->getMeta();
            void* (*fn)(void*) = *(void* (**)(void*))((char*)meta + 0x40);
            if (fn) {
                self->_34 = 0;
                ((igObjectVt*)obj)->v0x044(fn(meta));
            }
        }
    }
    DirEntry* e = fn_8005B480(fn_8005A8B4(self));
    e->_0C = (void*)index;
    EntryHolder hold;
    hold.p = e;
    void* ref = e;
    if (e)
        e->addRef();
    fn_800286D8(self, index, 1, &ref);
    if (name)
        fn_80057B94(hold.p, (igS32)name);
    hold.p->_10 = flags;
    hold.p->_14 = 0;
    ((igObjectVt*)hold.p)->v0x050(obj);
    if (obj) {
        DirEntry* target = hold.p;
        fn_8005AE18(target, (igObject*)obj->getMeta());
    }
    return index;
}

extern "C" igS32 fn_8002B5E8(Directory* self, igObject* obj, void* source, igS32 value,
                             char* name, igS32 flags, igU8 mode) {
    igS32 index = 0;
    if (!obj)
        return -1;
    if (self->_08 > 0) {
        index = fn_8005C0B0(self, lbl_80232B98, obj);
        if (index < self->_08 && fn_8002AC84(self, index) == obj)
            return -1;
    }
    if (!source) {
        if (!lbl_80232A44)
            fn_80021798();
        source = lbl_80232A44;
    }
    RefEntry* e = (RefEntry*)fn_8004CC58(fn_8005A8B4(self));
    e->_0C = (void*)index;
    EntryHolder hold;
    hold.p = e;
    void* ref = e;
    if (e)
        e->addRef();
    fn_800286D8(self, index, 1, &ref);
    if (name)
        fn_80057B94(hold.p, (igS32)name);
    hold.p->_10 = flags;
    hold.p->_14 = 1;
    fn_8004C214(hold.p, source);
    igU32 key = fn_8004B34C(obj);
    hold.p->_1C = (void*)key;
    ((RefEntry*)hold.p)->_2C = value;
    ((igObjectVt*)hold.p)->v0x050(obj);
    ((RefEntry*)hold.p)->_30 = mode;
    return (igS32)hold.p->_0C;
}

extern "C" igS32 fn_8002B77C(Directory* self, igObject* obj, char* name, igS32 flags) {
    if (!obj)
        return -1;
    igS32 index = fn_8005C0B0(self, lbl_80232B98, obj);
    if (self->_08 > 0 && index < self->_08 && fn_8002AC84(self, index) == obj)
        return -1;
    EntryHolder hold;
    hold.p = fn_8002A608(fn_8005A8B4(self));
    fn_80057B94(hold.p, (igS32)name);
    hold.p->_10 = flags;
    hold.p->_14 = 2;
    ((igObjectVt*)hold.p)->v0x050(obj);
    DirEntry* e = hold.p;
    e->_0C = (void*)index;
    void* ref = e;
    if (e)
        e->addRef();
    fn_800286D8(self, index, 1, &ref);
    return (igS32)hold.p->_0C;
}

extern "C" igObject* fn_8002B8AC(Directory* self, char* name) {
    DirEntry* e = (DirEntry*)fn_8005BF04(self, lbl_802336C4, name);
    igObject* result;
    if (!e)
        result = 0;
    else
        result = e->_18;
    return result;
}

extern "C" igObject* fn_8002B8F0(Directory* self, char* name) {
    DirEntry* e = (DirEntry*)fn_8005BF04(self, lbl_802336C4, name);
    if (!e)
        return 0;
    if (fn_8005A5AC(e, lbl_80233818))
        return e->_18;
    return 0;
}

extern "C" DirEntry* fn_8002B95C(Directory* self, char* name) {
    return (DirEntry*)fn_8005BF04(self, lbl_802336C4, name);
}

extern "C" void fn_8002B98C(Directory* self) {
    if (self->_34 != 1) {
        igU32 n = self->_08;
        for (igU32 i = 0; i < n; i++) {
            DirEntry* e = fn_8002ACB4(self, i);
            if (e && fn_8005A5AC(e, lbl_80233818)) {
                void* info = e->_1C;
                if (info && *(void**)((char*)info + 0x3C))
                    ((igObjectVt0*)e->_18)->v0x048();
            }
        }
        self->_34 = 1;
    }
}

/* Interns a string and stores it at +0x14, releasing the old value. */
extern "C" void fn_8002BA40(void* self, char* value) {
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, value);
    char* old = *(char**)((char*)self + 0x14);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *(igU32*)((char*)self + 0x14) = interned;
}

extern "C" igU8 fn_8002BAE8(Directory* self, DirEntry* entry) {
    if (entry->_20) {
        DirEntry* found = fn_8002B95C(self, entry->_20);
        if (found) {
            ((igObjectVt*)entry)->v0x050(found->_18);
            return 1;
        }
    } else {
        igS32 index = entry->_24;
        if (index >= 0 && index < self->_08) {
            DirEntry* other = fn_8002ACB4(self, index);
            ((igObjectVt*)entry)->v0x050(other->_18);
            return 1;
        }
    }
    return 0;
}

extern "C" igS32 fn_8002BB8C(DirRoot* self) {
    return self->_1C->_08;
}
