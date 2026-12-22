// REL unit .text 0x106A44..0x106B00 (game audio): sound entry destructor.

#include "rel/sound_entry.h"

SoundEntry* fn_1_106A44(SoundEntry* self, s16 flag) {
    if (self != 0) {
        for (s32 i = 11; i >= 0; i--) {
            Voice* voice = self->voices[i];
            if (voice != 0) {
                voice->~Voice();
                self->heap->free(self->voices[i]);
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
