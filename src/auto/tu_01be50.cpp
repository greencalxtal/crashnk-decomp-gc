// REL unit .text 0x1BE50..0x1C4B4: chase-camera director. Each frame it may
// re-pick the active camera (fn_1_1BF24 decides when, fn_1_1C040 scores the
// candidates), then runs the current one.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

// fn_1_1BAFC block: retail offsets 0x8..0x34.
struct Params {
    void* pool;     // 0x00
    void* vtbl;     // 0x04
    f32 minTime;    // 0x08
    f32 maxTime5;   // 0x0C
    f32 maxTime6;   // 0x10
    f32 maxTime7;   // 0x14
    f32 maxTime8;   // 0x18
    f32 randScale;  // 0x1C
    f32 keep;       // 0x20
    f32 oldest;     // 0x24
    f32 bonus3;     // 0x28
    f32 bonus8;     // 0x2C
    f32 related;    // 0x30
    f32 bonus7;     // 0x34
};

struct EntryHead {
    s32 field0;
};

struct Entry : EntryHead {
    virtual void v08();
    virtual void v0C(void* a, void* b);
};

struct Director {
    void* pool;        // 0x00
    void* vtbl;        // 0x04
    s32 player;        // 0x08
    u32 lastUsed[10];  // 0x0C
    Params* params;    // 0x34
    s32 current;       // 0x38
    f32 timer;         // 0x3C
    u8 prevFlag;       // 0x40
};

struct TimeRec {
    u8 pad0[0x8];
    u32 delta;  // 0x08
    u32 now;    // 0x0C
};

struct TimeHolder {
    void* f0;
    TimeRec* rec;  // 0x04
};

struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 scale(f32 range);
};

struct Glob730 {
    u8 pad0[0x98];
    Rng rng;  // 0x98
};

struct PlayerState {
    u8 pad0[0x20];
    u8 f20;  // 0x20
    u8 pad21[0x13];
    u8 f34;  // 0x34
};

struct Player {
    u8 pad0[0x8];
    PlayerState* state;  // 0x08
    u8 pad0C[4];
    u32 flags;  // 0x10
};

struct Game {
    u8 pad0[0x8C];
    u8 f8C;  // 0x8C
    u8 pad8D[0xF3];
    s32 mode180;  // 0x180
};

extern "C" TimeHolder* lbl_1_bss_84C0;
extern "C" Glob730* lbl_1_bss_730;
extern "C" void* lbl_1_bss_12C5C;
extern "C" Game* lbl_1_bss_28B0;
extern "C" f32 lbl_1_bss_5970;
extern "C" s8 lbl_1_bss_5974;

extern "C" Player* fn_1_4ED10(void* mgr, s32 index);
extern "C" u8 fn_1_19824(Entry* camera, bool isCurrent);
extern "C" u8 fn_1_1CA0C(Entry* camera);
extern "C" u8 fn_1_1CBF4(Entry* camera);
extern "C" u8 fn_1_1DB30(Entry* camera, bool isCurrent);
extern "C" u8 fn_1_1E5DC(Entry* camera, bool isCurrent);
extern "C" u8 fn_1_1F884(Entry* camera, bool isCurrent);
extern "C" u8 fn_1_1FCF4(Entry* camera);

extern "C" bool fn_1_1BF24(Director* self, Entry** entries);
extern "C" void fn_1_1C040(Director* self, Entry** entries);
extern "C" u8 fn_1_1C430(Director* self);

#pragma fp_contract off
#pragma pool_data off

extern "C" void fn_1_1BE50(Director* self, Entry** entries, void* a, void* b) {
    TimeRec* rec = lbl_1_bss_84C0->rec;
    u32 now = rec->now;
    self->timer += 0.001f * (f32)rec->delta;
    if (fn_1_1BF24(self, entries)) {
        fn_1_1C040(self, entries);
    }
    self->lastUsed[self->current] = now;
    entries[self->current]->v0C(a, b);
}

extern "C" bool fn_1_1BF24(Director* self, Entry** entries) {
    u8 force = fn_1_1C430(self);
    Params* params = self->params;
    if (self->timer >= params->minTime) {
        bool r;
        switch ((u32)self->current) {
        case 1:
            r = 1;
            break;
        case 3:
            r = !fn_1_1CBF4(entries[3]);
            break;
        case 5:
            r = self->timer > params->maxTime5;
            break;
        case 6:
            r = self->timer > params->maxTime6;
            break;
        case 7:
            r = self->timer > params->maxTime7;
            break;
        case 8: {
            bool done = false;
            if (self->timer > params->maxTime8 || !fn_1_1FCF4(entries[8])) {
                done = true;
            }
            r = done;
            break;
        }
        default:
            r = 1;
            break;
        }
        if (force) {
            r = 1;
        }
        return r;
    }
    return 0;
}

extern "C" void fn_1_1C040(Director* self, Entry** entries) {
    u32 now = lbl_1_bss_84C0->rec->now;
    u8 enabled[10];
    for (s32 i = 0; i < 10; i++) {
        enabled[i] = 0;
    }
    enabled[1] = fn_1_19824(entries[1], self->current == 1);
    enabled[3] = fn_1_1CA0C(entries[3]);
    enabled[5] = fn_1_1DB30(entries[5], self->current == 5);
    enabled[6] = fn_1_1E5DC(entries[6], self->current == 6);
    enabled[7] = 1;
    enabled[8] = fn_1_1F884(entries[8], self->current == 8);

    f32 score[10];
    for (s32 j = 0; j < 10; j++) {
        score[j] = lbl_1_bss_730->rng.scale(self->params->randScale);
    }

    // retail has no null check on the player
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if ((player->flags & 4) && player->state->f20 != 0) {
        if (!lbl_1_bss_5974) {
            lbl_1_bss_5974 = 1;
            lbl_1_bss_5970 = 50.0f;
        }
        if (enabled[5]) {
            score[5] += lbl_1_bss_5970;
        } else {
            score[1] += lbl_1_bss_5970;
        }
    }

    u32 best = now;
    s32 pick = -1;
    for (s32 k = 0; k < 10; k++) {
        if (enabled[k] && self->lastUsed[k] < best) {
            best = self->lastUsed[k];
            pick = k;
        }
    }
    if (pick != -1) {
        score[pick] += self->params->oldest;
    }

    u8 flag = 1;
    Game* game = lbl_1_bss_28B0;
    if (game->f8C == 0 && game->mode180 != 5) {
        flag = 0;
    }
    if (!flag) {
        score[7] += self->params->bonus7;
    }

    score[self->current] += self->params->keep;
    score[3] += self->params->bonus3;
    score[8] += self->params->bonus8;

    switch (self->current) {
    case 6:
        score[8] += self->params->related;
        score[5] += self->params->related;
        break;
    case 5:
        score[8] += self->params->related;
        score[6] += self->params->related;
        score[1] += self->params->related;
        break;
    case 8:
        score[6] += self->params->related;
        score[5] += self->params->related;
        break;
    case 1:
        score[8] += self->params->related;
        score[7] += self->params->related;
        score[5] += self->params->related;
        break;
    case 7:
        score[1] += self->params->related;
        break;
    }

    f32 top = -100.0f;
    s32 choice = -1;
    for (s32 m = 0; m < 10; m++) {
        if (enabled[m] && score[m] > top) {
            top = score[m];
            choice = m;
        }
    }
    self->current = choice;
    self->timer = 0.0f;
}

static inline u8 stateFlag34(const PlayerState* state) {
    return state->f34;
}

extern "C" u8 fn_1_1C430(Director* self) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (player == 0 || !(player->flags & 4)) {
        return 0;
    }
    u8 r = 0;
    u8 v = stateFlag34(player->state);
    if (self->prevFlag && !v) {
        r = 1;
    }
    self->prevFlag = v;
    return r;
}
