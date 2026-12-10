// Engine unit .text 0x80054C0C..0x80054C9C: resizes the element buffer of a
// meta field to the element size reported by its owner (fn_80054C0C).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igU32 fn_8004B34C(void* p);
extern "C" void* fn_8005A6D8(void* self, igU16 size, igS32 flag);
extern "C" void fn_8005A7D0(void* self, void* buffer);

extern "C" void fn_80054C0C(void* self) {
    *(igU16*)((char*)self + 0x14) = (igU16)(igSize)((igObjectVt0*)self)->v0x058();
    void* buffer = *(void**)((char*)self + 0x20);
    if (!buffer) {
        *(void**)((char*)self + 0x20) =
            fn_8005A6D8(self, *(igU16*)((char*)self + 0x14), 1);
        return;
    }
    if ((igS32)*(igU16*)((char*)self + 0x14) > (igS32)fn_8004B34C(buffer)) {
        fn_8005A7D0(self, buffer);
        *(void**)((char*)self + 0x20) =
            fn_8005A6D8(self, *(igU16*)((char*)self + 0x14), 1);
    }
}
