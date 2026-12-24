// ig unit .text 0x80022F80-0x8002314C
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
int strcmp(const char* a, const char* b);
void fn_80022CA0(void* self);
void* fn_80023158(void* self, void* name);
void* fn_8005A8B4(void* self);
void* fn_800561D8(void* meta, void* pool);
void fn_8005B9F8(void* list, void* value);
}

#define VF(obj, off) ((*(void***)(obj))[(off) / 4])

struct Entry {
    igU8 _00[8];
    void* meta;  // 8
    char* name;  // C
};

struct List {
    igU8 _00[0x10];
    Entry** data;  // 10
};

struct Registry {
    igU8 _00[8];
    List* entries;  // 8
    igS32 count;    // C
    void* objects;  // 10
};

struct Object {
    void** vtable;   // 0
    igU32 refCount;  // 4
};

typedef igU8 (*InitFn)(Object*, Registry*);
typedef void (*AttachFn)(Object*, Registry*);

#pragma auto_inline off

static inline void release(Object* o) {
    o->refCount--;
    if ((o->refCount & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)o);
}

// Returns the meta class registered under `name`, or 0.
extern "C" void* fn_80022F80(Registry* self, const char* name) {
    Entry* entry = 0;
    if (!self->entries)
        fn_80022CA0(self);
    if (self->count < 1)
        return 0;
    igS32 i = 0;
    igU8 searching = 1;
    while (i < self->count && searching) {
        entry = self->entries->data[i];
        if (strcmp(entry->name, name) == 0)
            searching = 0;
        else
            i++;
    }
    if (searching == 1)
        return 0;
    return entry->meta;
}

// Returns the named extension object, creating it on first use.
extern "C" Object* fn_8002304C(Registry* self, const char* name) {
    void* meta = fn_80022F80(self, name);
    if (!meta)
        return 0;
    Object* object = (Object*)fn_80023158(self, meta);
    if (!object) {
        object = (Object*)fn_800561D8(meta, fn_8005A8B4(self));
        if (object) {
            if (!((InitFn)VF(object, 0x64))(object, self)) {
                release(object);
                object = 0;
            } else {
                fn_8005B9F8(self->objects, object);
                release(object);
                ((AttachFn)VF(object, 0x68))(object, self);
            }
        }
    }
    return object;
}
