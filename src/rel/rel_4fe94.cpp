// main_rel unit .text 0x4FE94-0x50884
//
// Functions:
//   fn_1_4FE94  constructor for an 8-slot entry table (slots at +0x04..+0x20)
//   fn_1_4FF20  teardown: releases the slots, calls the owner's vfn +0x2C,
//               frees the object when flag > 0
//   fn_1_4FFD8  gets slot idx, creating it through the owner's factory vfn
//               +0x1C (arg 0xA4) and fn_1_BED94 when empty
//   fn_1_50058  releases slot idx
//   fn_1_500C4  picks a slot to make current (fn_1_C0768 on the picks)
//   fn_1_501E4  per-event handler: copies the flag to the target at +0x159
//   fn_1_50238  builds the record tables with fn_1_517A0 (vtable-free)

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Inner {
    u8 pad00[0x10];
    u32 flags;     // 0x10, bit 1 (0x2) is checked
    u8 pad14[0x8B0 - 0x14];
    s32 tag;       // 0x8B0, -1 is the "idle" value
};

struct Ent {
    void* owner;   // 0x00
    Inner* inner;  // 0x04
    u8 pad08[0x98 - 0x08];
    u8 f98;        // 0x98
};

struct Slots {
    void* owner;   // 0x00
    Ent* a[8];     // 0x04..0x20
    s32 w24;       // 0x24
    s32 w28;       // 0x28
    s32 w2c;       // 0x2C
};

struct Sub {
    u8 pad00[4];
    u32 flags;     // 0x04, bit 0x8 is checked
    u8 pad08[8];
    u8 f10;        // 0x10
};

struct Self501 {
    u8 pad00[8];
    Sub* sub;      // 0x08
    u8 pad0C[0x88 - 0x0C];
    u8 f88;        // 0x88
};

struct Target159 {
    u8 pad00[0x159];
    u8 f159;       // 0x159
};

struct Link {
    Target159* y;  // 0x00
};

struct Ev {
    u8 pad00[8];
    Link* z;       // 0x08
};

extern "C" {
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_AC58[];
extern char lbl_1_data_ABC0[];
extern const float lbl_1_rodata_145A0;
extern const float lbl_1_rodata_1458C;
extern void* lbl_1_bss_12C5C;

s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, float f1, float f2);
void fn_80006E00(void* p);
void* fn_1_517A0(void* pool);
void* fn_1_BEEA4(void* self, s16 flag);
void* fn_1_BED94(void* self, void* a, void* b, void* c);
void fn_1_C0768(void* p, u8 v);

void fn_1_51790();
void fn_1_51780();
void fn_1_51770();
void fn_1_51768();
void fn_1_51758();
void fn_1_5170C();
void fn_1_516B8();
void fn_1_516A8();
void fn_1_51698();
void fn_1_51670();
void fn_1_51650();
void fn_1_515E4();
void fn_1_515B8();
void fn_1_5153C();
void fn_1_51534();
void fn_1_514B0();
void fn_1_5140C();
void fn_1_513D8();
void fn_1_513C8();
void fn_1_513B8();
void fn_1_5136C();
void fn_1_51318();
void fn_1_51308();
void fn_1_51298();
void fn_1_51258();
void fn_1_50E00();
void fn_1_50D9C();
void fn_1_50D8C();
void fn_1_50C50();
void fn_1_50C40();
void fn_1_50BEC();
void fn_1_50BDC();
void fn_1_50BCC();
void fn_1_50BA0();
void fn_1_50AB8();
void fn_1_509D0();
void fn_1_50974();
void fn_1_508D4();
void fn_1_50884();
}

typedef void (*Fn)();

// Reads the function pointer at obj's vtable + off (obj's first word is the vtable).
static void* vfn(void* obj, u32 off) {
    return *(void**)((u8*)(*(void**)obj) + off);
}

// Releases one entry: fn_1_BEEA4(e, -1), then the owner's vfn +0x2C(e).
static void releaseEnt(Ent* e) {
    fn_1_BEEA4(e, -1);
    void* mgr = e->owner;
    ((void (*)(void*, Ent*))vfn(mgr, 0x2C))(mgr, e);
}

extern "C" Slots* fn_1_4FE94(Slots* self, void* obj) {
    self->owner = obj;
    self->w24 = 0;
    self->w28 = 0;
    self->w2c = 30;
    self->w24 = ((s32 (*)(void*, s32))vfn(obj, 0x1C))(obj, self->w2c * 100);
    self->w28 = 0;
    for (s32 i = 0; i < 8; i++) {
        self->a[i] = 0;
    }
    return self;
}

extern "C" Slots* fn_1_4FF20(Slots* self, s16 flag) {
    if (self) {
        for (s32 i = 0; i < 8; i++) {
            Ent* e = self->a[i];
            if (e) {
                releaseEnt(e);
                self->a[i] = 0;
            }
        }
        void* mgr = self->owner;
        ((void (*)(void*, void*))vfn(mgr, 0x2C))(mgr, (void*)self->w24);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void* fn_1_4FFD8(Slots* self, s32 idx) {
    Ent** slot = &self->a[idx];
    if (*slot == 0) {
        void* mgr = self->owner;
        void* r = ((void* (*)(void*, s32))vfn(mgr, 0x1C))(mgr, 0xA4);
        if (r) {
            r = fn_1_BED94(r, mgr, 0, 0);
        }
        *slot = (Ent*)r;
    }
    return *slot;
}

extern "C" void fn_1_50058(Slots* self, s32 idx) {
    Ent* e = self->a[idx];
    if (e) {
        releaseEnt(e);
        self->a[idx] = 0;
    }
}

extern "C" void fn_1_500C4(Slots* self) {
    s32 sel = -1;
    bool found = false;

    for (s32 i = 0; i < 8; i++) {
        Ent* e = self->a[i];
        if (!e) {
            continue;
        }
        if (sel == -1) {
            if (e->f98) {
                sel = i;
                fn_1_C0768(e, 0);
            }
        } else if (!(e->inner->flags & 2) && e->inner->tag == -1) {
            fn_1_C0768(e, 1);
            found = true;
            break;
        }
    }

    if (!found) {
        if (sel == -1) {
            sel = 7;
        }
        for (s32 i = 0; i <= sel; i++) {
            Ent* e = self->a[i];
            if (e && !(e->inner->flags & 2) && e->inner->tag == -1) {
                fn_1_C0768(e, 1);
                break;
            }
        }
    }
}

extern "C" s32 fn_1_501E4(Self501* self, Ev* ev) {
    Sub* sub = self->sub;
    if ((sub->flags & 8) && sub->f10) {
        ev->z->y->f159 = 1;
    } else if (self->f88) {
        ev->z->y->f159 = 0;
    }
    return 1;
}

// Helpers for fn_1_50238: store one pointer, one function pointer or one int
// at a byte offset of a record returned by fn_1_517A0.
static void setp(void* r, u32 off, void* v) {
    *(void**)((u8*)r + off) = v;
}

static void setf(void* r, u32 off, Fn f) {
    *(Fn*)((u8*)r + off) = f;
}

static void seti(void* r, u32 off, s32 v) {
    *(s32*)((u8*)r + off) = v;
}

// Builds 22 records in order (each block is one fn_1_517A0 call).
extern "C" void fn_1_50238(void* self) {
    u8* D = (u8*)lbl_1_data_AC58;
    void* r;

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0xC0);
    setp(r, 0x04, D + 0xC0);
    setp(r, 0x0C, D + 0xD8);
    setp(r, 0x10, D + 0xD8);
    setp(r, 0x24, D + 0xF4);
    setp(r, 0x28, D + 0xF4);
    setp(r, 0x30, D + 0x10C);
    setp(r, 0x34, D + 0x10C);
    seti(r, 0x3C, 1);
    seti(r, 0x40, 0);
    setf(r, 0x48, fn_1_51790);
    setf(r, 0x60, fn_1_51780);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x124);
    setp(r, 0x0C, D + 0x13C);
    setp(r, 0x24, D + 0x150);
    setp(r, 0x30, D + 0x164);
    seti(r, 0x3C, 1);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_51770);
    setf(r, 0x4C, fn_1_51768);

    r = fn_1_517A0(self);
    setp(r, 0x0C, D + 0x178);
    setp(r, 0x30, D + 0x198);
    seti(r, 0x3C, 7);
    seti(r, 0x40, 0);
    setf(r, 0x48, fn_1_51758);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x1B4);
    seti(r, 0x3C, 7);
    seti(r, 0x40, 1);
    setf(r, 0x48, fn_1_51758);
    setf(r, 0x58, fn_1_5170C);
    setf(r, 0x50, fn_1_516B8);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x1D4);
    setp(r, 0x04, D + 0x1D4);
    setp(r, 0x10, D + 0x1F0);
    setp(r, 0x24, D + 0x20C);
    setp(r, 0x28, D + 0x20C);
    setp(r, 0x30, D + 0x22C);
    setp(r, 0x34, D + 0x23C);
    seti(r, 0x3C, 1);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_516A8);
    setf(r, 0x60, fn_1_51698);
    setf(r, 0x50, fn_1_51670);
    setf(r, 0x5C, fn_1_51650);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x254);
    setp(r, 0x34, D + 0x264);
    setp(r, 0x38, D + 0x27C);
    seti(r, 0x3C, 1);
    seti(r, 0x40, 1);
    seti(r, 0x44, 2);
    setf(r, 0x60, fn_1_515E4);
    setf(r, 0x48, fn_1_515B8);
    setf(r, 0x58, (Fn)fn_1_501E4);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x264);
    seti(r, 0x3C, 3);
    seti(r, 0x40, 0);
    seti(r, 0x44, 2);
    setf(r, 0x48, fn_1_5153C);
    setf(r, 0x58, (Fn)fn_1_501E4);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x294);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_51534);
    setf(r, 0x58, fn_1_514B0);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x2AC);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_5140C);
    setf(r, 0x58, fn_1_514B0);
    setf(r, 0x5C, fn_1_513D8);
    seti(r, 0x3C, 2);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x2C4);
    setp(r, 0x0C, D + 0x2DC);
    setp(r, 0x24, D + 0x2F0);
    setp(r, 0x30, D + 0x308);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_513C8);
    setf(r, 0x58, fn_1_514B0);

    r = fn_1_517A0(self);
    setp(r, 0x0C, D + 0x324);
    setp(r, 0x30, D + 0x340);
    seti(r, 0x3C, 7);
    seti(r, 0x40, 0);
    setf(r, 0x48, fn_1_513B8);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x35C);
    seti(r, 0x3C, 7);
    seti(r, 0x40, 1);
    setf(r, 0x48, fn_1_513B8);
    setf(r, 0x58, fn_1_5136C);
    setf(r, 0x50, fn_1_51318);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x37C);
    setp(r, 0x0C, D + 0x390);
    setp(r, 0x24, D + 0x3A4);
    setp(r, 0x30, D + 0x3B8);
    seti(r, 0x3C, 0);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_51308);
    setf(r, 0x58, fn_1_51298);
    setf(r, 0x5C, fn_1_51298);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x3C8);
    setp(r, 0x0C, D + 0x3DC);
    setp(r, 0x18, D + 0x3F4);
    setp(r, 0x34, D + 0x40C);
    setp(r, 0x10, D + 0x420);
    setp(r, 0x1C, D + 0x438);
    setp(r, 0x38, D + 0x450);
    setp(r, 0x14, D + 0x464);
    setp(r, 0x20, D + 0x47C);
    seti(r, 0x3C, 0x19);
    seti(r, 0x40, 0);
    seti(r, 0x44, 1);
    setf(r, 0x48, fn_1_51258);
    setf(r, 0x58, fn_1_50E00);
    setf(r, 0x60, fn_1_50D9C);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x494);
    setp(r, 0x0C, D + 0x4A8);
    setp(r, 0x30, D + 0x4BC);
    setf(r, 0x48, fn_1_50D8C);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x4D0);
    setp(r, 0x0C, D + 0x4E8);
    setp(r, 0x24, D + 0x4FC);
    setp(r, 0x30, D + 0x510);
    setf(r, 0x48, fn_1_50C50);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x520);
    setp(r, 0x0C, D + 0x534);
    setp(r, 0x24, D + 0x548);
    setp(r, 0x30, D + 0x55C);
    seti(r, 0x3C, 1);
    setf(r, 0x48, fn_1_50C40);
    setf(r, 0x50, fn_1_50BEC);

    r = fn_1_517A0(self);
    setp(r, 0x00, D + 0x570);
    setp(r, 0x30, D + 0x584);
    setf(r, 0x48, fn_1_50BDC);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x5A0);
    seti(r, 0x40, 4);
    seti(r, 0x44, 4);
    setf(r, 0x48, fn_1_50BCC);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x5AC);
    seti(r, 0x3C, 2);
    setf(r, 0x48, fn_1_50BA0);
    setf(r, 0x58, fn_1_50AB8);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x5B8);
    setp(r, 0x34, D + 0x5C4);
    setp(r, 0x38, D + 0x5D0);
    seti(r, 0x3C, 2);
    setf(r, 0x48, fn_1_509D0);
    setf(r, 0x60, fn_1_50974);

    r = fn_1_517A0(self);
    setp(r, 0x30, D + 0x5DC);
    setp(r, 0x34, D + 0x5E8);
    setp(r, 0x38, D + 0x5D0);
    seti(r, 0x3C, 2);
    setf(r, 0x48, fn_1_508D4);
    setf(r, 0x60, fn_1_50884);
}
