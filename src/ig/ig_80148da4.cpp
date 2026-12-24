// Engine unit .text 0x80148DA4..0x80148DB0: getter.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void* fn_80148DA4(void* self) { return FLD(void*, FLD(void*, self, 0x8), 0x20); }
