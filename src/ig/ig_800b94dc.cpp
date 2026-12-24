// Engine unit .text 0x800B94DC..0x800B95E0: reports the 23 graphics
// capabilities of a visual context, one "%d" value per capability name.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct CapabilityIds {
    igS32 v[23];
};
struct CapabilityNames {
    const char* v[23];
};

extern "C" {
extern const CapabilityIds lbl_801E7238;
extern const CapabilityNames lbl_801E7294;
extern char lbl_80208E20[]; /* "%d" */
int sprintf(char*, const char*, ...);
void fn_8002CE8C(void* out, int type, const char* name, const char* value);
}

class CapabilitySource : public igObject {
public:
    virtual igS32 getCapability(igS32 id); /* +0x50 */
};

extern "C" void fn_800B94DC(CapabilitySource* self, void* out) {
    CapabilityIds ids = lbl_801E7238;
    CapabilityNames names = lbl_801E7294;
    char text[128];

    for (int i = 0; i < 23; i++) {
        sprintf(text, lbl_80208E20, self->getCapability(ids.v[i]));
        fn_8002CE8C(out, 8, names.v[i], text);
    }
}
