// REL unit .text 0x106E48..0x106E88 (game audio): true when the voice slot of
// the sound entry (rel_106540.cpp) can be reused.

#include "rel/sound_entry.h"

extern "C" s32 fn_1_106E48(SoundEntry* self, s32 index) {
    s32 free = 0;
    Voice* voice = self->voices[index];
    if (voice == 0 || ((voice->flags & 2) && !(voice->source.p->flags & 8))) {
        free = 1;
    }
    return free;
}
