// ig unit .text 0x80048AC0-0x80048B18
// Engine unit: accessors of the malloc pool (size limit, alignment).
#include "ig/ig_malloc_pool.h"

extern "C" void fn_80048AC0(igResult* out, igMallocPool* self, igU64 limit) {
    self->limit = limit;
    *out = lbl_802339D8;
}

extern "C" igU64 fn_80048AD8(igMallocPool* self) {
    return self->limit;
}

extern "C" void fn_80048AE8(igResult* out, igMallocPool* self, igU16 alignment) {
    self->alignment = alignment;
    *out = lbl_802339D8;
}

extern "C" igU16 fn_80048AFC(igMallocPool* self) {
    return self->alignment;
}

extern "C" void fn_80048B04(igResult* out, igMallocPool* self, igU32 value) {
    self->_20 = value;
    *out = lbl_802339D8;
}
