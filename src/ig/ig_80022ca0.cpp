// ig unit .text 0x80022CA0-0x80022F20
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

extern "C" {
void* fn_80023720(void* pool);
void* fn_80023370(void* pool);
void* fn_80056AE8(const char* name);
igS32 fn_80056A68(void* self);
void* fn_800569BC(void* self, igS32 target);
void fn_8005BAB8(void* list, igS32 newCount);
void* fn_8005A8B4(void* self);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
extern void* lbl_802333A8;
extern char lbl_801F1618[];
}

#define VF(obj, off) ((*(void***)(obj))[(off) / 4])

struct Object {
    void** vtable;   // 0
    igU32 refCount;  // 4
};

struct List : Object {
    igS32 count;     // 8
    igS32 capacity;  // C
    Object** data;   // 10
};

struct MetaNode : Object {
    igU8 _08[0x14];
    const char* name;  // 1C
};

struct Entry : Object {
    MetaNode* meta;  // 8
    char* name;      // C
    void* _10;       // 10
};

struct Registry : Object {
    List* entries;  // 8
    igS32 count;    // C
};

// Dummies v00..v16 put reset at vtable offset 0x4C (8 + 4 * 17).
struct VtReset {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void reset();
};

static inline void addRef(Object* o) {
    if (o)
        o->refCount++;
}

static inline void decRef(Object* o) {
    o->refCount--;
    if ((o->refCount & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)o);
}

static inline void release(Object* o) {
    if (o)
        decRef(o);
}

// Builds, once, one named entry per igContextExt subclass.
extern "C" void fn_80022CA0(Registry* self) {
    if (self->entries)
        return;
    List* list = (List*)fn_80023720(0);
    addRef(list);
    release(self->entries);
    self->entries = list;
    decRef(self->entries);
    ((VtReset*)self)->reset();
    void* meta = fn_80056AE8(lbl_801F1618);
    self->count = fn_80056A68(meta) - 1;
    if (self->count >= self->entries->count)
        fn_800281F0(self->entries, self->count, 4);
    fn_8005BAB8(self->entries, self->count);
    for (igS32 i = 0; i < self->count; i++) {
        MetaNode* node = (MetaNode*)fn_800569BC(meta, i + 1);
        Entry* entry = (Entry*)fn_80023370(fn_8005A8B4(self));
        addRef(node);
        release(entry->meta);
        entry->meta = node;
        const char* text = node->name;
        if (!lbl_802333A8) {
            void* pool = (void*)fn_80046988(0x10);
            if (pool)
                pool = fn_8004679C(pool);
            lbl_802333A8 = pool;
        }
        char* name = fn_800468DC(lbl_802333A8, text);
        if (entry->name) {
            igStringHeader* h = (igStringHeader*)(entry->name - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        entry->name = name;
        entry->_10 = 0;
        List* entries = self->entries;
        addRef(entry);
        release(entries->data[i]);
        if (entries->count != 0 && i >= 0 && i < entries->count)
            entries->data[i] = entry;
        decRef(entry);
    }
}
