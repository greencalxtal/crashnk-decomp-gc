// Dolphin SDK: GXSetNumIndStages (GXBump), carve 0x80191B28..0x80191B50.
// Source: doldecomp/dolsdk2004 src/gx/GXBump.c.

#include <dolphin/gx.h>
#include <dolphin/gx/__gx.h>

extern "C" void GXSetNumIndStages(u8 nIndStages) {
    SET_REG_FIELD(0, gx->genMode, 3, 16, nIndStages);
    gx->dirtyState |= 6;
}
