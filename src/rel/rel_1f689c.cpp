// REL unit .text 0x1F689C..0x1F6DC4 (VV sprite group: initialisation from a
// parameter block and sprite phase spread). Names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void* vt;
    u32 rc;
};
struct Group;
struct Child {
    u32 pad0, pad4;
    Group* owner;   // 0x08
    void* c;        // 0x0C
};
struct Sprite {
    u32 pad0, pad4;
    float phase;    // 0x08
    Child* child;   // 0x0C
    Group* owner;   // 0x10
    void* a;        // 0x14
    u8 state;       // 0x18
    u8 pad19[0x17];
    u32 b;          // 0x30
};
struct Quad {
    float u0, v0, u1, v1;
};
struct Group {
    u8 pad0[0x24];
    s32 count;              // 0x24
    float life;             // 0x28
    Sprite** sprites;       // 0x2C
    s32 cells;              // 0x30
    Quad* quads;            // 0x34
    u32 pad38;
    s32 frames;             // 0x3C
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    float f70;
    void* p74;              // 0x74
    u32 pad78;
    s32 frames2;            // 0x7C
    float f80;
    float f84;
    float f88;
    float f8C;
    s32 n90;                // 0x90
    void* p94;              // 0x94
};
struct Params {
    u32 head;               // 0x00
    u32 pad4[3];
    s32 grid;               // 0x10
    u32 pad14;
    float life;             // 0x18
    u32 pad1C;
    float f20;              // 0x20
    s32 count;              // 0x24
    s32 frames;             // 0x28
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    u32 pad50;
    float f54;
    float f58;
    s32 n5C;
    s32 n60;
    u32 pad64[4];
    float f74;
    float f78;
    u32 pad7C[3];
    float f88;
    float f8C;
    u32 u90;                // 0x90
};

extern "C" {
void* fn_8005A648(void* self, u32 size);
void* fn_8005A8B4(void* self);
Sprite* fn_1_1F3788(void* pool);
Child* fn_1_1F3C08(void* pool);
void fn_1_1F5D50(Group* self, Params* p);
void fn_1_1F65D8(Group* self, Params* p);
void fn_800590E4(void* p);
}
extern const float lbl_1_rodata_17498;

static inline float maxF(float a, float b) { return a > b ? a : b; }
static inline float minF(float a, float b) { return a < b ? a : b; }
static inline s32 atLeast1(s32 a) { return a > 1 ? a : 1; }

extern "C" {

s32 fn_1_1F689C(Group* self, Params* p) {
    if (self->sprites != 0) return 0;
    if (p->count == 0 || p->n5C == 0 || p->frames == 0 || p->n60 == 0 || p->head == 0) return 0;

    self->life = maxF(p->life, 0.001f);
    self->frames = atLeast1(p->frames);
    self->f50 = p->f2C;
    self->f54 = p->f30;
    self->f58 = p->f34;
    self->f5C = p->f38;
    self->f40 = p->f3C;
    self->f44 = p->f40;
    self->f60 = p->f44;
    self->f64 = p->f48;
    self->f68 = p->f4C;
    self->f6C = maxF(self->life - p->f20, 0.001f);
    self->f70 = p->f20;
    self->f48 = p->f54 / maxF(p->f40, 0.0001f) / (float)self->frames;
    self->f4C = (1.0f - minF(p->f58, 1.0f)) / (float)self->frames;
    self->n90 = atLeast1(p->n5C);
    self->frames2 = atLeast1(p->n60);
    self->f80 = p->f74;
    self->f84 = p->f78;
    self->f88 = p->f88 / maxF(p->f78, 0.0001f) / (float)self->frames2;
    self->f8C = (1.0f - minF(p->f8C, 1.0f)) / (float)self->frames2;

    s32 n = atLeast1(p->grid);
    self->cells = n * n;
    self->quads = (Quad*)fn_8005A648(self, self->cells * sizeof(Quad));
    float step = 1.0f / (float)n;
    for (u32 j = 0; j < n; j++) {
        for (u32 i = 0; i < n; i++) {
            self->quads[j * n + i].u0 = step * (float)i;
            self->quads[j * n + i].v0 = step * (float)j;
            self->quads[j * n + i].u1 = step * (float)(i + 1);
            self->quads[j * n + i].v1 = step * (float)(j + 1);
        }
    }

    fn_1_1F5D50(self, p);
    void* a = self->p74;
    void* c = self->p94;
    u32 b = p->u90;
    self->count = p->count;
    self->sprites = (Sprite**)fn_8005A648(self, self->count * 4);
    for (u32 k = 0; k < self->count; k++) {
        void* pool = fn_8005A8B4(self);
        self->sprites[k] = fn_1_1F3788(pool);
        Sprite* s = self->sprites[k];
        s->owner = self;
        s->a = a;
        s->b = b;
        void* pool2 = fn_8005A8B4(s);
        Rt* old = (Rt*)s->child;
        if (old) {
            old->rc = old->rc - 1;
            if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
        }
        s->child = fn_1_1F3C08(pool2);
        s->child->owner = self;
        s->child->c = c;
    }
    fn_1_1F65D8(self, p);
    return 1;
}

// Spreads the sprites' start phases evenly over the lifetime.
s32 fn_1_1F6D4C(Group* self, u8 state) {
    float step = self->life / (float)self->count;
    float t = lbl_1_rodata_17498;
    Sprite** it = self->sprites;
    for (u32 k = 0; k < self->count; k++, it++) {
        (*it)->state = state;
        (*it)->phase = t;
        t += step;
    }
    return 1;
}
}
