// ig unit .text 0x80099850-0x80099EA8 (3 functions): lookup and insertion of named
// entries in an object list; names starting with "__T_IMG " refer to the image
// of an entry. Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_directory.h"

extern "C" {
extern void* lbl_802334E4; /* memory pool */
extern void* lbl_80233850;
extern void* lbl_80239688;
extern void* lbl_8023AB10;
extern void* lbl_80239728; /* cached "_image" meta field */
extern signed char lbl_8023972C;
extern char lbl_80203AD8[]; /* "__T_IMG ", +0xC "_image", +0x14 "%s%s" */
unsigned long strlen(const char*);
int strncmp(const char*, const char*, unsigned long);
int sprintf(char*, const char*, ...);
void* fn_80056688(void* meta, const char* name);
void fn_8005B9F8(void* list, void* value);
igObject* fn_8005BFD8(void* list, void* field, void* value);
void* fn_8009768C(void* self, igS32 index);
igU8 fn_80038B0C(void* directory, void* source, const char* name, igObject* obj);
}

/* vtable +0x88: a copy of the object's name, allocated from the pool. */
static inline char* copyName(igObject* obj, void* pool) {
    return (char*)((igObjectVt2*)obj)->v0x088((void*)1, pool);
}
static inline void poolFree(void* pool, void* memory) {
    ((igObjectVt*)pool)->v0x0E4(memory);
}

struct Ref {
    igObject* p;
    Ref(igObject* object) : p(object) {
        if (p)
            p->addRef();
    }
    ~Ref() {
        if (p)
            p->release();
    }
    void set(igObject* object) {
        if (object)
            object->addRef();
        if (p)
            p->release();
        p = object;
    }
};

struct NamedList : igObject {
    igU8 _08[0x14 - 0x08];
    DirObjectList* _14;

    /* vtable +0x54 */
    igObject* find(const char* name) {
        return (igObject*)((igObjectVt*)this)->v0x054((void*)name);
    }
};

static inline igObject* cast(igObject* obj, void* const& meta) {
    if (obj && fn_8005A5AC(obj, meta))
        return obj;
    return 0;
}

static inline igS32 indexOf(DirObjectList* list, igObject* const& object) {
    for (igS32 i = 0; i < list->_08; i++)
        if (object == list->_10[i])
            return i;
    return -1;
}

/* vtable +0x8C: whether the object has this name. */
static inline igU8 hasName(igObject* obj, const char* name) {
    return (igU8)(igU32)((igObjectVt*)obj)->v0x08C((void*)name);
}

extern "C" void* fn_80099850(NamedList* self, const char* name) {
    if (strncmp(name, lbl_80203AD8, strlen(lbl_80203AD8)) == 0) {
        name += strlen(lbl_80203AD8);
        for (igS32 i = 0; i < self->_14->_08; i++)
            if (hasName(self->_14->_10[i], name))
                return fn_8009768C(self->_14->_10[i], 0);
    } else {
        for (igS32 i = 0; i < self->_14->_08; i++)
            if (hasName(self->_14->_10[i], name))
                return self->_14->_10[i];
    }
    return 0;
}

extern "C" igU8 fn_8009997C(NamedList* self, void* directory, igObject* object) {
    igU8 result = 0;
    Ref held(object);
    Ref entry(cast(held.p, lbl_80239688));
    void* pool = lbl_802334E4;
    if (entry.p) {
        char* name = copyName(entry.p, pool);
        if (indexOf(self->_14, entry.p) != -1 || self->find(name))
            result = fn_80038B0C(directory, self, name, object);
        poolFree(pool, name);
    } else {
        Ref other(cast(held.p, lbl_8023AB10));
        if (!lbl_8023972C) {
            lbl_8023972C = 1;
            lbl_80239728 = 0;
        }
        if (!lbl_80239728)
            lbl_80239728 = cast(
                (igObject*)fn_80056688(lbl_80239688, lbl_80203AD8 + 0xC), lbl_80233850);
        if (other.p) {
            Ref image(fn_8005BFD8(self->_14, lbl_80239728, other.p));
            if (image.p) {
                char* name = copyName(image.p, pool);
                igS32 prefix = strlen(lbl_80203AD8);
                char* full = (char*)((igObjectVt*)pool)->v0x0B4(
                    (void*)(strlen(name) + prefix + 1));
                sprintf(full, lbl_80203AD8 + 0x14, lbl_80203AD8, name);
                result = fn_80038B0C(directory, self, full, object);
                poolFree(pool, full);
                poolFree(pool, name);
            }
        }
    }
    return result;
}

/* Returns (through `out`, holding a reference) the listed object with the name of
 * `*object`, adding `*object` to the list when there is none. */
extern "C" void fn_80099D50(igObject** out, NamedList* self, igObject** object) {
    char* name = copyName(*object, lbl_802334E4);
    Ref found(self->find(name));
    if (!found.p) {
        fn_8005B9F8(self->_14, *object);
        found.set(*object);
    }
    poolFree(lbl_802334E4, name);
    *out = found.p;
    if (*out)
        (*out)->addRef();
}
