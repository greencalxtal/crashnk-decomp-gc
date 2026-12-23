// REL unit .text 0x102288..0x102530 (carved from auto/tu_102288).
//
// fn_1_102288 constructs the game audio manager (destroyed by fn_1_102530):
// clears its lists, copies three settings from lbl_1_bss_730, allocates the
// object at +0x2A4 and the ring at +0x2A8 from the owner allocator, creates
// the object at +0x294 and hands it two refcounted objects.
//
// Names are local placeholders.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct RefCounted {
    void** vt; // 0x00
    s32 ref;   // 0x04
};

struct Player {
    void** vt;         // 0x00
    char pad04[0x8];
    RefCounted* f0C;   // 0x0C
    char pad10[0x10];
    RefCounted* f20;   // 0x20
};

struct Owner;
typedef void* (*AllocFn)(Owner*, u32);
struct Owner {
    void** vt;
};

struct Small {
    void* vt; // 0x00
    s32 f4;   // 0x04
    s32 f8;   // 0x08
};

struct Ring {
    Owner* owner; // 0x00
    void* data;   // 0x04
    u32 stride;   // 0x08
    u32 cursor;   // 0x0C
    u32 end;      // 0x10
};

struct Settings {
    char pad00[0x74];
    s32 f74;         // 0x74
    RefCounted* f78; // 0x78
    char pad7C[0x4];
    s32 f80; // 0x80
};

struct AudioMgr {
    Owner* owner;    // 0x000
    char pad004[0x290];
    Player* player;  // 0x294
    s32 f298;        // 0x298
    RefCounted* f29C; // 0x29C
    s32 f2A0;        // 0x2A0
    Small* f2A4;     // 0x2A4
    Ring* ring;      // 0x2A8
    s32 f2AC[16];    // 0x2AC..0x2E8
    s32 f2EC;        // 0x2EC
    s32 f2F0;        // 0x2F0
    s32 f2F4;        // 0x2F4
    u8 f2F8;
    u8 f2F9;
    u8 f2FA;
    u8 f2FB;
    u8 f2FC;
    u8 f2FD;
};

extern "C" {
extern Settings* lbl_1_bss_730;
extern void* lbl_1_bss_4604;
extern char lbl_1_data_C10[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_AAC0[];

Player* fn_1_211428(s32);
void fn_800590E4(void*);
void fn_1_10598(RefCounted** out, void* from);
void fn_1_2131FC(Player*, s32);
void fn_1_2153D4(Player*, s32, s32, s32);
}

inline void* Alloc(Owner* o, u32 size) {
    return ((AllocFn)o->vt[0x1C / 4])(o, size);
}

inline void AddRef(RefCounted* p) {
    if (p != 0)
        p->ref++;
}

inline void Release(RefCounted* p) {
    if (p != 0) {
        p->ref--;
        if ((p->ref & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" AudioMgr* fn_1_102288(AudioMgr* self, Owner* owner) {
    self->owner = owner;
    self->player = 0;
    self->f2AC[0] = 0;
    self->f2AC[1] = 0;
    self->f2AC[2] = 0;
    self->f2AC[3] = 0;
    self->f2AC[4] = 0;
    self->f2AC[5] = 0;
    self->f2AC[6] = 0;
    self->f2AC[7] = 0;
    self->f2AC[8] = 0;
    self->f2AC[9] = 0;
    self->f2AC[10] = 0;
    self->f2AC[11] = 0;
    self->f2AC[12] = 0;
    self->f2AC[13] = 0;
    self->f2AC[14] = 0;
    self->f2AC[15] = 0;
    self->f2EC = -1;
    self->f2F0 = 0;
    self->f2F4 = 0;
    self->f2F8 = 0;
    self->f2F9 = 0;
    self->f2FA = 0;
    self->f2FB = 0;
    self->f2FC = 0;
    self->f2FD = 0;

    self->f298 = lbl_1_bss_730->f74;
    self->f29C = lbl_1_bss_730->f78;
    self->f2A0 = lbl_1_bss_730->f80;

    Small* s = (Small*)Alloc(self->owner, 0xC);
    if (s != 0) {
        s->vt = lbl_1_data_C10;
        s->vt = lbl_1_data_BE0;
        s->vt = lbl_1_data_AAC0;
        s->f4 = 0x54D;
        s->f8 = 0x54D;
    }
    self->f2A4 = s;

    Owner* o = self->owner;
    Ring* r = (Ring*)Alloc(o, 0x14);
    if (r != 0) {
        r->owner = o;
        r->stride = 4;
        r->cursor = 0;
        r->end = 0;
        r->data = Alloc(r->owner, r->stride * 4);
    }
    self->ring = r;

    self->player = fn_1_211428(self->f298);
    {
        RefCounted* v = self->f29C;
        Player* p = self->player;
        AddRef(v);
        Release(p->f20);
        p->f20 = v;
    }
    {
        RefCounted* tmp;
        fn_1_10598(&tmp, lbl_1_bss_4604);
        Player* p = self->player;
        AddRef(tmp);
        Release(p->f0C);
        p->f0C = tmp;
        Release(tmp);
    }
    fn_1_2131FC(self->player, 2);
    {
        Player* p = self->player;
        fn_1_2153D4(p, 0, 1, 1);
        fn_1_2153D4(p, 1, 0, 0);
    }
    ((void (*)(Player*))self->player->vt[0x50 / 4])(self->player);
    return self;
}
