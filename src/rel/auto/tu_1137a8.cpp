// REL unit .text 0x1137A8..0x114094: the nine-slot HUD reel: destructor,
// property parser, forwarding virtuals, layout and scrolling.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

// widgets keep their vtable at +4
struct Widget {
    s32 ref;
    virtual void v08();
    virtual void parse(const char* name, const char* value);  // 0x0C
    virtual void attach(void* arg);                           // 0x10
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setText(void* text);                         // 0x28
    virtual void show(s32 on);                                // 0x2C
};

struct Vec3 {
    f32 x, y, z;
};

struct Slot {
    Widget* a;  // +0xAC scale
    Widget* b;  // icon
    s32 id;   // symbol
};

struct Reel {
    void* mgr;          // 0x00
    void* vtbl;         // 0x04
    u8 pad8[0x18];
    Slot slot[9];       // 0x20
    Vec3 pos[7];        // 0x8C (pos[6] at 0xD4)
    Widget* caption;    // 0xE0
    f32 speed;          // 0xE4
    Vec3 offset;        // 0xE8
    s32 first;          // 0xF4
    Vec3 show;          // 0xF8
    Vec3 hide;          // 0x104
};

extern "C" {
void fn_80006E00(void* p);
void fn_1_EA2F4(void* self, const char* name, const char* value);
void fn_1_EA3EC(const char* value, f32* out);
void fn_1_EA4AC(const char* value, Vec3* out);
void fn_1_ED0E8(void*, void*);
void fn_1_FE9F8(void* obj, void* pos, f32 a, f32 b);
s32 fn_1_7D48C(void* o);
int sscanf(const char* str, const char* fmt, ...);
int strcmp(const char* a, const char* b);
s32 fn_1_113EB0(Reel* self);
u8 fn_1_113F24(Reel* self);
void fn_1_113F64(Reel* self, s32 dir);
extern u8 lbl_1_data_13500[];
extern char lbl_1_data_168C0[];
extern u8 lbl_1_data_16AA8[];
extern void* lbl_1_bss_1E6F0;
}

extern "C" Reel* fn_1_1137A8(Reel* self, s16 free) {
    if (self) {
        self->vtbl = lbl_1_data_16AA8;
        for (s32 i = 0; i < 9; i++) {
            self->slot[i].a->v24();
            self->slot[i].b->v24();
        }
        self->caption->v24();
        if (self)
            self->vtbl = lbl_1_data_13500;
        if (free > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_11386C(Reel* self, const char* name, const char* value) {
    char* str = lbl_1_data_168C0;
    s32 n;
    fn_1_EA2F4(self, name, value);
    if (strcmp(name, str + 0x180) == 0) {
        fn_1_EA3EC(value, &self->speed);
    } else if (strcmp(name, str + 0x18C) == 0) {
        fn_1_EA4AC(value, &self->offset);
    } else if (sscanf(name, str + 0x19C, &n) == 1) {
        fn_1_EA4AC(value, &self->pos[n]);
    } else if (sscanf(name, str + 0x1A8, &n) == 1) {
        self->slot[n].a->parse(str + 0x1B4, value);
    } else if (sscanf(name, str + 0x1BC, &n) == 1) {
        const char** names = (const char**)(str + 0x15C);
        for (s32 i = 0; i < 9; i++) {
            if (strcmp(value, names[i]) == 0) {
                self->slot[n].id = i + 1;
                S32(self->slot[n].b, 0xA8) = i + 1;
                break;
            }
        }
    } else if (strcmp(name, str + 0x1C4) == 0 || strcmp(name, str + 0x1CC) == 0) {
        self->caption->parse(name + 3, value);
    } else if (strcmp(name, str + 0x1D8) == 0) {
        fn_1_EA4AC(value, &self->show);
    } else if (strcmp(name, str + 0x1E0) == 0) {
        fn_1_EA4AC(value, &self->hide);
    } else {
        for (s32 i = 0; i < 9; i++) {
            self->slot[i].a->parse(name, value);
            self->slot[i].b->parse(name, value);
        }
    }
}

extern "C" void fn_1_113AD8(Reel* self, void* arg) {
    for (s32 i = 0; i < 9; i++) {
        self->slot[i].a->attach(arg);
        self->slot[i].b->attach(arg);
    }
    self->caption->attach(arg);
}

static inline void place(void* b, const Vec3& p, const Vec3& off) {
    Vec3 v;
    v.x = p.x + off.x;
    v.y = p.y + off.y;
    v.z = p.z + off.z;
    fn_1_ED0E8(b, &v);
}

extern "C" void fn_1_113B70(Reel* self) {
    s32 i;
    for (i = 0; i < 7; i++) {
        fn_1_ED0E8(self->slot[i].a, &self->pos[i]);
        place(self->slot[i].b, self->pos[i], self->offset);
    }
    for (i = 0; i < 9; i++) {
        fn_1_ED0E8(self->slot[i].a, &self->pos[6]);
        place(self->slot[i].b, self->pos[6], self->offset);
    }
    for (i = 0; i < 9; i++) {
        self->slot[i].a->v14();
        self->slot[i].b->v14();
    }
    fn_1_ED0E8(self->caption, &self->show);
    self->caption->v14();
}

extern "C" void fn_1_113CCC(Reel* self) {
    if (!fn_1_113F24(self)) {
        s32 want = fn_1_7D48C(lbl_1_bss_1E6F0);
        if (want != fn_1_113EB0(self)) {
            if (want == 10) {
                fn_1_ED0E8(self->caption, &self->hide);
            } else if (fn_1_113EB0(self) == 10) {
                fn_1_ED0E8(self->caption, &self->show);
            } else {
                s32 idx;
                for (idx = 0; idx < 9; idx++) {
                    if (self->slot[idx].id == want)
                        break;
                }
                s32 cur = (self->first + 3) % 9;
                s32 fwd = idx - cur;
                if (fwd < 0)
                    fwd += 9;
                s32 back = cur - idx;
                if (back < 0)
                    back += 9;
                fn_1_113F64(self, fwd >= back ? -1 : 1);
            }
        }
    }
    for (s32 i = 0; i < 9; i++) {
        Widget* a = self->slot[i].a;
        if (F32(a, 0xAC) < 1.0f) {
            a->v20();
            place(self->slot[i].b, *(Vec3*)((u8*)self->slot[i].a + 0x30), self->offset);
        } else {
            a->v20();
        }
        self->slot[i].b->v20();
    }
    self->caption->v20();
}

extern "C" s32 fn_1_113EB0(Reel* self) {
    Vec3* p = (Vec3*)((u8*)self->caption + 0x30);
    u8 hidden = p->x == self->hide.x && p->y == self->hide.y && p->z == self->hide.z;
    if (hidden)
        return 10;
    return self->slot[(self->first + 3) % 9].id;
}

extern "C" u8 fn_1_113F24(Reel* self) {
    for (s32 i = 0; i < 9; i++) {
        if (F32(self->slot[i].a, 0xAC) < 1.0f)
            return 1;
    }
    return 0;
}

extern "C" void fn_1_113F64(Reel* self, s32 dir) {
    s32 up = dir > 0;
    for (s32 i = dir <= 0; i < 7 - up; i++) {
        fn_1_FE9F8(self->slot[(self->first + i) % 9].a, &self->pos[i + dir], self->speed, 0.0f);
    }
    self->first -= dir;
    if (self->first < 0)
        self->first += 9;
    else
        self->first %= 9;
    if (dir > 0)
        fn_1_ED0E8(self->slot[self->first].a, &self->pos[0]);
    else
        fn_1_ED0E8(self->slot[(self->first + 6) % 9].a, &self->pos[6]);
}
