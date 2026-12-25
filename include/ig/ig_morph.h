#ifndef IG_MORPH_H
#define IG_MORPH_H

/* Vertex morphing classes of the .text range 0x80118D40..0x8011A9FC. Class names are
 * not retail; layouts are what the functions read and write. */

#include "ig/ig_object.h"

#define VCALL(T, obj, off) ((T)(*(void**)((char*)*(void**)(obj) + (off))))

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800282F4(void* list, igS32 count, igS32 elementSize);
void* fn_8005A8B4(void* self);
}

/* Growable array: igFloatList, igIntList, object lists and the words of a bit set. */
template <class T>
struct MorphList {
    igU8 _00[8];
    igS32 count;
    igS32 cap;
    T* data;

    void setCount(igS32 n) {
        if (n >= 0) {
            if (n <= cap)
                count = n;
            else
                fn_800282F4(this, n, sizeof(T));
        }
    }
    void set(igS32 i, T v) {
        if (count != 0 && i >= 0 && i < count)
            data[i] = v;
    }
    void append(T v) {
        igS32 i = count;
        if (i < cap)
            count = i + 1;
        else
            fn_800282F4(this, i + 1, sizeof(T));
        data[i] = v;
    }
};

/* Reference returned by a factory: released at the end of the scope. */
struct MorphRef {
    igObject* p;
    MorphRef(void* o) : p((igObject*)o) {}
    ~MorphRef() {
        if (p)
            p->release();
    }
};

/* igSmartPointer assignment: take the new reference, drop the old one. */
template <class T>
inline void morphAssign(T*& slot, void* value) {
    if (value)
        ((igObject*)value)->addRef();
    if (slot)
        ((igObject*)slot)->release();
    slot = (T*)value;
}

#endif
