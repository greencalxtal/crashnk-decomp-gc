// Engine unit .text 0x800C2E80..0x800C3298 (fn_800C2E80, fn_800C2FD4): two
// engine object destructors. fn_800C2E80 is the derived one (releases five
// counted members, runs the base destructor fn_800C2FD4, then deletes when the
// flag is positive); fn_800C2FD4 retargets the vtable, releases its members,
// destroys a 0x10-element array at +0xE8 and then runs the last base steps.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_802085AC[];
extern char lbl_80211E44[];
extern char lbl_801F1628[];
void fn_8008FFA8(void* self, igS16 flags);
void fn_80006FAC(void* array, void* dtor, igU32 size, igU32 count);
void* fn_800C2FD4(void* self, igS32 flags);
}

/* Drops one counted reference held at +off of self (destroyed at zero). */
static void release_at(void* self, igU32 off) {
    void* p = *(void**)((char*)self + off);
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_800C2FD4(void* self, igS32 flags) {
    if (!self)
        return 0;
    *(void**)self = (void*)lbl_80211E44;
    release_at(self, 0x12C);
    release_at(self, 0x128);
    fn_80006FAC((char*)self + 0xE8, (void*)fn_8008FFA8, 4, 0x10);
    release_at(self, 0x34);
    release_at(self, 0x30);
    release_at(self, 0x2C);
    release_at(self, 0x28);
    release_at(self, 0x24);
    release_at(self, 0x20);
    release_at(self, 0x1C);
    release_at(self, 0x18);
    *(void**)self = (void*)lbl_801F1628;
    release_at(self, 0x10);
    release_at(self, 0x08);
    if ((igS16)flags > 0)
        __dl__8igObjectFPv(self);
    return self;
}

extern "C" void* fn_800C2E80(void* self, igS32 flags) {
    if (!self)
        return 0;
    *(void**)self = (void*)lbl_802085AC;
    release_at(self, 0x454);
    release_at(self, 0x450);
    release_at(self, 0x434);
    release_at(self, 0x430);
    release_at(self, 0x42C);
    fn_800C2FD4(self, 0);
    if ((igS16)flags > 0)
        __dl__8igObjectFPv(self);
    return self;
}
