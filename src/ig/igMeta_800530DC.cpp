// Engine unit .text 0x800530DC..0x80053254: rebinds a serialized slot to the
// owner's live object, then updates the array of the slot (fn_800530DC).
// Same shape as igA_53050.cpp, with the two array-flavour branches.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80052F8C(void* self, char*);
extern "C" void fn_8004B418(void* p);
extern "C" void* fn_8004B3AC(igObject* o);
extern "C" igU32 fn_8004B34C(void* p);
extern "C" igObject* fn_8005A4DC(igObject* o, igS32 flag);
extern "C" igU8 fn_8005A5AC(void* field, void* value);
extern "C" void* lbl_80233850;
extern "C" void* lbl_802335B0;

extern "C" void fn_800530DC(void* self, char* base, char* source) {
    fn_80052F8C(self, base);
    igU32 offset = *(igU32*)((char*)self + 8);
    if (*(igU8*)((char*)self + 0x40)) {
        void* p = *(void**)(base + offset);
        if (p)
            fn_8004B418(p);
    }
    igObject* o = *(igObject**)(source + offset);
    *(void**)(base + offset) = o ? fn_8004B3AC(o) : 0;
    void* meta = *(void**)((char*)self + 0x3C);
    if (!meta)
        return;
    if (fn_8005A5AC(meta, lbl_80233850)) {
        igObject* src = *(igObject**)(source + offset);
        igObject** dst = *(igObject***)(base + offset);
        if (src && dst) {
            igS32 n = (igS32)(fn_8004B34C(src) >> 2);
            for (igS32 i = 0; i < n; i++) {
                igObject* e = ((igObject**)src)[i];
                dst[i] = e ? (igObject*)fn_8005A4DC(e, 1) : 0;
            }
        }
    } else if (fn_8005A5AC(meta, lbl_802335B0)) {
        igObject* src = *(igObject**)(source + offset);
        igObject** dst = *(igObject***)(base + offset);
        igS32 n = (igS32)(fn_8004B34C(src) >> 2);
        for (igS32 i = 0; i < n; i++) {
            igObject* e = ((igObject**)src)[i];
            dst[i] = e ? (igObject*)fn_8004B3AC(e) : 0;
        }
    }
}
