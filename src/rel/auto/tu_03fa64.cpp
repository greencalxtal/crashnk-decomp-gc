// main_rel unit .text 0x3FA64-0x40B98
// Front end: player-join popup screen (three looping sounds, title text and icon).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

extern "C" void fn_800590E4(void* p);

// Reference-counted engine object.
struct Obj {
    void* vt;
    s32 rc; // 0x04
};

static inline void release(Obj* p) {
    if (p) {
        p->rc--;
        if ((p->rc & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

struct Ref {
    Obj* p;
    Ref(Obj* o) : p(o) {
        if (p)
            p->rc++;
    }
    Ref(const Ref& o) : p(o.p) {
        if (p)
            p->rc++;
    }
    ~Ref() { release(p); }
    Ref& operator=(const Ref& o) {
        if (o.p)
            o.p->rc++;
        release(p);
        p = o.p;
        return *this;
    }
};

// Takes over a reference returned as a raw pointer.
struct Held {
    Obj* p;
    Held(void* o) : p((Obj*)o) {}
    ~Held() { release(p); }
};

struct Screen {
    void* mgr;      // 0x00
    Obj* title;     // 0x04
    u8 done;        // 0x08
    Obj* icon;      // 0x0C
    s32 sound[3];   // 0x10
    u8 active;      // 0x1C
    u8 wasActive;   // 0x1D
    s32 deadline;   // 0x20
    u32 musicLeft;  // 0x24
    u32 musicRight; // 0x28
};

struct Vec {
    f32 x, y, z;
    Vec() {}
    Vec(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
};

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 a, f32 b) : x(a), y(b) {}
};

struct Matrix {
    f32 m[16];
};

// Result pair in r3:r4; only the first word is tested.
typedef long long Pair;

class Ctrl {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual Pair v34(s32 a); // 0x34
};

class Allocator {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size); // 0x1C
};

class Node {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60(Matrix* m); // 0x60
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(s32 a); // 0x74
    virtual u8 v78(void* a); // 0x78
    virtual void v7C(s32 a); // 0x7C
    virtual void v80(s32 a); // 0x80

    s32 rc;      // 0x04
    u8 pad[0x24];
    s32 f2C;     // 0x2C
    u8 pad2[0xC];
    s32 f3C;     // 0x3C
};

extern "C" {
extern u8* lbl_1_bss_730;
extern u8* lbl_1_bss_4F1B0;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_7178;
extern u8* lbl_1_bss_84C0;
extern void* lbl_1_bss_43CDC;
extern u8* lbl_1_bss_28B0;
extern u8* lbl_1_bss_1ED2C;
extern u8* lbl_1_bss_4604;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_E78;
extern u8 lbl_1_bss_D269;
extern u8 lbl_1_bss_D270;
extern s32 lbl_1_bss_D274;
extern u8 lbl_1_bss_D278;
// lbl_1_data_5050: names, format strings and the chosen rows of this screen.
extern char lbl_1_data_5050[];
extern void* lbl_1_data_5110[];
extern s32 lbl_1_data_511C;
extern char lbl_1_data_5120[][0x20];
extern char lbl_1_data_5240[];
extern char lbl_1_data_5254[];
extern const f32 lbl_1_rodata_14370;
extern const f32 lbl_1_rodata_14374;
extern const f32 lbl_1_rodata_14378;
extern const f32 lbl_1_rodata_1437C;
extern const f32 lbl_1_rodata_14388;
extern const f32 lbl_1_rodata_1438C;
extern const f32 lbl_1_rodata_14390;
extern const f32 lbl_1_rodata_14394;

Allocator* fn_1_136A10(void* a, s32 b);
void* fn_1_1C6EBC(void* mem, Allocator* alloc);
void fn_1_1C55D0(void* obj);
void fn_1_38E74(void* self, void* arg1);
void fn_1_391D8(void* self, s32 arg);
void fn_1_40534(Screen* self);
void fn_1_41368(Screen* self);
void fn_1_1C6240(void* obj);
void fn_1_4894C(s32 a);
void fn_1_20910(void* list, s32 arg);
void fn_1_3FDC0(Screen* self);
void fn_1_3FE7C(Screen* self);
void fn_1_103308(void* mgr, s32 id);
void fn_1_104020(void* self);
void fn_1_103B9C(void* obj);
void fn_1_1060B0(void* self);
void fn_1_1C6608(void* obj);
void fn_1_3ACBC(void);
void fn_1_39218(void* obj);
void fn_80006E00(void* p);
s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
void fn_1_48BC4(u8 arg);
Ctrl* fn_1_208DC(void* list, s32 index);
void fn_1_9550(void* a, void* b);
void fn_1_1C6B94(void* self);
u8 fn_1_103348(void* self, s32 handle);
unsigned long strlen(const char*);
void fn_1_1032D0(void* mgr, s32 id, f32* pos, s32 a, f32 c, f32 d);
u8 fn_1_1C6AB0(void* self);
void fn_80112E94(void* a, void* b);
void fn_1_40364(s32 i);
s32 fn_1_68BBC(void* self, const char* name, const char* key, s32 a, s32 b, s32 c, s32 d, void* cb, s32 e);
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void fn_1_13A2DC(void* buf, s32 n, const char* fmt, ...);
u8 fn_1_80D80(void* obj, s32 a, s32 b);
u8 fn_1_811B8(void* obj);
s32 fn_1_59A10(s32 id);
void* fn_1_59C14(s32 id);
void* fn_1_9F9C(void* a, void* b);
char* strchr(const char* s, int c);
void* fn_1_F765C(void* a);
f32 fn_80147CD8(void* font, void* text);
Ref fn_1_40D10(Screen* self, char* text, char* style, Vec* pos);
void* fn_800F5AD0(void* a);
void* fn_8014EBA0(void* ctx);
void fn_8014E7E4(void* self, const Vec2* v);
void fn_8014E830(void* self, const Vec2* a, const Vec2* b);
void* fn_80098284(void* pool);
void* fn_800CC6E4(void* pool);
void* fn_80097A64(void* pool);
void fn_80097578(void* self, void* value, s32 index);
void fn_8005B9F8(void* list, void* value);
void fn_800A66FC(void* m);
void fn_800A6E80(void* m, Vec* v);
}

#define K70 lbl_1_rodata_14370
#define K74 lbl_1_rodata_14374
#define K78 lbl_1_rodata_14378
#define K7C lbl_1_rodata_1437C
#define K88 lbl_1_rodata_14388
#define K8C lbl_1_rodata_1438C
#define K90 lbl_1_rodata_14390
#define K94 lbl_1_rodata_14394
#define DATA(off) (data + (off))
#define NAMES ((char**)DATA(0xC0))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" Screen* fn_1_3FA64(Screen* self, void* mgr) {
    self->mgr = mgr;
    self->title = 0;
    if (self->title)
        self->title->rc++;
    self->done = 0;
    self->icon = 0;
    if (self->icon)
        self->icon->rc++;
    self->active = 0;
    self->wasActive = 0;
    Allocator* alloc = fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
    if (lbl_1_bss_4F1B0 == 0) {
        void* mem = alloc->alloc(0x90);
        if (mem != 0)
            mem = fn_1_1C6EBC(mem, alloc);
        lbl_1_bss_4F1B0 = (u8*)mem;
    }
    fn_1_1C55D0(lbl_1_bss_4F1B0);
    fn_1_38E74(lbl_1_bss_B834, *(void**)(lbl_1_bss_4F1B0 + 8));
    fn_1_391D8(lbl_1_bss_B834, 1);
    fn_1_40534(self);
    fn_1_41368(self);
    fn_1_1C6240(lbl_1_bss_4F1B0);
    fn_1_4894C(2);
    fn_1_20910(lbl_1_bss_7178, 1);
    for (s32 i = 0; i < 3; i++)
        self->sound[i] = -1;
    self->deadline = *(s32*)(*(u8**)(lbl_1_bss_84C0 + 4) + 0xC) + 7000;
    fn_1_3FDC0(self);
    return self;
}

// Destructor; flag > 0 also frees the object.
extern "C" Screen* fn_1_3FC08(Screen* self, s16 flag) {
    if (self) {
        fn_1_3FE7C(self);
        void* mgr = lbl_1_bss_43CDC;
        for (s32 i = 0; i < 3; i++) {
            if (self->sound[i] != -1)
                fn_1_103308(mgr, self->sound[i]);
            lbl_1_data_5120[i][0] = 0;
        }
        fn_1_104020(mgr);
        fn_1_103B9C(mgr);
        fn_1_1060B0(mgr);
        fn_1_1C6608(lbl_1_bss_4F1B0);
        fn_1_3ACBC();
        fn_1_39218(lbl_1_bss_B834);
        lbl_1_bss_D270 = 0;
        lbl_1_data_511C = 100;
        release(self->title);
        self->title = 0;
        release(self->icon);
        self->icon = 0;
        // member destructors: both are null here
        release(self->icon);
        release(self->title);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_3FDC0(Screen* self) {
    Vec left(K70, K74, K74);
    self->musicLeft = fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_5240, &left, 0, 0, K74, K78);
    Vec right(K78, K74, K74);
    self->musicRight = fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_5254, &right, 0, 0, K74, K78);
}

extern "C" void fn_1_3FE7C(Screen* self) {
    if (self->musicLeft != -1)
        fn_1_103308(lbl_1_bss_43CDC, self->musicLeft);
    if (self->musicRight != -1)
        fn_1_103308(lbl_1_bss_43CDC, self->musicRight);
    fn_1_104020(lbl_1_bss_43CDC);
}

// Per-frame update: controller input, sound volumes and the fade towards the deadline.
extern "C" void fn_1_3FEF4(Screen* self) {
    char* data = lbl_1_data_5050;
    if (lbl_1_bss_28B0[0x74] != 0)
        return;
    fn_1_48BC4(1);
    if (self->active == 0 && self->wasActive == 0) {
        for (s32 i = 0; i < 4; i++) {
            Ctrl* pad = fn_1_208DC(lbl_1_bss_7178, i);
            if (pad) {
                Pair pressed = pad->v34(0xF);
                if ((s32)(pressed >> 32) > 0) {
                    *(s32*)(lbl_1_bss_28B0 + 0x64) = *(s32*)DATA(0x218);
                    fn_1_9550(*(void**)(lbl_1_bss_28B0 + 0x6C), lbl_1_bss_28B0 + 0x5C);
                }
            }
        }
    }
    self->wasActive = self->active;
    fn_1_1C6B94(lbl_1_bss_4F1B0);
    s32 left = *(s32*)(*(u8**)(lbl_1_bss_84C0 + 4) + 0xC) - self->deadline;
    f32 fade = K78 - MAX(MIN((f32)left / K7C, K78), K74);
    void* mgr = lbl_1_bss_43CDC;
    for (s32 i = 0; i < 3; i++) {
        if (self->sound[i] != -1 &&
            (lbl_1_bss_4F1B0[0x5B + i] != 0 || fn_1_103348(mgr, self->sound[i]))) {
            fn_1_103308(mgr, self->sound[i]);
            self->sound[i] = -1;
        }
        char* name = DATA(0xD0) + i * 0x20;
        if (name[0] != 0 && self->sound[i] == -1) {
            s32 len = strlen(name);
            if (lbl_1_bss_4F1B0[0x58 + i] != 0)
                name[len - 1] = '2';
            else
                name[len - 1] = '1';
            self->sound[i] = fn_1_1031B8(mgr, name, 0, 0, 1,
                                         i == *(s32*)DATA(0xCC) ? K74 : K78, K78);
        }
        if (self->sound[i] != -1 && !fn_1_103348(mgr, self->sound[i]))
            fn_1_1032D0(mgr, self->sound[i], 0, 0, K74, fade);
    }
    if (self->done == 0 && !fn_1_1C6AB0(lbl_1_bss_4F1B0)) {
        self->done = 1;
        fn_80112E94(*(void**)(lbl_1_bss_4F1B0 + 8), self->title);
    }
}

extern "C" void fn_1_40270(void) {
    char* data = lbl_1_data_5050;
    s32 count = MIN(lbl_1_bss_D274, 3);
    for (s32 i = 0; i < count; i++) {
        fn_1_40364(i);
        fn_1_68BBC(lbl_1_bss_16CB0, DATA(0x130) + i * 0x40, DATA(0x21C), 1, 0, 0, 0, 0, 0);
    }
    s32 heap = *(s32*)(lbl_1_bss_730 + 0x58);
    void* alloc = fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
    fn_1_6DD8(lbl_1_bss_E78, DATA(0x224), alloc, heap, heap, 0, 0, 0, 0);
}

// Builds the movie path and the event name of join slot i.
extern "C" void fn_1_40364(s32 i) {
    char* data = lbl_1_data_5050;
    const char* suffix = DATA(0x240);
    if (i == 0)
        suffix = DATA(0x23C);
    fn_1_13A2DC(DATA(0x130) + i * 0x40, 0x40, DATA(0x244), DATA(0x24C), NAMES[i], suffix);
    fn_1_13A2DC(DATA(0xD0) + i * 0x20, 0x20, DATA(0x25C), NAMES[i],
                i == 0 ? DATA(0x23C) : DATA(0x240));
}

// Records the choice of row `row` while the menu accepts it.
extern "C" void fn_1_40404(s32 id, u8 flag, s32 row) {
    if ((fn_1_80D80(lbl_1_bss_1ED2C, *(s32*)(lbl_1_bss_28B0 + 0x180),
                    *(s32*)(lbl_1_bss_28B0 + 0x184)) &&
         fn_1_811B8(lbl_1_bss_1ED2C)) ||
        lbl_1_bss_1ED2C[0x183] != 0) {
        if (lbl_1_bss_1ED2C != 0 && lbl_1_bss_28B0 != 0)
            lbl_1_bss_D278 = fn_1_80D80(lbl_1_bss_1ED2C, *(s32*)(lbl_1_bss_28B0 + 0x180),
                                        *(s32*)(lbl_1_bss_28B0 + 0x184));
        else
            lbl_1_bss_D278 = 0;
        if (row <= 2) {
            lbl_1_data_5110[row] = fn_1_59C14(fn_1_59A10(id));
            if (lbl_1_bss_D270 == 0) {
                lbl_1_bss_D270 = flag;
                if (flag != 0 && lbl_1_data_511C > row)
                    lbl_1_data_511C = row;
            }
        }
    }
}

// Creates the two-line title text and the icon centred above the screen.
extern "C" void fn_1_40534(Screen* self) {
    char* data = lbl_1_data_5050;
    char text[0x80];
    fn_1_13A2DC(text, 0x80, DATA(0x284), fn_1_9F9C(DATA(0x268), DATA(0x274)));
    char* split = strchr(text, '@');
    *split = 0;
    char first[0x40];
    fn_1_13A2DC(first, 0x40, DATA(0x284), text);
    char second[0x40];
    fn_1_13A2DC(second, 0x40, DATA(0x284), split + 1);

    void* font = fn_1_F765C(DATA(0x288));
    f32 firstW = fn_80147CD8(font, first);
    f32 width;
    if (*(s32*)(lbl_1_bss_730 + 0xA70) == 1) {
        firstW *= K88;
        lbl_1_bss_D269 = 1;
        width = K8C + (K88 * fn_80147CD8(font, second) + firstW);
    } else {
        width = K8C + (firstW + fn_80147CD8(font, second));
    }

    Vec pos;
    pos.x = K90 * ((f32) * (s32*)(lbl_1_bss_4604 + 0x34) - width);
    pos.y = K94 * (f32) * (s32*)(lbl_1_bss_4604 + 0x38);
    pos.z = K74;
    *(Ref*)&self->title = fn_1_40D10(self, first, DATA(0x288), &pos);

    Vec pos2;
    pos2.x = K8C + (pos.x + firstW);
    pos2.y = pos.y;
    pos2.z = K74;
    {
        Ref r = fn_1_40D10(self, second, DATA(0x288), &pos2);
        fn_80112E94(self->title, r.p);
    }
    if (*(s32*)(lbl_1_bss_730 + 0xA70) == 1)
        lbl_1_bss_D269 = 0;

    Held group(fn_800F5AD0(*(void**)(lbl_1_bss_730 + 0x58)));
    fn_80112E94(self->title, group.p);

    Held icon(fn_8014EBA0(*(void**)(lbl_1_bss_730 + 0x58)));
    Vec2 size(K8C, K8C);
    fn_8014E7E4(icon.p, &size);

    Held attrs(fn_80098284(*(void**)(lbl_1_bss_730 + 0x58)));
    Held tex(fn_800CC6E4(*(void**)(lbl_1_bss_730 + 0x58)));
    if (((Node*)tex.p)->v78(DATA(0x224))) {
        Held bind(fn_80097A64(*(void**)(lbl_1_bss_730 + 0x58)));
        Node* n = (Node*)bind.p;
        n->v74(0);
        n->v78((void*)2);
        n->v7C(0);
        n->v80(0);
        n->f2C = 0;
        n->v74(1);
        n->v78((void*)1);
        n->f3C = 1;
        fn_80097578(n, tex.p, 0);
        ((Node*)attrs.p)->v78(n);
        fn_8005B9F8(*(void**)((u8*)group.p + 0x20), attrs.p);
    }

    f32 screenH = (f32) * (s32*)(lbl_1_bss_4604 + 0x38);
    s32 screenW = *(s32*)(lbl_1_bss_4604 + 0x34);
    Matrix m;
    fn_800A66FC(&m);
    Vec at;
    at.x = K90 * ((f32)screenW - width) + firstW;
    at.y = K94 * screenH;
    at.z = K74;
    fn_800A6E80(&m, &at);
    (*(Node**)((u8*)icon.p + 8))->v60(&m);

    Vec2 uv1(K78, K74);
    Vec2 uv0(K74, K78);
    fn_8014E830(icon.p, &uv0, &uv1);
    fn_80112E94(group.p, *(void**)((u8*)icon.p + 8));
}
