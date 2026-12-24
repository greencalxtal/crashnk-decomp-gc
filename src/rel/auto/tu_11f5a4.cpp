// main_rel unit .text 0x11F5A4-0x120358: post-race screens and leaderboards
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjPtr)(void*, void*);
struct Vec3f {
    f32 x, y, z;
};

struct ResultEntry {
    s32 value;
    char name[0x10];
    s32 time;
    s32 f18;
    s32 rank;
};

extern "C" {
void* fn_1_9F9C(void* a, void* b);
void* fn_1_11C7B0(void* owner, void* a, void* b);
void fn_1_11C764(void* o, s32 n);
void fn_1_119C44(void* self, void* a, void* b);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void* fn_1_120360(void* owner, void* desc, void* arg);
void* fn_1_120AB4(void* arg0, s32 arg1);
void fn_1_120830(void* self, f32* v);
void* fn_1_80004(void* a, s32 b, void* c, u32 d);
char* fn_1_4B4AC(void* a, s32 b);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void* fn_1_11FC5C(void* self, void* owner, void* desc, void* data);
void* fn_801134F8(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800A66FC(void* p);
void fn_800A6EE0(void* m, void* v);
void fn_800590E4(void* p);
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_1ED2C;
extern char lbl_1_bss_4818C[];
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_17A2C[];
extern char lbl_1_data_1798C[];
extern f32 lbl_1_rodata_16008;
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_16054;
extern f32 lbl_1_rodata_16094;
extern f32 lbl_1_rodata_160AC;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160B4;
extern f32 lbl_1_rodata_160B8;
extern f32 lbl_1_rodata_160BC;
}

static inline void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Hands the result of item's vtable slot 0x14 to the pool.
static inline void pool_put(void* e, s32 off, void* item) {
    void* res = TCALL(FnThisRet, item, 4, 0x14)(item);
    fn_80112E94(FLD(void*, e, off), res);
}

typedef void* (*FnRetPtr)(void*);
typedef void (*FnIdxPtr)(void*, s32, f32*);

// Sets the 4-float colour on every entry of each geometry (flag 4) of obj's model.
static inline void colourAll(void* obj, f32* c) {
    void* b = FLD(void*, FLD(void*, obj, 0x28), 8);
    s32 count = FLD(s32, FLD(void*, b, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* node = *(void**)((char*)FLD(void*, FLD(void*, b, 0x20), 0x10) + i * 4);
        void* o = FLD(void*, node, 0xC);
        u32 flags = *(u32*)VCALL(FnRetPtr, o, 0x58)(o);
        if (flags & 4) {
            s32 n = FLD(s32, o, 0xC);
            for (s32 j = 0; j < n; j++) {
                VCALL(FnIdxPtr, o, 0x9C)(o, j, c);
            }
        }
    }
}

typedef void* (*FnAlloc)(void*, u32);

static inline void setPos(void* item, void* v) {
    TCALL(FnObjPtr, item, 4, 0xC)(item, v);
}

extern "C" void fn_1_11F5A4(void* self, Vec3f* pos) {
    Vec3f v;
    v = *pos;
    v.y = pos->y + lbl_1_rodata_16028;

    for (s32 i = 0; i < 5; i++) {
        void* s = FLD(void*, self, 0x64);
        if (i == FLD(s32, s, 0xC) || (FLD(s32, s, 8) == i && FLD(s32, s, 0) == 2)) {
            Vec3f m = v;
            m.x = v.x + lbl_1_rodata_160AC;
            setPos(FLD(void*, self, 0x60), &m);
        }
        setPos(FLD(void*, self, 0x3C + i * 4), &v);
        char* d = FLD(char*, self, 0x38);
        v.x += FLD(f32, d, 0x400);
        v.y += FLD(f32, d, 0x404);
        v.z += FLD(f32, d, 0x408);
    }

    void* item = FLD(void*, self, 0x54);
    if (item != 0) {
        Vec3f a = *pos;
        char* d = FLD(char*, self, 0x38);
        a.x = lbl_1_rodata_16008 * (FLD(f32, d, 0x450) - FLD(f32, item, 0x70)) + pos->x;
        a.y = pos->y + FLD(f32, d, 0x43C);
        setPos(item, &a);
    }
    item = FLD(void*, self, 0x58);
    if (item != 0) {
        Vec3f a = *pos;
        char* d = FLD(char*, self, 0x38);
        a.x = lbl_1_rodata_16008 * (FLD(f32, d, 0x450) - FLD(f32, item, 0x70)) + pos->x;
        a.y = pos->y + FLD(f32, d, 0x448);
        setPos(item, &a);
    }
    Vec3f c = *pos;
    item = FLD(void*, self, 0x50);
    char* d = FLD(char*, self, 0x38);
    c.x = lbl_1_rodata_16008 * (FLD(f32, d, 0x450) - FLD(f32, item, 0x70)) + pos->x;
    c.y = pos->y + FLD(f32, d, 0x430);
    setPos(item, &c);
    setPos(FLD(void*, self, 0x5C), pos);
    *(Vec3f*)((char*)self + 0x28) = *pos;
}

typedef void (*FnMtx)(void*, void*);

extern "C" void fn_1_11F828(void* self, Vec3f* pos) {
    Vec3f dv;
    f32 m[16];
    dv.x = pos->x - FLD(f32, self, 0x30);
    dv.y = pos->y - FLD(f32, self, 0x34);
    dv.z = pos->z - FLD(f32, self, 0x38);
    *(Vec3f*)((char*)self + 0x30) = *pos;
    void* b = FLD(void*, FLD(void*, self, 0x28), 8);
    fn_800A66FC(m);
    fn_800A6EE0(m, &dv);
    s32 count = FLD(s32, FLD(void*, b, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* node = *(void**)((char*)FLD(void*, FLD(void*, b, 0x20), 0x10) + i * 4);
        VCALL(FnMtx, node, 0x78)(node, m);
    }
    setPos(FLD(void*, self, 0x4C), pos);
    setPos(FLD(void*, self, 0x54), pos);

    Vec3f a = *pos;
    a.x = pos->x - lbl_1_rodata_16008 * FLD(f32, FLD(void*, self, 0x4C), 0x40);
    setPos(FLD(void*, self, 0x50), &a);

    Vec3f c = *pos;
    void* item = FLD(void*, self, 0x54);
    c.y = pos->y - lbl_1_rodata_16008 * FLD(f32, item, 0x44);
    setPos(item, &c);

    Vec3f e = *pos;
    item = FLD(void*, self, 0x50);
    e.x = pos->x + (FLD(f32, self, 0x40) - lbl_1_rodata_16008 * FLD(f32, item, 0x40));
    setPos(item, &e);

    Vec3f g = *pos;
    item = FLD(void*, self, 0x58);
    g.y = pos->y + (FLD(f32, self, 0x44) - lbl_1_rodata_16008 * FLD(f32, item, 0x44));
    setPos(item, &g);
}

static inline void addOffset(void* self, s32 off, Vec3f* pos, s32 dataOff) {
    Vec3f v = *pos;
    char* d = FLD(char*, self, 0x38);
    v.x += FLD(f32, d, dataOff);
    v.y += FLD(f32, d, dataOff + 4);
    v.z += FLD(f32, d, dataOff + 8);
    setPos(FLD(void*, self, off), &v);
}

extern "C" void fn_1_11FA4C(void* self, Vec3f* pos) {
    addOffset(self, 0x3C, pos, 0x3D4);
    addOffset(self, 0x44, pos, 0x3E0);
    addOffset(self, 0x40, pos, 0x3EC);
    Vec3f v = *pos;
    v.y = pos->y + lbl_1_rodata_160B0;
    v.x = pos->x + FLD(f32, FLD(void*, self, 0x38), 0x1C);
    setPos(FLD(void*, self, 0x48), &v);
    *(Vec3f*)((char*)self + 0x28) = *pos;
}

extern "C" void* fn_1_11FBF0(void* owner, void* desc, void* arg) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x68);
    if (r != 0) {
        r = fn_1_11FC5C(r, owner, desc, arg);
    }
    return r;
}

// Builds the highlight bar at self+0x60 and colours it.
static inline void highlight(void* self, void* owner, char* str) {
    FLD(void*, self, 0x60) = fn_1_1207BC(owner, (f32*)(FLD(char*, self, 0x38) + 0x3F8), str + 0xF0);
    f32 c[4];
    c[0] = lbl_1_rodata_160B8;
    c[1] = lbl_1_rodata_160B8;
    c[2] = lbl_1_rodata_16094;
    c[3] = lbl_1_rodata_160BC;
    colourAll(FLD(void*, self, 0x60), c);
    pool_put(self, 0x34, FLD(void*, self, 0x60));
}

// Creates the text item at self+off with the standard scale pair from the layout.
static inline void label(void* self, s32 off, void* owner, void* name, char* font) {
    FLD(void*, self, off) = fn_1_11C7B0(owner, name, font);
    char* d = FLD(char*, self, 0x38);
    fn_1_119C44(FLD(void*, self, off), d + 0xC0, d + 0xD0);
    pool_put(self, 0x34, FLD(void*, self, off));
}

extern "C" void* fn_1_11FC5C(void* self, void* owner, void* desc, void* data) {
    char* str = lbl_1_data_16DB0;

    FLD(void*, self, 0x00) = owner;
    FLD(void*, self, 0x04) = lbl_1_data_17A2C;
    FLD(s32, self, 0x08) = 0;
    FLD(f32, self, 0x0C) = lbl_1_rodata_16054;
    FLD(u8, self, 0x10) = 0;
    FLD(f32, self, 0x14) = lbl_1_rodata_16018;
    FLD(f32, self, 0x18) = lbl_1_rodata_16018;
    FLD(f32, self, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, self, 0x20) = 0;
    FLD(u8, self, 0x24) = 0;
    FLD(void*, self, 0x04) = lbl_1_data_1798C;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(s32, self, 0x34) = 0;
    FLD(void*, self, 0x38) = data;
    FLD(void*, self, 0x64) = desc;
    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_801134F8(pool);

    if (FLD(s32, desc, 0) == 2) {
        char* d = FLD(char*, self, 0x38);
        f32 p[2];
        p[0] = FLD(f32, d, 0x450);
        p[1] = FLD(f32, d, 0x454);
        p[1] = FLD(f32, d, 0x454) - lbl_1_rodata_160B4;
        FLD(void*, self, 0x5C) = fn_1_120AB4(owner, (s32)p);
    } else {
        FLD(void*, self, 0x5C) = fn_1_120AB4(owner, (s32)(FLD(char*, self, 0x38) + 0x450));
    }

    f32 white[4];
    white[3] = lbl_1_rodata_16054;
    white[0] = lbl_1_rodata_16018;
    white[1] = lbl_1_rodata_16018;
    white[2] = lbl_1_rodata_16018;
    fn_1_120830(FLD(void*, self, 0x5C), white);
    pool_put(self, 0x34, FLD(void*, self, 0x5C));

    if (FLD(s32, desc, 0) == 2 && FLD(s32, desc, 8) != -1) {
        highlight(self, owner, str);
    } else if (FLD(s32, desc, 0xC) != -1) {
        highlight(self, owner, str);
    } else {
        FLD(void*, self, 0x60) = 0;
    }

    for (s32 i = 0; i < 5; i++) {
        void* rec = fn_1_80004(lbl_1_bss_1ED2C, FLD(s32, desc, 0), FLD(void*, desc, 4), i);
        ResultEntry e;
        e.value = FLD(s32, rec, 0);
        fn_1_13A2DC(e.name, 0x10, str + 0x108, (char*)rec + 4);
        e.time = FLD(s32, rec, 0x14);
        e.rank = i + 1;
        FLD(void*, self, 0x3C + i * 4) = fn_1_120360(owner, &e, data);
        pool_put(self, 0x34, FLD(void*, self, 0x3C + i * 4));
    }

    label(self, 0x50, owner, fn_1_9F9C(str + 0x120, str + 0x280), str + 0x138);

    if (FLD(s32, desc, 0) != 2) {
        void* name;
        if (FLD(s32, lbl_1_bss_28B0, 0x180) == 1) {
            name = fn_1_9F9C(str + 0x120, str + 0x298);
        } else {
            name = fn_1_9F9C(str + 0x120, str + 0x16C);
        }
        label(self, 0x54, owner, name, str + 0x138);

        if (FLD(s32, lbl_1_bss_28B0, 0x180) == 1 && FLD(s32, desc, 8) == 0) {
            fn_1_11C764(FLD(void*, self, 0x54), 0x64);
            char* d = FLD(char*, self, 0x38);
            void* item = FLD(void*, self, 0x54);
            for (s32 i = 0; i < 8; i++) {
                FLD(f32, item, 0x40 + i * 4) = FLD(f32, d, 0xC0 + i * 4);
            }
        }

        char buf[0x40];
        char* text;
        if (FLD(s32, lbl_1_bss_28B0, 0x180) == 1) {
            void* rec = fn_1_80004(lbl_1_bss_1ED2C, 2, FLD(void*, lbl_1_bss_28B0, 0x17C), 0);
            s32 t = FLD(s32, rec, 0x14);
            fn_1_13A2DC(lbl_1_bss_4818C, 0x40, str + 0xC8, t / 60000, (t / 1000) % 60, (t / 10) % 100);
            text = lbl_1_bss_4818C;
        } else {
            fn_1_13A2DC(buf, 0x40, str + 0x2AC, FLD(s32, self, 0x20) + 1);
            text = fn_1_4B4AC(buf, 0);
        }
        label(self, 0x58, owner, text, str + 0x2C0);
    } else {
        FLD(s32, self, 0x54) = 0;
        FLD(s32, self, 0x58) = 0;
    }
    return self;
}
