// REL unit .text 0x12EB0C..0x12F91C: post-race leaderboard rows (positions,
// widgets, backdrop) and a few field setters. Field offsets are from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
};

struct Widget {
    void* pool;
    virtual void destroy(s32 flag);         // 0x08
    virtual void setPos(Vec3* pos);         // 0x0C
    virtual void v10();
    virtual void* node();                   // 0x14
    virtual void update(s32 time);          // 0x18
    virtual void moveTo(s32 ms, Vec3* pos, f32 rate); // 0x1C
};

typedef void* (*FnAlloc)(void*, s32);
typedef void* (*FnThisRet)(void*);
typedef void (*FnIdxBuf)(void*, s32, f32*);
typedef void (*FnAttach)(void*, s32, void*);

extern "C" {
s32 fn_1_1D4A1C(void* self, s32 index);
void* fn_1_123238(void* owner, s32 a, s32 b, void* layout, s32 c, s32 d);
void* fn_1_122CD8(void* owner, s32 arg, void* layout);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_4B37C(void* a, s32 b);
void* fn_1_E9C98(void* self, const char* name);
void fn_1_12CD18(void* self, void* a, s32 b);
void* fn_80134B3C(void* pool);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** out, void* list, s32 index);
void fn_800590E4(void* p);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_3B46C;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_173B4[];
extern char lbl_1_data_17A2C[];
extern char lbl_1_data_178AC[];
extern f32 lbl_1_rodata_16008;
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_16034;
extern f32 lbl_1_rodata_16040;
extern f32 lbl_1_rodata_16048;
extern f32 lbl_1_rodata_1604C;
extern f32 lbl_1_rodata_16054;
extern f32 lbl_1_rodata_16144;
extern f32 lbl_1_rodata_16164;
extern f32 lbl_1_rodata_16168;
extern f32 lbl_1_rodata_16188;
extern f32 lbl_1_rodata_161A0;
extern f32 lbl_1_rodata_161A4;
extern f32 lbl_1_rodata_161A8;
extern f32 lbl_1_rodata_161BC;
extern f32 lbl_1_rodata_161C4;
}

// Screen slot of player `i` for the current game type.
static inline s32 slotFor(s32 i) {
    switch (FLD(s32, lbl_1_bss_28B0, 0x4C)) {
    case 2:
        return i;
    case 3:
    case 4:
        switch (i) {
        case 0:
            return 0;
        case 1:
            return 3;
        case 2:
            return 1;
        case 3:
            return 2;
        default:
            return 0;
        }
    default:
        return 0;
    }
}

// Drops one reference; frees when the low 23 bits of the count reach zero.
static inline void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" Vec3 fn_1_12EB0C(void* self, s32 index, s32 count, s32 len, u8 flag) {
    switch (count) {
    case 1:
    case 2:
        switch (index) {
        case 0:
            return flag ? Vec3(lbl_1_rodata_161BC, lbl_1_rodata_161A0,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161A4, lbl_1_rodata_161A0,
                               lbl_1_rodata_16018);
        case 1:
            return flag ? Vec3(lbl_1_rodata_161BC, lbl_1_rodata_161A8,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_161A4, lbl_1_rodata_161A8,
                               lbl_1_rodata_16018);
        }
        // fall through
    case 3:
    case 4:
        switch (slotFor(index)) {
        case 0:
            return flag ? Vec3(lbl_1_rodata_161BC, lbl_1_rodata_161C4,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16144, lbl_1_rodata_161C4,
                               lbl_1_rodata_16018);
        case 1:
            return flag ? Vec3(lbl_1_rodata_161BC, lbl_1_rodata_16164,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16144, lbl_1_rodata_16164,
                               lbl_1_rodata_16018);
        case 2:
            return flag ? Vec3(lbl_1_rodata_16034, lbl_1_rodata_16164,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16188, lbl_1_rodata_16164,
                               lbl_1_rodata_16018);
        case 3:
            return flag ? Vec3(lbl_1_rodata_16034, lbl_1_rodata_161C4,
                               lbl_1_rodata_16018)
                        : Vec3(lbl_1_rodata_16188, lbl_1_rodata_161C4,
                               lbl_1_rodata_16018);
        }
    }
    f32 d = lbl_1_rodata_16144 * (f32)index;
    return Vec3(d, d, lbl_1_rodata_16018);
}

extern "C" void fn_1_12EF0C(void* self) {
    for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
        Widget*& w = FLD(Widget*, self, 0x14 + i * 0x20);
        if (w == 0) {
            w = (Widget*)fn_1_123238(FLD(void*, self, 0), -1, 0, FLD(void*, self, 4),
                                     fn_1_1D4A1C(lbl_1_bss_53058, i), i);

            s32 slot = slotFor(i);
            s32 n = FLD(s32, self, 0x90);
            f32 y = (slot == 0 || slot == 3) ? lbl_1_rodata_16028 : lbl_1_rodata_16164;
            f32 x = (slot == 2 || slot == 3 || n <= 2) ? lbl_1_rodata_16034 : lbl_1_rodata_161BC;
            Vec3 start(x, y, lbl_1_rodata_16018);
            w->setPos(&start);

            slot = slotFor(i);
            n = FLD(s32, self, 0x90);
            y = (slot == 0 || slot == 3) ? lbl_1_rodata_16028 : lbl_1_rodata_16164;
            x = (slot == 2 || slot == 3 || n <= 2) ? lbl_1_rodata_16034 : lbl_1_rodata_161BC;
            Vec3 end(x, y, lbl_1_rodata_16018);

            n = FLD(s32, self, 0x90);
            f32 width = n < 3 ? lbl_1_rodata_16040 : lbl_1_rodata_16048;
            u8 right = n > 2 && slotFor(i) > 1;
            end.x = lbl_1_rodata_16008 * (width - FLD(f32, w, 0xC0)) +
                    (right ? lbl_1_rodata_16048 : lbl_1_rodata_16018);
            w->moveTo(0x672, &end, lbl_1_rodata_16168);
            fn_80112E94(FLD(void*, self, 0xB8), w->node());
        }
        w->update(FLD(s32, self, 0xC0));
    }
}

extern "C" Vec3 fn_1_12E508(void* self, s32 index, s32 mode);

extern "C" void fn_1_12F360(void* self) {
    for (s32 i = 0; i < FLD(s32, self, 0x90); i++) {
        Widget*& w = FLD(Widget*, self, 0x10 + i * 0x20);
        if (w == 0) {
            char name[0x40];
            fn_1_13A2DC(name, 0x40, lbl_1_data_173B4, fn_1_1D4A1C(lbl_1_bss_53058, i) + 1);
            w = (Widget*)fn_1_122CD8(FLD(void*, self, 0), fn_1_4B37C(name, 0), 0);
            Vec3 pos = fn_1_12E508(self, i, 1);
            w->setPos(&pos);
            fn_80112E94(FLD(void*, self, 0xB8), w->node());
        }
        w->update(FLD(s32, self, 0xC0));
    }
}

extern "C" void fn_1_12F47C(void* self) {
    char* names = lbl_1_data_16DB0;
    if (FLD(void*, self, 0xD8) == 0 && FLD(s32, self, 0x90) > 1) {
        void* owner = FLD(void*, self, 0);
        void* m = VCALL(FnAlloc, owner, 0x1C)(owner, 0x38);
        if (m != 0) {
            FLD(void*, m, 0x00) = owner;
            FLD(void*, m, 0x04) = lbl_1_data_17A2C;
            FLD(s32, m, 0x08) = 0;
            FLD(f32, m, 0x0C) = lbl_1_rodata_16054;
            FLD(u8, m, 0x10) = 0;
            FLD(f32, m, 0x14) = lbl_1_rodata_16018;
            FLD(f32, m, 0x18) = lbl_1_rodata_16018;
            FLD(f32, m, 0x1C) = lbl_1_rodata_16018;
            FLD(s32, m, 0x20) = 0;
            FLD(u8, m, 0x24) = 0;
            FLD(void*, m, 0x04) = lbl_1_data_178AC;
            FLD(f32, m, 0x28) = lbl_1_rodata_16018;
            FLD(f32, m, 0x2C) = lbl_1_rodata_16018;
            FLD(f32, m, 0x30) = lbl_1_rodata_16018;
            FLD(void*, m, 0x34) = 0;
            void* pool = FLD(void*, lbl_1_bss_730, 0x58);
            release(FLD(void*, m, 0x34));
            FLD(void*, m, 0x34) = fn_80134B3C(pool);
        }
        FLD(void*, self, 0xD8) = m;

        void* node = FLD(s32, self, 0x90) == 2 ? fn_1_E9C98(lbl_1_bss_3B46C, names + 0x870)
                                               : fn_1_E9C98(lbl_1_bss_3B46C, names + 0x888);
        void* widget = FLD(void*, self, 0xD8);
        void* list = FLD(void*, FLD(void*, widget, 0x34), 0x1C);
        s32 count = list != 0 ? FLD(s32, list, 0x8) : 0;
        for (s32 i = count - 1; i >= 0; i--) {
            void* old;
            fn_8011302C(&old, FLD(void*, widget, 0x34), i);
            release(old);
        }
        fn_80112E94(FLD(void*, widget, 0x34), node);
        void* out = ((Widget*)FLD(void*, self, 0xD8))->node();
        void* parent = FLD(void*, self, 0xB8);
        VCALL(FnAttach, parent, 0x80)(parent, 0, out);
    }

    if (FLD(void*, self, 0xE0) == 0 && FLD(s32, self, 0x90) == 3) {
        f32 size[2];
        size[0] = lbl_1_rodata_16048;
        size[1] = lbl_1_rodata_1604C;
        FLD(void*, self, 0xE0) = fn_1_1207BC(FLD(void*, self, 0), size, names + 0xF0);
        Vec3 pos(lbl_1_rodata_16048, lbl_1_rodata_1604C, lbl_1_rodata_16018);
        ((Widget*)FLD(void*, self, 0xE0))->setPos(&pos);

        f32 color[4];
        color[0] = lbl_1_rodata_16018;
        color[1] = lbl_1_rodata_16018;
        color[2] = lbl_1_rodata_16018;
        color[3] = lbl_1_rodata_16054;
        void* model = FLD(void*, FLD(void*, FLD(void*, self, 0xE0), 0x28), 0x8);
        s32 n = FLD(s32, FLD(void*, model, 0x20), 0x8);
        for (s32 i = 0; i < n; i++) {
            void* arr = FLD(void*, FLD(void*, model, 0x20), 0x10);
            void* sub = FLD(void*, FLD(void*, arr, 4 * i), 0xC);
            void* flags = VCALL(FnThisRet, sub, 0x58)(sub);
            if (FLD(u32, flags, 0) & 0x4) {
                s32 cnt = FLD(s32, sub, 0xC);
                for (s32 j = 0; j < cnt; j++) {
                    VCALL(FnIdxBuf, sub, 0x9C)(sub, j, color);
                }
            }
        }

        void* out = ((Widget*)FLD(void*, self, 0xE0))->node();
        void* parent = FLD(void*, self, 0xB8);
        VCALL(FnAttach, parent, 0x80)(parent, 0, out);
    }
}

extern "C" void fn_1_12F7F8(void* self, void* a, s32 b) {
    FLD(u8, self, 0x760) = 1;
    fn_1_12CD18((char*)self + 0x694, a, b);
    FLD(u8, self, 0x760) = 0;
}

extern "C" void fn_1_12F838(void* self, u8 a, u8 b, u8 c) {
    void* p = FLD(void*, self, 4);
    FLD(u8, p, 0x5A3) = a;
    FLD(u8, p, 0x5A4) = b;
    FLD(u8, p, 0x5A5) = c;
}

extern "C" void fn_1_12F84C(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u8 g, s32 h,
                            s32 i) {
    void* p = FLD(void*, self, 4);
    FLD(s32, p, 0x5AC) = b;
    FLD(s32, p, 0x5A8) = a;
    FLD(s32, p, 0x5B0) = c;
    FLD(s32, p, 0x5B4) = d;
    FLD(s32, p, 0x5B8) = e;
    FLD(s32, p, 0x5BC) = f;
    FLD(u8, p, 0x5C0) = g;
    FLD(s32, p, 0x670) = h;
    FLD(s32, p, 0x674) = i;
}

extern "C" void fn_1_12F880(void* self, s32 a, s32 b, s32 c, s32 d) {
    void* p = FLD(void*, self, 4);
    FLD(s32, p, 0x614) = d;
    FLD(s32, p, 0x60C) = a;
    FLD(s32, p, 0x610) = b;
    FLD(s32, p, 0x618) = c;
}

struct Scores {
    char pad0[0x61C];
    s32 a;
    s32 b;
    s32 sorted[8];
    s32 other[8];
    s32 c;
    s32 d;
    s32 e;
};

extern "C" void fn_1_12F898(void* self, s32 a, s32 b, const s32* other, const s32* values, s32 c,
                            s32 d, s32 e) {
    Scores* p = FLD(Scores*, self, 4);
    p->a = a;
    p->b = b;
    for (s32 i = 0; i < 8; i++) {
        p->sorted[i] = values[i];
        p->other[i] = other[i];
    }
    u8 done;
    do {
        done = 1;
        for (s32 i = 1; i < 8; i++) {
            if (p->sorted[i - 1] < p->sorted[i]) {
                s32 t = p->sorted[i - 1];
                p->sorted[i - 1] = p->sorted[i];
                done = 0;
                p->sorted[i] = t;
            }
        }
    } while (!done);
    p->c = c;
    p->d = d;
    p->e = e;
}
