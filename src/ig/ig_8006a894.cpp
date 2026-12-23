// Engine unit .text 0x8006A894..0x8006A950: parses a boolean from the name
// string at +0x8 (or the default name when it is null): 't'/'T' gives 1,
// 'f'/'F' gives 0, anything else returns 0 and leaves the output alone.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char* lbl_801FC674; // default name string
}

struct NameSlot {
    igU8 _00[8];
    char* name; // 0x08
};

static inline const char* nameOrDefault(const char* n) {
    return n ? n : lbl_801FC674;
}

extern "C" igS32 fn_8006A894(NameSlot* self, igU8* out) {
    if (nameOrDefault(self->name)[0] == 't') {
        *out = 1;
        return 1;
    }
    if (nameOrDefault(self->name)[0] == 'T') {
        *out = 1;
        return 1;
    }
    if (nameOrDefault(self->name)[0] == 'f') {
        *out = 0;
        return 1;
    }
    if (nameOrDefault(self->name)[0] == 'F') {
        *out = 0;
        return 1;
    }
    return 0;
}
