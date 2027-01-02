// ig unit .text 0x80039518-0x80039574: virtual call slot 0x60, then a callback on its result.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

struct IgVirt22 {
    IG_MWCC_VT_HEADER();
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40();
    virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual void* get(void* a, igS32 flag, void* b);
};

extern "C" void fn_80039518(void* self, void* a, void* b, void (*cb)(void*, void*), void* c) {
    void* r = ((IgVirt22*)self)->get(a, 1, b);
    cb(r, c);
}
