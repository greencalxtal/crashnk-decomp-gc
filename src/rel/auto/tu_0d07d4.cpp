// REL unit .text 0xD07D4..0xD10AC (weapons/items): a thrown item. fn_1_D07F8
// launches it along a parabola from its position (+0x10) to a target point,
// fn_1_D0BB0 updates it per frame: flight along v90*t^2 + va0*t + vb0 (t =
// remaining seconds, counted down), then a fall until a ray cast hits ground.
// fn_1_D07D4 / fn_1_D1098 set the +0x80 timer and the +0x0C flag.
//
// Names are local placeholders: only offsets and arithmetic are from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

// Three-lane vector ops; the w lane is left alone, as retail does.
static inline void Add(Vec4& a, const Vec4& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline void Sub(Vec4& a, const Vec4& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

static inline void Scale(Vec4& a, f32 s) {
    a.x *= s;
    a.y *= s;
    a.z *= s;
}

struct Item {
    u8 pad0[0x0C];
    u8 b0C;          // 0x0C
    u8 pad0D[0x03];
    Vec4 pos;        // 0x10
    u8 pad20[4];
    u8 b24;          // 0x24
    u8 pad25[0x1B];
    void* obj40;     // 0x40
    u8 pad44[0x1C];
    f32 quat[8];     // 0x60
    s32 f80;         // 0x80
    u8 pad84[8];
    u8 b8C;          // 0x8C
    u8 pad8D[3];
    Vec4 v90;          // 0x90
    Vec4 va0;          // 0xA0
    Vec4 vb0;          // 0xB0
    s32 fC0;         // 0xC0, flight time left in ms
    u8 bC4;          // 0xC4, falling
};

struct Sub84C0 {
    u8 pad0[8];
    s32 delta;       // 0x8
};

struct Mgr84C0 {
    u8 pad0[4];
    Sub84C0* sub;    // 0x4
};

extern "C" {
extern void* lbl_1_bss_36990;
extern char* lbl_1_bss_60E68;
extern Mgr84C0* lbl_1_bss_84C0;
extern f32 lbl_1_data_11E38;

void fn_1_D0728(f32* out, const f32* in);
void fn_1_D59E0(void* unused, f32* s, void* object);
void fn_800A66FC(void* m);
void fn_800AAF98(const void* q, void* m);
u8 fn_1_232BAC(void* world, void* start, void* end, s32 a, s32 b);

// A zero argument selects the default timer of 1000.
void fn_1_D07D4(Item* self, unsigned long timer) {
    if (timer == 0) {
        self->f80 = 1000;
    } else {
        self->f80 = timer;
    }
    self->b0C = 1;
}

// Target a, lift direction b scaled by t, flight time count ms.
void fn_1_D07F8(Item* self, const Vec4* a, const Vec4* b, s32 count, f32 t) {
    self->b8C = 1;
    self->fC0 = count;
    f32 s = (f32)count / 1000.0f;

    Vec4 lift = *b;
    Scale(lift, t);
    Vec4 ctrl = self->pos;
    ctrl.w = 1.0f;
    Add(ctrl, *a);
    Scale(ctrl, 0.5f);
    Add(ctrl, lift);

    self->vb0 = *a;

    self->va0 = self->pos;
    self->va0.w = 1.0f;
    Sub(self->va0, self->vb0);
    Scale(self->va0, 0.25f);
    Sub(self->va0, ctrl);
    Add(self->va0, self->vb0);
    Scale(self->va0, 1.0f / (0.25f * s - 0.5f * s));

    self->v90 = self->va0;
    Scale(self->v90, -s);
    Sub(self->v90, self->vb0);
    Add(self->v90, self->pos);
    Scale(self->v90, 1.0f / (s * s));
}

void fn_1_D0BB0(Item* self) {
    if (self->b8C) {
        self->b24 = 0;
        self->fC0 -= (*(Mgr84C0**)&lbl_1_bss_84C0)->sub->delta;
        if (self->fC0 <= 0) {
            self->bC4 = 1;
            self->fC0 = 0;
            self->b8C = 0;
            self->b0C = 1;
        }

        f32 s = (f32)self->fC0 / 1000.0f;
        Vec4 quad = self->v90;
        Vec4 lin = self->va0;
        Scale(quad, s * s);
        Scale(lin, s);
        Add(quad, lin);
        Add(quad, self->vb0);
        self->pos.x = quad.x;
        self->pos.y = quad.y;
        self->pos.z = quad.z;

        fn_1_D59E0(*(void**)&lbl_1_bss_36990, (f32*)self, self->obj40);
    }

    if (self->bC4) {
        char* world = *(char**)(lbl_1_bss_60E68 + 0x74);
        Vec4 q;
        f32 m[16];

        fn_1_D0728(&q.x, self->quat);
        fn_800A66FC(m);
        fn_800AAF98(&q, m);

        // ray from one unit along the third matrix row to the fall step
        Vec4 dir;
        dir.x = m[8];
        dir.y = m[9];
        dir.z = m[10];
        dir.w = 1.0f;
        f32 step = 0.001f * (f32)(*(Mgr84C0**)&lbl_1_bss_84C0)->sub->delta;
        step *= lbl_1_data_11E38;

        Vec4 start = dir;
        Add(start, self->pos);
        start.w = 1.0f;
        Vec4 end = dir;
        Scale(end, -step);
        Add(end, self->pos);
        end.w = 1.0f;

        if (fn_1_232BAC(world, &start, &end, 0, 0)) {
            end = *(Vec4*)(world + 0x30);
            self->bC4 = 0;
            self->b0C = 1;
        }

        self->pos.x = end.x;
        self->pos.y = end.y;
        self->pos.z = end.z;
        fn_1_D59E0(*(void**)&lbl_1_bss_36990, (f32*)self, self->obj40);
    }
}

void fn_1_D1098(Item* self) {
    self->f80 = 0;
    self->b0C = 1;
}

}  // extern "C"
