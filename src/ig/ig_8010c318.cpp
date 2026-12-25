// ig unit .text 0x8010C318-0x8010C324: marks the environment map as stale.

#include "ig/ig_object.h"

struct EnvMapFlag {
    igU8 _00[0x3C];
    igU8 _3C;
};

extern "C" void fn_8010C318(EnvMapFlag* self) { self->_3C = 0; }
