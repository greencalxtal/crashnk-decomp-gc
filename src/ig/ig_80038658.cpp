// ig unit .text 0x80038658-0x800386B4: look up an index in ctx table, pass to vtable slot 0x50.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igS32 fn_8002AC84(void* a, igS32 b);

extern "C" void fn_80038658(void* self, void* ctx) {
    char* tbl = *(char**)(*(char**)((char*)ctx + 0x18) + 0x10);
    void* entry = *(void**)(tbl + *(igS32*)((char*)self + 0x1C) * 4);
    igS32 v = fn_8002AC84(entry, *(igS32*)((char*)self + 0x20));
    ((igObjectVt*)self)->v0x050((void*)(igU32)v);
}
