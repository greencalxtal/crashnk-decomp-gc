// Engine unit .text 0x8002BBF8..0x8002BDB4: temporary probe object of the directory class (fn_8002BBF8).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char __vt__10igDataList[], __vt__16igTList_801F1880[], __vt__12igObjectList[], lbl_801F334C[], lbl_801F3138[];

static inline void dropRef(igObject** slot) {
    if (slot != 0 && *slot != 0)
        (*slot)->release();
}

struct Probe8002BBF8 {
    void* vtable;
    igU32 refCount;
    igU8 _08[0x14 - 8];
    char* name;
    igObject* ref18;
    igObject* ref1C;
    igU8 _20[8];
    igObject* ref28;
    igU8 _2C[0x38 - 0x2C];
    igObject* ref38;
};

extern "C" void* fn_8002BBF8() {
    Probe8002BBF8* o = (Probe8002BBF8*)__nw__8igObjectFUlP12igMemoryPool(0x3C, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vtable = __vt__10igDataList;
        o->vtable = __vt__16igTList_801F1880;
        o->vtable = __vt__12igObjectList;
        o->vtable = lbl_801F334C;
        o->vtable = lbl_801F3138;
        o->name = 0;
        o->ref18 = 0;
        o->ref1C = 0;
        o->ref28 = 0;
        o->ref38 = 0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vtable = lbl_801F3138;
        dropRef(&o->ref38);
        dropRef(&o->ref28);
        dropRef(&o->ref1C);
        dropRef(&o->ref18);
        if (&o->name != 0) {
            char* p = o->name;
            if (p != 0) {
                igU32* h = (igU32*)(p - 8);
                if (--h[1] == 0)
                    fn_8006BD54((void*)h[0], h);
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
