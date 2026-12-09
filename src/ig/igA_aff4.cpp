// Engine unit .text 0x8005AFF4..0x8005B1E8: stream helper methods of an engine
// object: flush a section, refresh the owner, account the written bytes and
// forward a flag (5 functions).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
igS32 fn_800596C4(void* self, igS32 a, void* b, void* c, igU8 d);
void fn_8005AE18(void* self, igObject* other);
igS32 fn_80056EA0(void* a, void* b);
igS32 fn_800595EC(void* self);
void fn_80058BDC(void* self, void* a);
}

extern "C" void fn_8005AFF4(void* self, void* arg) {
    igS32 n = (igS32)((igObjectVt0*)arg)->v0x060();
    igS32 r = fn_800596C4(*(void**)((char*)self + 0x18), n, arg,
                          *(void**)((char*)arg + 0xAC), *(igU8*)((char*)arg + 0x94));
    ((igObjectVt*)arg)->v0x05C((void*)(n + r));
}

typedef igS32 (*SlotFn)(void*);

extern "C" void fn_8005B074(void* self) {
    void* p = *(void**)((char*)self + 0x18);
    if (p) {
        void* q = ((igObjectVt0*)p)->v0x04C();
        SlotFn fn = *(SlotFn*)((char*)q + 0x40);
        if (fn) {
            igS32 r = fn(q);
            fn_8005AE18(self, (igObject*)r);
        }
    }
}

extern "C" void fn_8005B0D8(void* self, void* arg) {
    void* p = *(void**)((char*)self + 0x18);
    void* q = ((igObjectVt0*)p)->v0x04C();
    SlotFn fn = *(SlotFn*)((char*)q + 0x40);
    void* r = q;
    if (fn)
        r = (void*)fn(q);
    *(igS32*)((char*)self + 0x2C) = fn_80056EA0(*(void**)((char*)arg + 0xAC), r);
    igS32 n = fn_800595EC(p);
    *(igS32*)((char*)arg + 0x80) += n;
    *(igS32*)((char*)arg + 0x7C) += 1;
}
