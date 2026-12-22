// REL unit .text 0x106B00..0x106DEC (game audio): play a sound entry and
// update the voice parameters.

#include "rel/sound_entry.h"

s32 fn_1_106B00(SoundEntry* self, f32* pos, f32* velocity, u8 looping, f32 t, f32 volume) {
    Source* source;
    s32 index = -1;
    for (s32 i = 0; i < 12; i++) {
        if (self->voices[i] != 0 && !(self->voices[i]->flags & 2) && self->voices[i]->source.p != 0) {
            index = i;
            self->voices[i]->flags = (self->voices[i]->flags & ~4u) | ((u32)looping << 2);
            self->voices[i]->flags = (self->voices[i]->flags & ~2u) | 2;
            break;
        }
    }
    if (index == -1) {
        return -1;
    }

    source = self->voices[index]->source.p;
    if (source->flags & 1) {
        fn_1_213D6C(source, self->minDist);
        fn_1_213D84(source, self->maxDist);
    }
    if (lbl_1_bss_43CDC->surround) {
        volume *= self->surroundScale;
    }
    fn_1_106C6C(self, index, pos, velocity, t, volume);
    fn_1_108590(self->voices[index]);
    return index;
}

static inline f32 clamp01(f32 v) {
    f32 limited = v < lbl_1_rodata_15E6C ? v : lbl_1_rodata_15E6C;
    if (limited > lbl_1_rodata_15E68) {
        return v < lbl_1_rodata_15E6C ? v : lbl_1_rodata_15E6C;
    }
    return lbl_1_rodata_15E68;
}

void fn_1_106C6C(SoundEntry* self, s32 index, f32* pos, f32* velocity, f32 t, f32 volume) {
    Voice* voice = self->voices[index];
    if (voice != 0) {
        Source* source = voice->source.p;
        if (source != 0) {
            if (source->flags & 1) {
                fn_1_213D14(source, pos);
                fn_1_213D40(source, velocity == 0 ? lbl_80239B10 : velocity);
            } else if ((!lbl_1_bss_43CDC->surround || !self->fixedPan) && pos != 0) {
                fn_1_213CB0(source, *pos);
            }
            f32 v = volume * (self->volRange * t + self->volBase);
            if (lbl_1_bss_43CDC->surround) {
                v *= self->surroundScale;
            }
            fn_1_214A54(source, clamp01(v));
            fn_1_213C98(source, self->pitchRange * t + self->pitchBase);
        }
    }
}
