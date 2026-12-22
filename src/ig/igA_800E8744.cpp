// Engine unit .text 0x800E8744..0x800E883C: binding of texture entries to the
// stages of the GX render context (3 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_tex_state.h"

struct RenderStats {
    igU8 _00[0x1C];
    igF32 texBinds;  // +0x1C
    igU8 _20[4];
};

extern "C" {
extern RenderStats lbl_8023A278;
extern const igF32 lbl_801E75DC;  // 1.0f
void fn_800E7FD8(TexState* self, TexEntry* tex);
}

extern "C" igS32 fn_800E8744(TexState* self, igS32 idx, igS32 stage) {
    if (idx == -1) {
        self->texIdx[stage] = idx;
    } else {
        TexEntry* tex = &self->texPool->tex[idx];
        if (tex->dirty != 0)
            fn_800E7FD8(self, tex);
        lbl_8023A278.texBinds += lbl_801E75DC;
        self->texIdx[stage] = idx;
    }
    self->flags |= 0x800;
    return 1;
}

extern "C" igS32 fn_800E87EC(TexState* self, igS32 idx) {
    TexEntry* tex = &self->texPool->tex[idx];
    if (tex->dirty != 0)
        fn_800E7FD8(self, tex);
    return 1;
}

extern "C" igS32 fn_800E882C(TexState* self, igS32 stage) {
    return self->texIdx[stage];
}
