// Engine unit .text 0x800532E4..0x800533C8: prints the serialized slot and
// walks the array it points at, handing every element to fn_80059D78
// (fn_800532E4).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" char lbl_801F9B40[];
extern "C" void* lbl_80233850;
extern "C" igU32 fn_8004B34C(void* p);
extern "C" void fn_80059D78(void* element, void* a, void* b);
extern "C" igU8 fn_8005A5AC(void* field, void* value);
extern "C" void fn_8005E220(const char* format, ...);
extern "C" void fn_8005E4F8();

extern "C" void fn_800532E4(void* self, char* base, void* arg2, void* arg3) {
    void* p = *(void**)(base + *(igU32*)((char*)self + 8));
    fn_8005E220(lbl_801F9B40, arg3, *(char**)((char*)self + 0xC), p);
    fn_8005E4F8();
    if (!arg2 || !p)
        return;
    void* meta = *(void**)((char*)self + 0x3C);
    igU32 stride = (igU32)(igSize)((igObjectVt*)meta)->v0x05C(meta);
    igU32 n = fn_8004B34C(p) / stride;
    if (fn_8005A5AC(meta, lbl_80233850)) {
        for (igU32 i = 0; i < n; i++) {
            void* e = ((void**)p)[i];
            if (e)
                fn_80059D78(e, arg2, arg3);
        }
    }
}
