// ig unit (fn_8012E2EC, fn_8012E3F0): grow an object list with freshly created elements, and
// remove one element by swapping it with the last live one.
#include "ig/ig_object.h"

extern "C" void fn_8005BAB8(void* list, igS32 count);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void fn_80059354(void* obj);

struct ObjList : igObject {
    igS32 count;    // +8
    igS32 _0C;
    igObject** data;  // +0x10
    igS32 used;     // +0x14
    igS32 growBy;   // +0x18
    igU8 owns;      // +0x1C

    bool valid(igS32 i) const { return i >= 0 && i < count; }
    igS32 indexOf(igObject* const& o) const {
        for (igS32 i = 0; i < count; i++)
            if (o == data[i])
                return i;
        return -1;
    }
};

typedef igObject* (*Factory)(void* pool);

extern "C" void fn_8012E2EC(ObjList* self, Factory create) {
    igS32 n = self->growBy + self->count;
    fn_8005BAB8(self, n);
    void* pool = fn_8005A8B4(self);
    for (igS32 i = self->used; i < n; i++) {
        igObject* o = create(pool);
        if (o != 0)
            o->addRef();
        if (self->data[i] != 0)
            self->data[i]->release();
        if (self->count != 0 && self->valid(i))
            self->data[i] = o;
        o->release();
    }
}

extern "C" void fn_8012E3F0(ObjList* self, igObject* obj) {
    igS32 i = self->indexOf(obj);
    if (i >= 0) {
        if (self->owns)
            fn_80059354(obj);
        self->used--;
        igS32 last = self->used;
        if (last != i && self->count != 0 && self->valid(last) && self->valid(i)) {
            igObject* t = self->data[last];
            self->data[last] = self->data[i];
            self->data[i] = t;
        }
    }
}
