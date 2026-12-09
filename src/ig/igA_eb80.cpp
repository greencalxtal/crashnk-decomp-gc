// Engine unit .text 0x8005EB80..0x8005EC3C: feeds every element of a list
// to a sink's vtable slot +0x54 by reference (1 function).
#include "ig/ig_object.h"

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void vf19(igRef<igObject>* value); // +0x54
};

extern "C" void fn_8005EB80(void* self) {
    void* list = *(void**)((char*)self + 0x14);
    igS32 count = *(igS32*)((char*)list + 8);
    for (igS32 i = 0; i < count; i++) {
        igRef<igObject> local = ((igObject**)*(void**)((char*)list + 0x10))[i];
        ((igVt*)*(void**)((char*)self + 0x10))->vf19(&local);
    }
}
