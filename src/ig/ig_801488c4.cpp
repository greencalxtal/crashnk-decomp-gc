// Engine unit .text 0x801488C4..0x80148940: event dispatch to virtual handlers.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void fn_801488C4(void* self, const igS32* ev) {
    typedef void (*Handler)(void*, const igS32*);
    switch (*ev) {
    case 0:
        ((Handler)VFN(self, 0x58))(self, ev);
        break;
    case 1:
        ((Handler)VFN(self, 0x5C))(self, ev);
        break;
    default:
        if (FLD(void*, self, 0x8))
            ((Handler)VFN(self, 0x60))(self, ev);
        break;
    }
}
