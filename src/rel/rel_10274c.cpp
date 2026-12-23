// REL unit .text 0x10274C..0x1030E0 (carved from auto/tu_10274c).
//
// Game audio manager methods: per-frame listener update (fn_1_10274C), the
// table loaders for front end / boot / in-game, and the per-race-phase voice
// group switches.
//
// Names are local placeholders.

typedef unsigned char u8;
typedef int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Matrix {
    f32 m[16];
};

struct Node {
    char pad00[0x3C];
    Vec3 pos; // 0x3C
};

struct Player {
    void** vt; // 0x00
    char pad04[0xC];
    Node* node; // 0x10
};

struct Emitter {
    char pad00[0xC];
    void** vt; // 0x0C
};

struct Fx {
    char pad00[0x1C];
    f32 volume; // 0x1C
};

struct AudioMgr {
    char pad000[0x294];
    Player* player; // 0x294
    char pad298[0x8];
    s32 f2A0; // 0x2A0
    char pad2A4[0x8];
    void** banks;    // 0x2AC
    char pad2B0[0x4];
    s32 bankCount; // 0x2B4
    s32 voicesA;     // 0x2B8
    s32 voicesB;     // 0x2BC
    char musicA[0x4];  // 0x2C0
    char musicB[0x4];  // 0x2C4
    void* emitters;     // 0x2C8
    s32 emitterCount;   // 0x2CC
    void* regions;      // 0x2D0
    s32 regionCount;    // 0x2D4
    char pad2D8[0x4];
    Fx* fx; // 0x2DC
    char pad2E0[0x19];
    u8 split;      // 0x2F9
    u8 voicesDone; // 0x2FA
    u8 pad2FB;
    u8 lastLap;   // 0x2FC
    u8 finalLap;  // 0x2FD
};

struct Settings {
    char pad00[0x54];
    void* pools; // 0x54
    char pad58[0x28];
    s32 f80; // 0x80
};

struct Game {
    char pad000[0x4C];
    s32 players; // 0x4C
    char pad050[0x10];
    s32 mode; // 0x60
    char pad064[0x118];
    s32 track; // 0x17C
};

struct Scene {
    char pad0[0x4];
    struct Inner {
        char pad0[0xC];
        void* listener; // 0x0C
    }* inner;           // 0x04
};

extern "C" {
extern Settings* lbl_1_bss_730;
extern Game* lbl_1_bss_28B0;
extern Scene* lbl_1_bss_84C0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_1E11C;
extern s32 lbl_802339D8;
extern Matrix lbl_802399F0;
extern char lbl_1_data_15888[];
extern char lbl_1_data_15978[];
extern char lbl_1_data_15988[];
extern char lbl_1_data_1599C[];
extern char lbl_1_data_159B0[];
extern char lbl_1_data_15A88[];
extern char lbl_1_data_15A90[];
extern char lbl_1_data_15AB4[];
extern char lbl_1_data_15AC0[];
extern f32 lbl_1_data_AB54;

const Matrix* fn_1_10B98(void*, s32);
void fn_800A82D4(s32* status, Matrix* dst, const Matrix* src);
void fn_1_213BBC(Node*, const Matrix*);
void fn_1_108188(void*, Vec3*);
void fn_1_106F9C(void*);
void* fn_1_136A10(void* pools, s32 index);
void fn_1_6DD8(void* loader, const char* name, void* pool, s32, s32, s32, s32, s32, s32);
char* fn_1_AE5EC(s32 track);
void fn_1_13A2DC(char* dst, s32 size, const char* fmt, ...);
char* fn_1_13A368(char* dst, const char* src, s32 size);
char* strstr(const char*, const char*);
void fn_1_104860(AudioMgr*);
void fn_1_10476C(AudioMgr*);
void fn_1_104B70(AudioMgr*);
void fn_1_104CE8(AudioMgr*);
void fn_1_104DD4(AudioMgr*, s32, s32);
void fn_1_105170(AudioMgr*, const char*);
void fn_1_105260(AudioMgr*, const char*, s32, void*, void*);
void fn_1_1053F4(AudioMgr*);
void fn_1_105714(AudioMgr*);
void fn_1_105E38(AudioMgr*, const char*);
void fn_1_7D01C(void*);
void fn_1_7D1AC(void*);
}

inline void Load(const char* name, void* pool) {
    fn_1_6DD8(lbl_1_bss_E78, name, pool, 0, 0, 0, 0, 0, 1);
}

extern "C" {

void fn_1_10274C(AudioMgr* self) {
    Node* node = self->player->node;
    s32 i;

    if (lbl_1_bss_28B0->mode == 7) {
        s32 status;
        Matrix inv;
        fn_800A82D4(&status, &inv, fn_1_10B98(lbl_1_bss_4604, 0));
        if (lbl_802339D8 == status)
            fn_1_213BBC(node, &inv);
        else
            fn_1_213BBC(node, &lbl_802399F0);
    } else {
        fn_1_213BBC(node, &lbl_802399F0);
    }

    Vec3 pos;
    pos.x = node->pos.x;
    pos.y = node->pos.y;
    pos.z = node->pos.z;
    for (i = 0; i < self->regionCount; i++)
        fn_1_108188(((void**)self->regions)[i], &pos);

    void* listener = lbl_1_bss_84C0->inner->listener;
    for (i = 0; i < self->emitterCount; i++) {
        Emitter* e = ((Emitter**)self->emitters)[i];
        ((void (*)(Emitter*, Vec3*, void*))e->vt[0xC / 4])(e, &pos, listener);
    }

    ((void (*)(Player*))self->player->vt[0x5C / 4])(self->player);
    for (i = 0; i < self->bankCount; i++)
        fn_1_106F9C(self->banks[i]);
}

void fn_1_1028E8(AudioMgr* self) {
    char* strings = lbl_1_data_15888;
    void* pool = fn_1_136A10(lbl_1_bss_730->pools, 0);
    self->split = 0;
    Load(strings + 0xC0, pool);
    Load(strings + 0xD8, pool);
    Load(strings + 0xF0, pool);
    Load(strings + 0x100, pool);
    self->f2A0 = lbl_1_bss_730->f80;
}

void fn_1_102A24(AudioMgr* self) {
    Settings* s = lbl_1_bss_730;
    self->split = 0;
    if (self->voicesDone == 0)
        Load(lbl_1_data_1599C, fn_1_136A10(s->pools, 0));
    Load(lbl_1_data_159B0, fn_1_136A10(s->pools, 1));
    self->f2A0 = lbl_1_bss_730->f80;
}

void fn_1_102B0C(AudioMgr* self) {
    char* strings = lbl_1_data_15888;
    void* pool = fn_1_136A10(lbl_1_bss_730->pools, 1);
    char name[0xA0];

    self->split = lbl_1_bss_28B0->players > 1;
    Load(strings + 0x140, pool);
    Load(strings + 0x15C, pool);
    char* track = fn_1_AE5EC(lbl_1_bss_28B0->track);
    fn_1_13A2DC(name, 0xA0, strings + 0x178, track);
    Load(name, pool);
    fn_1_13A2DC(name, 0xA0, strings + 0x190, track);
    Load(name, pool);
    if (self->split == 0) {
        fn_1_13A2DC(name, 0xA0, strings + 0x1A8, track);
        Load(name, pool);
        fn_1_13A2DC(name, 0xA0, strings + 0x1C8, track);
        Load(name, pool);
        fn_1_13A2DC(name, 0xA0, strings + 0x1E4, track);
        Load(name, pool);
    }
    self->f2A0 = lbl_1_bss_730->f80;
}

void fn_1_102DA4(AudioMgr* self) {
    fn_1_104B70(self);
    fn_1_104CE8(self);
    fn_1_105260(self, lbl_1_data_15978, 1, &self->musicA, &self->musicB);
    fn_1_105170(self, lbl_1_data_15988);
    fn_1_7D1AC(lbl_1_bss_1E11C);
    fn_1_7D01C(lbl_1_bss_1E11C);
    f32 volume = lbl_1_data_AB54;
    if (self->fx != 0)
        self->fx->volume = volume;
}

void fn_1_102E3C(AudioMgr* self) {
    if (self->voicesDone == 0) {
        fn_1_105260(self, lbl_1_data_1599C, 0, &self->voicesA, &self->voicesB);
        self->voicesDone = 1;
    }
    fn_1_104DD4(self, 0, 0);
}

void fn_1_102EA0(AudioMgr* self) {
    fn_1_104DD4(self, 1, 0);
    if (self->split == 0) {
        fn_1_105714(self);
        fn_1_1053F4(self);
    }
    fn_1_105E38(self, lbl_1_data_15A88);
}

void fn_1_102F00(AudioMgr* self) {
    self->lastLap = 0;
    self->finalLap = 0;
    fn_1_105E38(self, fn_1_AE5EC(lbl_1_bss_28B0->track));
}

void fn_1_102F58(AudioMgr* self) {
    if (self->lastLap != 1) {
        fn_1_104860(self);
        fn_1_105E38(self, lbl_1_data_15A90);
        fn_1_10476C(self);
        self->lastLap = 1;
    }
}

void fn_1_102FB0(AudioMgr* self) {
    char* strings = lbl_1_data_15888;
    if (self->finalLap != 1) {
        char name[0x20];
        fn_1_104860(self);
        fn_1_13A2DC(name, 0x20, strings + 0x210, fn_1_AE5EC(lbl_1_bss_28B0->track));
        if (strstr(name, strings + 0x214) != 0)
            fn_1_13A368(name, strings + 0x220, 0x20);
        fn_1_105E38(self, name);
        fn_1_10476C(self);
        self->finalLap = 1;
    }
}

void fn_1_103064(AudioMgr* self, s32 result) {
    fn_1_104860(self);
    switch (result) {
    case 0:
        fn_1_105E38(self, lbl_1_data_15AB4);
        break;
    case 1:
        fn_1_105E38(self, lbl_1_data_15AC0);
        break;
    }
    fn_1_10476C(self);
}

} // extern "C"
