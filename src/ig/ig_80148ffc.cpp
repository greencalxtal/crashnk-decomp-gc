// Engine unit .text 0x80148FFC..0x8014914C: four byte setters, each posting an event on change.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

struct EventMsg {
    igS32 kind;
    void* source;
    igU32 id;
};
extern "C" void fn_8014F1B4(void* self, void* msg);

static inline void post(void* to, void* source, igU32 id) {
    EventMsg msg;
    msg.kind = 2;
    msg.source = source;
    msg.id = id;
    fn_8014F1B4(to, &msg);
}

extern "C" igU32 lbl_80242718, lbl_8024271C, lbl_80242720, lbl_80242724;

extern "C" void fn_80148FFC(void* self, igU32 value) {
    igU8* flag = (igU8*)self + 0xC;
    if (*flag != (igU8)value) {
        *flag = (igU8)value;
        post(self, 0, lbl_80242718);
    }
}

extern "C" void fn_80149050(void* self, igU32 value) {
    igU8* flag = (igU8*)self + 0xD;
    if (*flag != (igU8)value) {
        *flag = (igU8)value;
        post(self, 0, lbl_8024271C);
    }
}

extern "C" void fn_801490A4(void* self, igU32 value) {
    igU8* flag = (igU8*)self + 0xE;
    if (*flag != (igU8)value) {
        *flag = (igU8)value;
        post(self, 0, lbl_80242720);
    }
}

extern "C" void fn_801490F8(void* self, igU32 value) {
    igU8* flag = (igU8*)self + 0xF;
    if (*flag != (igU8)value) {
        *flag = (igU8)value;
        post(self, 0, lbl_80242724);
    }
}
