// main_rel unit .text 0xABAF0-0xAC650
// Sound cues of the external animations (manager: tu_0aab9c.cpp): each cue
// plays a sound when its animation passes a start time. fn_1_ABBC8 loads the
// cues from a CSV sheet. Names are local placeholders; only offsets, call
// targets and vtable slots are verified.
#include "fake_tgmath.h"

typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    void set(double ax, double ay, double az) { x = ax; y = ay; z = az; }
};

struct Mtx44 {
    f32 m[4][4];
};

struct RefNode {
    void* vtable;
    u32 refs;  // 0x04 (low 23 bits)
};

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void* alloc(u32 size, u32 align);  // vtable +0x20
    virtual void v24();
    virtual void v28();
    virtual void free(void* ptr);              // vtable +0x2C
};

struct Random {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual s32 below(u32 n);     // vtable +0x14
    virtual void v18();
    virtual void v1C();
    virtual f32 scaled(f32 max);  // vtable +0x20
};

struct Game {
    char pad0[0x60];
    void* f60;            // 0x60
    char pad64[0x34];
    Random random;        // 0x98
};

struct Clock {
    s32 pad[2];
    u32 dt;  // 0x08 (ms)
};
struct ClockHolder {
    s32 pad;
    Clock* clk;  // 0x04
};

struct Pool {
    s32 pad[2];
    s32 off;  // 0x08
};

struct Handle {
    char pad[0x40];
    u32 anim;  // 0x40
};

struct Reader {
    Allocator* allocator;  // 0x00
};

struct Mgr;

extern "C" {
extern void* lbl_1_bss_E78[];
extern Mgr* lbl_1_bss_2B3D4;
extern Game* lbl_1_bss_730;
extern ClockHolder* lbl_1_bss_84C0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_802408D8;
extern Pool* lbl_80242144;
extern char lbl_1_data_10970[];

void fn_800590E4(RefNode* p);
RefNode* fn_80130544(void* x);
void fn_80006E00(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800A6E3C(void* dst, const void* src);
void fn_80112E94(void* a, RefNode* b);
int strcmp(const char* a, const char* b);

Reader* fn_1_6EE4(void* g, char* name);
void fn_1_179630(Reader* reader, s32 flags);
u32 fn_1_1796E8(Reader* reader);
s32 fn_1_179780(Reader* reader, s32 row, s32 col);
f32 fn_1_1798B0(Reader* reader, s32 row, s32 col);
void fn_1_179B38(Reader* reader, s32 row, s32 col, char* out, s32 size);
u8 fn_1_179E94(Reader* reader, s32 row, s32 col);

f32 fn_1_6C238(Handle* h);
u32 fn_1_6C2FC(Handle* h, u32 anim);
void* fn_1_6C3DC(Handle* h, s32 node);

s32 fn_1_1031B8(void* mgr, char* name, Vec3* pos, Vec3* vel, int a, f32 volume, f32 f2);
void fn_1_1032D0(void* mgr, s32 id, Vec3* pos, Vec3* vel, f32 volume, f32 f2);
void fn_1_103308(void* mgr, s32 id);
u8 fn_1_103348(void* mgr, s32 id);
}

struct RefPtr {
    RefNode* ptr;
    RefPtr() : ptr(0) {}
    ~RefPtr() { Release(); }
    void Release() {
        RefNode* p = ptr;
        if (p != 0) {
            p->refs--;
            if ((p->refs & 0x7FFFFF) == 0) {
                fn_800590E4(p);
            }
        }
    }
    void Reset() { Release(); ptr = 0; }
    void Create(void* x) { Release(); ptr = fn_80130544(x); }
};

struct Attach {
    s32 node;    // 0x00
    RefPtr ref;  // 0x04
};

enum { VOLUME_VELOCITY = 0, VOLUME_RANDOM = 1 };
enum { POS_EXPORTED = 0, POS_CSV = 1 };

struct SoundCue {
    char name[0x100];   // 0x000
    char name2[0x100];  // 0x100 (alternative, may be empty)
    u32 anim;           // 0x200
    s32 repeat;         // 0x204 (1: random start after a pause)
    u32 startTime;      // 0x208 (ms; the pause when repeat is 1)
    u32 maxTime;        // 0x20C (ms; 0: no limit)
    s32 volumeMode;     // 0x210
    s32 posMode;        // 0x214
    Attach attach;      // 0x218
    Vec3 pos;           // 0x220
    u32 lastAnim;       // 0x22C
    u32 lastTime;       // 0x230
    s32 sound;          // 0x234 (-1: none)
    Vec3 prevPos;       // 0x238
    u8 hasPrev;         // 0x244
    u32 playTime;       // 0x248
    u32 waitTime;       // 0x24C
    u8 waiting;         // 0x250
    u32 start;          // 0x254
    f32 volume;         // 0x258

    void Init() {
        attach.ref.ptr = 0;
        lastAnim = 0;
        lastTime = 0;
        sound = -1;
        hasPrev = 0;
        playTime = 0;
        waitTime = 0;
        waiting = 0;
        volume = 0.0f;
        attach.ref.Reset();
    }
};

struct ArrayHeader {
    Allocator* allocator;  // 0x00
    s32 count;             // 0x04
};

extern "C" {
int fn_1_AAAC0(Mgr* self, char* name);
void fn_1_AB280(Mgr* self, const char* name, SoundCue* arr, int count);

SoundCue* fn_1_ABAF0(SoundCue* self, s16 flags) {
    if (self != 0) {
        self->attach.ref.Reset();
        if (self->sound != -1) {
            fn_1_103308(lbl_1_bss_43CDC, self->sound);
            self->sound = -1;
        }
        self->attach.~Attach();
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}

static inline void* AsType(void* obj) {
    if (obj != 0 && fn_8005A5AC(obj, lbl_802408D8)) return obj;
    return 0;
}

static inline SoundCue* NewCues(Allocator* allocator, u32 count) {
    ArrayHeader* head = (ArrayHeader*)allocator->alloc(count * sizeof(SoundCue) + sizeof(ArrayHeader), 4);
    if (head == 0) return 0;
    head->allocator = allocator;
    head->count = count;
    SoundCue* cue = (SoundCue*)(head + 1);
    for (int i = 0; i < head->count; i++, cue++) {
        if (cue != 0) cue->Init();
    }
    return (SoundCue*)(head + 1);
}

extern "C" {
void fn_1_ABBC8(char* fileName, Allocator* allocator) {
    const char* strings = lbl_1_data_10970;
    Mgr* mgr = lbl_1_bss_2B3D4;
    Reader* reader = fn_1_6EE4(lbl_1_bss_E78[0], fileName);
    if (reader == 0) return;
    fn_1_179780(reader, 0, 0);
    u32 row = 2;
    while (row < fn_1_1796E8(reader)) {
        char name[0x100];
        // The rows of one animation: the first has its name, the rest an empty cell.
        u32 count = 1;
        u32 r = row + 1;
        while (r < fn_1_1796E8(reader)) {
            if (!fn_1_179E94(reader, r, 0)) break;
            count++;
            r++;
        }
        fn_1_179B38(reader, row, 0, name, sizeof(name));
        if (fn_1_AAAC0(mgr, name) < 0) {
            row += count;
            continue;
        }
        SoundCue* cues = NewCues(allocator, count);
        for (u32 i = 0; i < count; i++) {
            char volumeMode[0x40];
            char posMode[0x40];
            SoundCue* cue = &cues[i];
            fn_1_179B38(reader, row, 1, cue->name, sizeof(cue->name));
            if (!fn_1_179E94(reader, row, 2)) {
                fn_1_179B38(reader, row, 2, cue->name2, sizeof(cue->name2));
            } else {
                cue->name2[0] = 0;
            }
            cue->anim = fn_1_179780(reader, row, 3);
            f32 start = fn_1_1798B0(reader, row, 4);
            cue->repeat = start >= 0.0f ? 0 : 1;
            start = 1000.0f * start;
            if (start < 0.0f) start = -start;
            cue->startTime = (u32)start;
            cue->start = cue->startTime;
            cue->maxTime = (u32)(1000.0f * fn_1_1798B0(reader, row, 5));
            fn_1_179B38(reader, row, 6, volumeMode, sizeof(volumeMode));
            if (strcmp(volumeMode, strings + 0xBC) == 0) {  // "velocity"
                cue->volumeMode = VOLUME_VELOCITY;
            } else if (strcmp(volumeMode, strings + 0xC8) == 0) {  // "random"
                cue->volumeMode = VOLUME_RANDOM;
            } else {
                cue->volumeMode = VOLUME_VELOCITY;
            }
            fn_1_179B38(reader, row, 7, posMode, sizeof(posMode));
            if (strcmp(posMode, strings + 0xD0) == 0) {  // "exported"
                cue->posMode = POS_EXPORTED;
                cue->attach.node = fn_1_179780(reader, row, 8);
            } else if (strcmp(posMode, strings + 0xDC) == 0) {  // "csv"
                cue->posMode = POS_CSV;
                f32 z = fn_1_1798B0(reader, row, 10);
                f32 y = fn_1_1798B0(reader, row, 9);
                f32 x = fn_1_1798B0(reader, row, 8);
                cue->pos.x = x;
                cue->pos.y = y;
                cue->pos.z = z;
            } else {
                cue->posMode = POS_CSV;
                cue->pos.x = 0.0f;
                cue->pos.y = 0.0f;
                cue->pos.z = 0.0f;
            }
            row++;
        }
        fn_1_AB280(mgr, name, cues, count);
    }
    fn_1_179630(reader, -1);
    reader->allocator->free(reader);
}

void fn_1_AC02C(SoundCue* self, Handle* h) {
    if (self->posMode == POS_EXPORTED && self->attach.ref.ptr == 0) {
        void* node = AsType(fn_1_6C3DC(h, self->attach.node));
        if (node != 0) {
            self->attach.ref.Create(lbl_1_bss_730->f60);
            fn_80112E94(node, self->attach.ref.ptr);
        }
        return;
    }

    u32 dt = lbl_1_bss_84C0->clk->dt;
    f32 seconds = 0.001f * (f32)dt;
    if (0.0f == seconds) return;
    u32 anim = h->anim;
    u32 length = fn_1_6C2FC(h, anim);
    f32 progress = length == 0 ? 0.0f : fn_1_6C238(h);
    if (progress < 0.0f) return;
    u32 time = (u32)(progress * (f32)length);
    if (anim != self->lastAnim) self->lastTime = 0;

    u8 wrapped = (time < self->lastTime && time != self->lastTime) || length == 0;
    u8 trigger = 0;
    if (!wrapped && anim == self->anim && time > self->start && self->lastTime <= self->start &&
        !self->waiting) {
        trigger = 1;
        self->playTime = 0;
    } else if (wrapped && anim == self->anim &&
               (time > self->start || self->lastTime <= self->start) && self->start <= length &&
               !self->waiting) {
        trigger = 1;
        self->playTime = 0;
    }

    Vec3 pos;
    Vec3 vel;
    if (self->posMode == POS_EXPORTED) {
        Mtx44 m;
        Mtx44 world;
        fn_800A6E3C(&world, (char*)self->attach.ref.ptr + lbl_80242144->off);
        fn_800A6E3C(&m, &world);
        pos = Vec3(m.m[3][0], m.m[3][1], m.m[3][2]);
        if (!self->hasPrev) {
            self->prevPos.set(pos.x, pos.y, pos.z);
            self->hasPrev = 1;
            return;
        }
        f32 rate = 1.0f / seconds;
        vel.set(pos.x, pos.y, pos.z);
        vel.x -= self->prevPos.x;
        vel.y -= self->prevPos.y;
        vel.z -= self->prevPos.z;
        vel.x *= rate;
        vel.y *= rate;
        vel.z *= rate;
        self->prevPos.set(pos.x, pos.y, pos.z);
    } else {
        pos.x = self->pos.x;
        pos.y = self->pos.y;
        pos.z = self->pos.z;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
    }

    switch (self->volumeMode) {
    case VOLUME_RANDOM:
        if (trigger) self->volume = lbl_1_bss_730->random.scaled(1.0f);
        break;
    case VOLUME_VELOCITY:
        self->volume = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
        break;
    }

    if (self->sound != -1) {
        u8 keep = 0;
        self->playTime += dt;
        if (!fn_1_103348(lbl_1_bss_43CDC, self->sound) &&
            (self->maxTime == 0 || self->playTime <= self->maxTime)) {
            keep = 1;
        }
        if (keep) {
            fn_1_1032D0(lbl_1_bss_43CDC, self->sound, &pos, &vel, self->volume, 1.0f);
        } else {
            fn_1_103308(lbl_1_bss_43CDC, self->sound);
            self->sound = -1;
            if (self->repeat == 1) {
                self->waitTime = 0;
                self->start = length * 2;
                self->waiting = 1;
            }
        }
    } else if (trigger) {
        char* name = self->name;
        if (self->name2[0] != 0 && lbl_1_bss_730->random.below(2) != 0) name = self->name2;
        self->sound = fn_1_1031B8(lbl_1_bss_43CDC, name, &pos, &vel, 1, self->volume, 1.0f);
    } else if (self->repeat == 1 && self->waiting) {
        self->waitTime += dt;
        if (self->waitTime > self->startTime) {
            self->start = lbl_1_bss_730->random.below(length);
            self->waiting = 0;
        }
    }
    self->lastAnim = anim;
    self->lastTime = time;
}
}
