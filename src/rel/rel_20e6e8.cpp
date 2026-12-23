// REL unit .text 0x20E6E8..0x20EB60: a ribbon/trail emitter (ring buffer of
// 0x34-byte points). Names are placeholders: only offsets and call targets
// are verified from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef unsigned long long u64;
typedef signed long long s64;

struct Point {
    u8 pad0[8];
    u32 f8;
    float pos[3];       // 0x0C
    float width[2];     // 0x18
    float age;          // 0x20
    float alpha;        // 0x24
    float uv[2];        // 0x28
    u32 color;          // 0x30
};

struct DrawEntry {
    u8 pad0[0xC];
    Point* point;       // 0x0C
};

struct Trail {
    u8 pad0[0x4C];
    s32 drawCount;      // 0x4C
    DrawEntry* draws;   // 0x50
    u8 pad54[0x5C - 0x54];
    float startAlpha;   // 0x5C
    float alphaRate;    // 0x60
    float startWidth;   // 0x64
    float widthRate;    // 0x68
    float period;       // 0x6C
    s32 capacity;       // 0x70
    s32 head;           // 0x74
    s32 tail;           // 0x78
    Point* points;      // 0x7C
    u8 pad80[8];
    u32 lastTimeHi;     // 0x88
    u32 lastTimeLo;     // 0x8C
    float accum;        // 0x90
    float pos[3];       // 0x94
    u8 paused;          // 0xA0
};

struct Stack {
    u8 pad0[8];
    s32 count;          // 0x08
    u8 padC[4];
    s32* items;         // 0x10
    s32 fallback;       // 0x14
    s32 top;            // 0x18
};
struct StackList {
    u8 pad0[0x10];
    Stack** items;      // 0x10
};
struct Scene {
    u8 pad0[0x10];
    StackList* stacks;  // 0x10
    u8 pad14[0x44 - 0x14];
    s32* indices;       // 0x44
};
struct Context {
    void** vt;
    u8 pad4[0x34 - 4];
    Scene* scene;       // 0x34
    u8 pad38[0xA4 - 0x38];
    float view[1];      // 0xA4
};
struct Channel {
    u8 pad0[8];
    s32 index;          // 0x08
};

extern "C" {
u8 fn_8005A5AC(void* obj, void* meta);
void fn_1_1826C0(void* self, void* obj);
void fn_800A66FC(float* m);
void fn_800A67F4(float* m, void* src, float* view);
void fn_800A6EFC(float* m, float* out);
extern void* lbl_1_bss_5D224;
extern Channel* lbl_80239590;
extern float lbl_80239ACC[2];
extern const float lbl_1_rodata_176C8;    // 0.0f
extern const float lbl_1_rodata_176CC;    // 1.0f
extern const float lbl_1_rodata_176D0;    // seconds per time unit

void fn_1_20E8CC(Trail* t, float dt);
void fn_1_20E97C(Trail* t, float dt);
void fn_1_20EACC(Trail* t);
void fn_1_20EB2C(Trail* t);

static inline Trail* asTrail(Trail* obj) {
    if (obj != 0 && fn_8005A5AC(obj, lbl_1_bss_5D224)) return obj;
    return 0;
}

void fn_1_20E6E8(void* self, Trail* obj) {
    Trail* t = asTrail(obj);
    if (t != 0) fn_1_20EB2C(t);
    fn_1_1826C0(self, obj);
}

void fn_1_20E760(Trail* t, Context* ctx) {
    float dt = lbl_1_rodata_176C8;
    u64 now = ((u64 (*)(Context*))ctx->vt[0x5C / 4])(ctx);
    u64 last = (u64)t->lastTimeHi << 32 | t->lastTimeLo;
    if (last != 0) dt = lbl_1_rodata_176D0 * (float)(s64)(now - last);
    t->lastTimeHi = now >> 32;
    t->lastTimeLo = (u32)now;

    Scene* scene = ctx->scene;
    Stack* stack = scene->stacks->items[scene->indices[lbl_80239590->index]];
    s32 node;
    if (stack->top >= 0) {
        node = stack->items[stack->top];
    } else if (stack->count != 0) {
        node = stack->items[stack->count - 1];
    } else {
        node = stack->fallback;
    }

    float m[16];
    fn_800A66FC(m);
    fn_800A67F4(m, (char*)node + 0xC, ctx->view);
    fn_800A6EFC(m, t->pos);
    if (dt < lbl_1_rodata_176C8) dt = -dt;
    fn_1_20E8CC(t, dt);
    fn_1_20E97C(t, dt);
    fn_1_20EACC(t);
}

// Fade and widen every live point.
void fn_1_20E8CC(Trail* t, float dt) {
    s32 i = t->head;
    if (i == -1) return;
    do {
        Point* p = &t->points[i];
        p->alpha += t->alphaRate * dt;
        float a = p->alpha;
        a = a < lbl_1_rodata_176CC ? a : lbl_1_rodata_176CC;
        a = a > lbl_1_rodata_176C8 ? a : lbl_1_rodata_176C8;
        p->alpha = a;
        p->width[0] += t->widthRate * dt;
        p->width[1] += t->widthRate * dt;
        i = (i + 1) % t->capacity;
    } while (i != t->tail);
}

// Emit a new point each time the period elapses.
void fn_1_20E97C(Trail* t, float dt) {
    t->accum += dt;
    if (t->accum < t->period) return;
    t->accum -= t->period * (float)(s32)(t->accum / t->period);
    if (t->paused) return;

    s32 head = t->head;
    s32 tail = t->tail;
    if (head == -1) {
        t->head = 0;
        t->tail = (t->head + 1) % t->capacity;
    } else {
        if (tail == head) t->head = (head + 1) % t->capacity;
        t->tail = (t->tail + 1) % t->capacity;
    }
    Point* p = &t->points[tail];
    p->pos[0] = t->pos[0];
    p->pos[1] = t->pos[1];
    p->pos[2] = t->pos[2];
    float w = t->startWidth;
    p->width[0] = w;
    p->width[1] = w;
    p->uv[0] = lbl_80239ACC[0];
    p->uv[1] = lbl_80239ACC[1];
    p->alpha = t->startAlpha;
    p->age = lbl_1_rodata_176C8;
    p->color = 0xFFFFFF;
    p->f8 = 0;
}

// Append the live points to the draw list.
void fn_1_20EACC(Trail* t) {
    s32 i = t->head;
    if (i == -1) return;
    do {
        t->draws[t->drawCount].point = &t->points[i];
        t->drawCount++;
        i = (i + 1) % t->capacity;
    } while (i != t->tail);
}

void fn_1_20EB2C(Trail* t) {
    t->head = -1;
    t->tail = 0;
    t->paused = 1;
}

void fn_1_20EB48(Trail* t) {
    t->head = -1;
    t->tail = 0;
    t->paused = 0;
}
}
