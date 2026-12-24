// Engine unit .text 0x8014875C..0x80148768: byte getter of the data at +0x10.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" igU8 fn_8014875C(void* self) {
    return FLD(igU8, FLD(void*, self, 0x10), 0xF);
}
