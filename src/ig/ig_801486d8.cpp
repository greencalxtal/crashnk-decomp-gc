// Engine unit .text 0x801486D8..0x801486E4: byte getter of the data at +0x10.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" igU8 fn_801486D8(void* self) {
#ifdef PORT
    if (!self) return 0;
#endif
    return FLD(igU8, FLD(void*, self, 0x10), 0xC);
}
