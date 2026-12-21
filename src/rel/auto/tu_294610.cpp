// REL unit .text 0x294610..0x294E5C (Havok physics: shape sweep).
//
// fn_1_294610 releases every element of the shape's item array.
// fn_1_294668 stores the next path point and advances every item along it.
// fn_1_294798 marches a moving point through the shape's cell grid: it walks
// the cells between the current point and the target, asks the vtable
// callbacks (0x4C/0x58/0x60/0x64 and the 0x0C slot of the +0x80 helper) to
// update two 16-byte work buffers, and wraps the fractional coordinate at 1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail (build/GCNE7D/main_rel/asm/auto/tu_294610.s).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

// A path point: integer cell coordinate plus fractional position.
struct Vec2 {
    s32 x;  // 0x00
    f32 y;  // 0x04
};

// Vtable of the shape itself (only the slots the unit calls).
struct ShapeVt {
    u8 pad00[0xC];
    s32 (*fn0C)(void* self, Vec2* v, void* a, void* b, void* c, void* d,
                s32 e, f32 f);  // 0x0C
    u8 pad10[0x3C];
    void (*fn4C)(void* self, Vec2* v, s32 x);      // 0x4C
    u8 pad50[8];
    void (*fn58)(void* self, void* dst, s32* flag);  // 0x58
    u8 pad5C[4];
    void (*fn60)(void* self, void* dst);             // 0x60
    void (*fn64)(void* self, void* dst);             // 0x64
};

// Vtable of the +0x80 helper object.
struct OtherVt {
    u8 pad00[0xC];
    s32 (*fn0C)(void* self, Vec2* v, void* a, void* b, void* c, void* d,
                s32 e, f32 f);  // 0x0C
};

struct Other {
    OtherVt* vt;  // 0x00
};

// One swept item: flags byte at +0x18, two floats set by the sweep.
struct Item {
    u8 pad00[0x14];
    f32 f14;    // 0x14
    u8 f18;     // 0x18
    u8 pad19[0x187];
    f32 f1A0;   // 0x1A0
};

// The shape being swept.
struct Shape {
    ShapeVt* vt;      // 0x00
    u8 pad04[0x2C];   // 0x04..0x2F
    s32 count;        // 0x30 item count
    Item** items;     // 0x34
    u8 pad38[8];      // 0x38
    Vec2* points;     // 0x40 path points
    u8 pad44[8];      // 0x44
    s32 f4C;          // 0x4C
    u8 pad50[8];      // 0x50
    s32 f58;          // 0x58
    s32 f5C;          // 0x5C
    f32 f60;          // 0x60
    u8 pad64[4];      // 0x64
    s32 index;        // 0x68 current point (0 or 1)
    u8 pad6C[0x14];   // 0x6C
    Other* f80;       // 0x80
    u8 pad84[4];      // 0x84
    f32 f88;          // 0x88 cell size
    u8 pad8C[8];      // 0x8C
    void* f94;        // 0x94
    u8 pad98[8];      // 0x98
    void* fA0;        // 0xA0
    u8 padA4[1];      // 0xA4
    u8 fA5;           // 0xA5
};

extern "C" {
void fn_1_288B24(void* self);
void fn_1_28A67C(void* a, void* b, s32 c);
void fn_1_292208(void* obj, f32 d);
void fn_1_292918(void* obj);
void fn_1_293394(void* obj);
void fn_1_294668(Shape* self, Vec2* v);
f32 floor(f32 x);
f32 ceil(f32 x);
}

// Release every item.
extern "C" void fn_1_294610(Shape* self) {
    Item** p = self->items;
    Item** end = self->items + self->count;
    while (p != end) {
        fn_1_293394(*p);
        p++;
    }
}

// Store the next path point and advance every item along the delta.
extern "C" void fn_1_294668(Shape* self, Vec2* v) {
    Vec2* slot = &self->points[self->index];
    s32 dx = v->x - slot->x;
    f32 dy = v->y - slot->y;
    self->f5C = v->x;
    self->f60 = v->y;
    Vec2* dst = &self->points[self->index];
    dst->x = self->f5C;
    dst->y = self->f60;
    f32 d = (f32)dx + dy;
    Item** p = self->items;
    Item** end = p + self->count;
    while (p != end) {
        Item* it = *p;
        fn_1_292918(it);
        u8 b = it->f18;
        if ((b & 0x20) == 0 && (b & 0x80) == 0) {
            fn_1_292208(it, d);
        }
        it->f14 = 1.0f;
        p++;
        it->f1A0 = d;
    }
}

// March the point through the grid from the current path point to v.
extern "C" void fn_1_294798(Shape* self, Vec2* v) {
    fn_1_288B24(self);
    if (self->fA5 != 0) {
        Vec2 p;
        p.x = v->x;
        p.y = v->y;
        fn_1_294668(self, &p);
        return;
    }
    Item** ip = self->items;
    Item** iend = ip + self->count;
    while (ip != iend) {
        fn_1_292918(*ip);
        ip++;
    }
    Vec2* cur = &self->points[self->index];
    s32 flag8 = 0;
    s32 dx = v->x - cur->x;
    f32 d = (f32)dx + (v->y - cur->y);
    if (self->f80 == 0 || self->count <= 0) {
        // No helper: just move the current point.
        self->vt->fn60(self, (void*)(self->f4C + self->index * 0x10));
        self->vt->fn58(self, (void*)(self->f58 + self->index * 0x10), &flag8);
        s32 idx = self->index;
        s32 base = self->f4C;
        void* sub = (char*)self + 0x14;
        Vec2* pt = &self->points[idx];
        Vec2 pp;
        pp.x = pt->x;
        pp.y = pt->y;
        s32 other = (idx == 0) ? 0x10 : 0;
        self->f80->vt->fn0C(self->f80, &pp, (void*)(base + idx * 0x10),
                           (void*)(self->f58 + idx * 0x10), sub,
                           (void*)(base + other), flag8,
                           (f32)(v->x - pt->x) + (v->y - pt->y));
        self->vt->fn64(self, (void*)(self->f4C + ((self->index == 0) ? 0x10 : 0)));
    } else if (self->f88 > 0.0f && d > self->f88) {
        // March in cell-size steps, keeping the remainder.
        u8 side = 0;
        self->vt->fn60(self, (void*)(self->f4C + self->index * 0x10));
        f32 step = self->f88;
        Vec2* p0 = &self->points[self->index];
        s32 posX = p0->x;
        f32 posY = p0->y;
        s32 steps = (s32)(d / step);
        f32 rest = d - (f32)steps * step;
        for (s32 i = 0; i < steps; i++) {
            s32 moved = 0;
            s32 flag = 0;
            Vec2* pc = &self->points[self->index];
            if (posX != pc->x || posY != pc->y) {
                moved = 1;
            }
            if (moved != 0) {
                Vec2 q;
                q.x = posX;
                q.y = posY;
                self->vt->fn4C(self, &q, posX);
            }
            s32 off = side * 0x10;
            self->vt->fn58(self, (void*)((char*)self->fA0 + off), &flag);
            void* dst94 = (char*)self->f94 + off;
            self->vt->fn60(self, dst94);
            void* sub = (char*)self + 0x14;
            Vec2 q;
            q.x = posX;
            q.y = posY;
            s32 other = (side == 0) ? 0x10 : 0;
            self->f80->vt->fn0C(self->f80, &q, dst94,
                               (void*)((char*)self->fA0 + off), sub,
                               (void*)((char*)dst94 + other), flag, self->f88);
            side ^= 1;
            self->vt->fn64(self, (void*)((char*)self->f94 + (side == 0 ? 0x10 : 0)));
            f32 frac = posY + self->f88;
            posY = frac;
            if (__fabsf(frac) >= 1.0f) {
                f32 whole;
                if (frac > 0.0f) {
                    whole = floor(frac);
                } else {
                    whole = ceil(frac);
                }
                posY = frac - whole;
                posX += (s32)whole;
            }
        }
        if (rest > 0.000001f) {
            s32 moved = 0;
            s32 flag = 0;
            Vec2* pc = &self->points[self->index];
            if (posX != pc->x || posY != pc->y) {
                moved = 1;
            }
            if (moved != 0) {
                Vec2 q;
                q.x = posX;
                q.y = posY;
                self->vt->fn4C(self, &q, posX);
            }
            s32 off = side * 0x10;
            self->vt->fn58(self, (void*)((char*)self->fA0 + off), &flag);
            void* dst94 = (char*)self->f94 + off;
            self->vt->fn60(self, dst94);
            void* sub = (char*)self + 0x14;
            Vec2 q;
            q.x = posX;
            q.y = posY;
            s32 other = (self->index == 0) ? 0x10 : 0;
            self->f80->vt->fn0C(self->f80, &q, dst94,
                               (void*)((char*)self->fA0 + off), sub,
                               (void*)((char*)self->f4C + other), flag, rest);
            self->vt->fn64(self, (void*)((char*)self->f4C + other));
        } else {
            s32 base = self->f4C;
            void* slot = (void*)((char*)base + (self->index == 0 ? 0x10 : 0));
            fn_1_28A67C((void*)((char*)slot + 4),
                        (void*)((char*)self->f94 + side * 0x10 + 4), base);
            *(s32*)slot = *(s32*)((char*)slot + 0xC);
        }
    } else {
        // Close enough: one step.
        self->vt->fn60(self, (void*)(self->f4C + self->index * 0x10));
        self->vt->fn58(self, (void*)(self->f58 + self->index * 0x10), &flag8);
        s32 idx = self->index;
        s32 base = self->f4C;
        void* sub = (char*)self + 0x14;
        Vec2* pt = &self->points[idx];
        Vec2 pp;
        pp.x = pt->x;
        pp.y = pt->y;
        s32 other = (idx == 0) ? 0x10 : 0;
        self->f80->vt->fn0C(self->f80, &pp, (void*)(base + idx * 0x10),
                           (void*)(self->f58 + idx * 0x10), sub,
                           (void*)(base + other), flag8,
                           (f32)(v->x - pt->x) + (v->y - pt->y));
        self->vt->fn64(self, (void*)(self->f4C + ((self->index == 0) ? 0x10 : 0)));
    }
    self->f5C = v->x;
    self->f60 = v->y;
    Vec2* dst = &self->points[(self->index == 0) ? 1 : 0];
    dst->x = self->f5C;
    dst->y = self->f60;
    self->index = (self->index == 0) ? 1 : 0;
    Item** p = self->items;
    while (p != iend) {
        Item* it = *p;
        p++;
        it->f14 = 1.0f;
        it->f1A0 = d;
    }
}
