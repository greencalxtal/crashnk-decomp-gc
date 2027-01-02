// REL unit .text 0x21690C..0x216B60: play/stop/pause/volume of the DSP-ADPCM
// music stream (types as in rel_215ad0.cpp). Names are local placeholders.

#include "dolphin/types.h"

struct AXVPB {          // sdk/dolphin/ax.h, fields used here
    char pad0[0x1C];
    u32 sync;           // 0x01C
    char pad20[0x126];
    u16 state;          // 0x146 pb.state
    u16 type;           // 0x148
    u16 vL;             // 0x14A pb.mix.vL
    u16 vDeltaL;        // 0x14C
    u16 vR;             // 0x14E pb.mix.vR
};

struct Channel {
    char pad0[0xA8];
    AXVPB* voice;       // 0xA8
    u32 aram;           // 0xAC
};

struct Owner {
    char pad0[0x18];
    u32 flags;          // 0x18
};

enum { OPEN = 2, PLAYING = 4, PAUSED = 8 };

struct Stream {
    u32 flags;          // 0x00
    u32 pad04[4];
    int numChannels;    // 0x14
    Channel ch[2];      // 0x18
    Owner* owner;       // 0x178

    bool isPlaying() const { return (flags & PLAYING) != 0; }
};

static inline void setState(AXVPB* v, u16 state) {
    v->sync |= 0x4;
    v->state = state;
}

extern "C" {
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
}

extern "C" void fn_1_21690C(Stream* s, int volume) {
    if (s->flags & OPEN) {
        int level = OSDisableInterrupts();
        for (int i = 0; i < s->numChannels; i++) {
            AXVPB* v = s->ch[i].voice;
            v->sync |= 0x14;
            v->state = 1;
            v->vL = volume;
            v->vR = volume;
        }
        s->flags = (s->flags & ~PLAYING) | PLAYING;
        if (s->owner) s->owner->flags = (s->owner->flags & ~PLAYING) | PLAYING;
        OSRestoreInterrupts(level);
    }
}

extern "C" void fn_1_2169C4(Stream* s) {
    int level = OSDisableInterrupts();
    for (int i = 0; i < s->numChannels; i++) {
        AXVPB* v = s->ch[i].voice;
        v->sync |= 0x4;
        v->state = 0;
    }
    s->flags &= ~PLAYING;
    if (s->owner) s->owner->flags &= ~PLAYING;
    OSRestoreInterrupts(level);
}

extern "C" void fn_1_216A54(Stream* s, u8 pause) {
    if (!pause && !s->isPlaying()) {
        s->flags &= ~PAUSED;
        return;
    }
    for (int i = 0; i < s->numChannels; i++) {
        AXVPB* v = s->ch[i].voice;
        setState(v, pause ? 0 : 1);
    }
    if (pause)
        s->flags = (s->flags & ~PAUSED) | PAUSED;
    else
        s->flags &= ~PAUSED;
}

extern "C" void fn_1_216AE8(Stream* s, int volume) {
    int level = OSDisableInterrupts();
    for (int i = 0; i < s->numChannels; i++) {
        AXVPB* v = s->ch[i].voice;
        v->sync |= 0x10;
        v->vL = volume;
        v->vR = volume;
    }
    OSRestoreInterrupts(level);
}
