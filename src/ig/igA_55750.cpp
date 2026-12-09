// Engine unit .text 0x80055750..0x800557E8: dispatches one of four vtable
// slots by an index (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igS32 fn_80055750(void* self, void* a, void* b, igS32 which) {
    switch (which) {
    case 0:
        return (igS32)((igObjectVt2*)self)->v0x0A8(a, b);
    case 1:
        return (igS32)((igObjectVt2*)self)->v0x0AC(a, b);
    case 2:
        return (igS32)((igObjectVt2*)self)->v0x0B0(a, b);
    case 3:
        return (igS32)((igObjectVt2*)self)->v0x0B4(a, b);
    default:
        return 0;
    }
}
