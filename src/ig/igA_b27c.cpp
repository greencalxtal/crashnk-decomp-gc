// Engine unit .text 0x8005B27C..0x8005B310: flushes a stream section: reads
// the argument's size, runs the writer and advances the position by the
// written amount (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
igS32 fn_80059B54(void* self, igS32 a, void* b, void* c, igU8 d);
}

extern "C" void fn_8005B27C(void* self, void* arg) {
    void* p = *(void**)((char*)self + 0x18);
    igS32 n = (igS32)((igObjectVt0*)arg)->v0x060();
    igS32 r = fn_80059B54(p, n, arg, *(void**)((char*)arg + 0xAC),
                          *(igU8*)((char*)arg + 0x94));
    igS32 m = (igS32)((igObjectVt0*)arg)->v0x060();
    ((igObjectVt*)arg)->v0x05C((void*)(m + r));
}
