// Engine unit .text 0x8005B310..0x8005B480: binds the current element to the
// object's +0x1C slot (from the +0x2C index or the +0x20 stream) and forwards
// the resolved entry to the +0x50 slot (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void* fn_80056AE8(void* self);
void* fn_800562CC(void* self, void* a);
}

extern "C" void fn_8005B310(void* self, void* arg) {
    igS32 idx = *(igS32*)((char*)self + 0x2C);
    if (idx == -1) {
        igObject* p = (igObject*)fn_80056AE8(*(void**)((char*)self + 0x20));
        if (p)
            p->addRef();
        igObject* old = *(igObject**)((char*)self + 0x1C);
        if (old)
            old->release();
        *(igObject**)((char*)self + 0x1C) = p;
    } else {
        void* container = *(void**)((char*)arg + 0xAC);
        igObject** data = *(igObject***)((char*)container + 0x10);
        igObject* p = data[idx];
        if (p)
            p->addRef();
        igObject* old = *(igObject**)((char*)self + 0x1C);
        if (old)
            old->release();
        *(igObject**)((char*)self + 0x1C) = p;
    }
    igObject* q = *(igObject**)((char*)self + 0x1C);
    if (q) {
        igObject* r = (igObject*)fn_800562CC(q, *(void**)((char*)arg + 0x108));
        if (r == 0) {
            *(igU8*)((char*)arg + 0xFC) = 1;
            ((igObjectVt*)self)->v0x050(0);
        } else {
            ((igObjectVt*)self)->v0x050(r);
            r->release();
        }
    } else {
        ((igObjectVt*)self)->v0x050(0);
    }
}
