// Engine unit .text 0x80052DFC..0x80052E84: grows the array of a serialized
// slot to the element count computed from the field stride (fn_80052DFC).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80053480(igResult* out, void* self, char* base, igU32 count,
                            void* allocator);
extern "C" void* fn_8005A8B4(char* base, igS32 size, igU16 stride);

extern "C" void fn_80052DFC(void* self, char* base) {
    if (!*(igU8*)((char*)self + 0x34))
        return;
    void* meta = *(void**)((char*)self + 0x3C);
    igU16 stride = (igU16)(igSize)((igObjectVt0*)meta)->v0x058();
    igS32 size = *(igS32*)((char*)self + 0x38);
    igResult result;
    fn_80053480(&result, self, base, (igU32)(size + stride - 1) / stride,
                fn_8005A8B4(base, size, stride));
}
