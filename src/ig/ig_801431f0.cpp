// Engine unit .text 0x801431F0..0x80143354 (fn_801431F0 box update, fn_80143308 message hook).
// fn_801431F0 keeps a min box of the ids listed in an object's array: each id's box is merged
// into the local one (component `self->_28` replaced by the id's own value), then fn_80148768 is called.
// fn_80143308 forwards a message to the object at +0xC through its virtual slot 0x64 when the
// message's id matches lbl_80242728.
#include "ig/ig_twins.h"

extern "C" void* fn_8014878C(igU32 id);
extern "C" void* fn_801487B8(igU32 id);
extern "C" void fn_80148768(igU32 id, float* box);
extern "C" igU32 lbl_80242728;

extern "C" void fn_801431F0(void* self) {
#ifdef PORT
    if (!self) return;
#endif
    void* box = *(void**)((char*)self + 8);
#ifdef PORT
    if (!box) return;
#endif
    void* hdr = *(void**)((char*)box + 0x24);
#ifdef PORT
    if (!hdr) return;
#endif
    igS32 count = *(igS32*)((char*)hdr + 8);
    igU32* ids = *(igU32**)((char*)hdr + 0x10);
    for (igS32 i = 0; i < count; i++) {
        float v[3];
        v[0] = *(float*)((char*)box + 0x10);
        v[1] = *(float*)((char*)box + 0x14);
        v[2] = *(float*)((char*)box + 0x18);
        igU32 id = ids[i];
        float* src = (float*)fn_8014878C(id);
        switch (*(igS32*)((char*)self + 0x28)) {
        case 0:
            v[0] = src[0];
            break;
        case 1:
            v[1] = src[1];
            break;
        case 2:
            v[2] = src[2];
            break;
        }
        float* lim = (float*)fn_801487B8(id);
        for (int k = 0; k < 3; k++) {
            if (v[k] > lim[k])
                v[k] = lim[k];
        }
        fn_80148768(id, v);
    }
}

extern "C" void fn_80143308(void* self, void* msg) {
    if (*(igU32*)((char*)msg + 8) == lbl_80242728) {
        void* target = *(void**)((char*)self + 0xC);
        if (target != 0) {
            void (*slot)(void*) = *(void (**)(void*))(*(char**)target + 0x64);
            slot(target);
        }
    }
}
