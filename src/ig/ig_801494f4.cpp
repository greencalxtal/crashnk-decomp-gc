// Engine unit .text 0x801494F4..0x801496CC: meta registration (fn_801494F4) and object-slot swap (fn_801495FC).
#include "ig/ig_twins.h"

extern "C" void* lbl_80242710;
extern "C" void* lbl_80242738;
extern "C" char lbl_8021FCF0[];
extern "C" igF32 lbl_801E7FB8;
extern "C" igF32 lbl_801E7FC0;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_8001F2FC(void* field, igS32 value);
extern "C" void fn_800ADC60(void* field, const igF32* v);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern "C" void fn_8011D09C(void* self);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_800A22E0(void* pool);
extern "C" void fn_800B10E8(void* self, const igF32* arg);

static void* ensureGlobal(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" void fn_801494F4() {
    void* meta = lbl_80242710;
    char* tbl = lbl_8021FCF0;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x1c, 7);
    igU8* f = (igU8*)fn_80056674(meta, idx);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242738);
    f[0x3c] = 0;
    fn_8001F2FC(fn_80056674(meta, idx + 1), 1);
    igF32 v[3] = {lbl_801E7FB8, lbl_801E7FB8, lbl_801E7FB8};
    fn_800ADC60(fn_80056674(meta, idx + 5), v);
    fn_80056738(meta, tbl + 0x88, tbl + 0xa4, tbl + 0xc0, idx);
}

static void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

extern "C" void fn_801495FC(void* self) {
    igU8* s = (igU8*)self;
    fn_8011D09C(self);
    igObject* u = (igObject*)fn_800A22E0(fn_8005A8B4(self));
    igF32 v[3] = {lbl_801E7FC0, lbl_801E7FC0, lbl_801E7FC0};
    fn_800B10E8(u, v);
    if (u)
        u->addRef();
    releaseRef(*(void**)(s + 0x0c));
    *(igObject**)(s + 0x0c) = u;
    if (u)
        u->release();
}
