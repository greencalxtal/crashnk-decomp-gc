// ig unit .text 0x80038A9C-0x80038B0C: resolve a table entry, store the vtable result in self+0x18.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void** fn_8002B0FC(void* a, igS32 b);

extern "C" void fn_80038A9C(void* self, void* ctx) {
    char* tbl = *(char**)(*(char**)((char*)ctx + 0x18) + 0x10);
    void** found = fn_8002B0FC(*(void**)(tbl + *(igS32*)((char*)self + 0x20) * 4), *(igS32*)((char*)self + 0x24));
    void* result = 0;
    if (found != 0)
        result = ((igObjectVt*)*found)->v0x054((void*)(igU32)*(igS32*)((char*)self + 0x1C));
    *(void**)((char*)self + 0x18) = result;
}
