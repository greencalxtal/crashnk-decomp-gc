// Engine unit .text 0x80148C68..0x80148D9C: event dispatch by id to on/off virtual handlers.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" igU32 lbl_80242718, lbl_8024271C, lbl_80242720, lbl_80242724;

extern "C" void fn_80148C68(void* self, const void* ev) {
    typedef void (*Handler)(void*);
    igU32 id = FLD(const igU32, ev, 0x8);
    igU8* data = FLD(igU8*, self, 0x8);
    if (id == lbl_80242718) {
        if (data[0xC])
            ((Handler)VFN(self, 0x5C))(self);
        else
            ((Handler)VFN(self, 0x60))(self);
    } else if (id == lbl_8024271C) {
        if (data[0xD])
            ((Handler)VFN(self, 0x64))(self);
        else
            ((Handler)VFN(self, 0x68))(self);
    } else if (id == lbl_80242720) {
        if (data[0xE])
            ((Handler)VFN(self, 0x6C))(self);
        else
            ((Handler)VFN(self, 0x70))(self);
    } else if (id == lbl_80242724) {
        if (data[0xF])
            ((Handler)VFN(self, 0x74))(self);
        else
            ((Handler)VFN(self, 0x78))(self);
    }
}
