// REL unit .text 0x1F4BEC..0x1F5004: VV particle burst emitter. It fills the
// emit source block of a particle pool (rel_1f4130.cpp) with random spherical
// velocities and emits `perDir` particles along each of `dirs` directions.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail. lbl_1_bss_59A68 is a random generator object (virtual
// +0x2C returns an int in 0..0x7FFFFFFF).

typedef float f32;

struct Child {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88();
    virtual void v8C();
};

struct Rng {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28();
    virtual int next();    // 0x2C
    int seed4;             // 0x04
    int seed8;             // 0x08
};

struct Color {
    f32 r, g, b, a;
};

struct Config {
    char pad0[0x34];
    Color* colors;         // 0x34
    char pad38[0x44];
    unsigned int perDir;   // 0x7C
    f32 speedMin;          // 0x80
    f32 speedMax;          // 0x84
    f32 timeStep;          // 0x88
    f32 sizeStep;          // 0x8C
    unsigned int dirs;     // 0x90
};

struct Pool {
    char pad0[0x70];
    f32 src[32];           // 0x70: emit source block of fn_1_1F455C
};

struct Ref {
    int x0;
    unsigned int rc;       // 0x04
};

struct Emitter {
    char pad0[8];
    Config* cfg;           // 0x08
    Ref* pool;             // 0x0C
    Child* child;          // 0x10
};

extern "C" {
extern Rng lbl_1_bss_59A68;
extern f32 lbl_1_data_2BE18;              // 0.1
extern const f32 lbl_1_rodata_17498;      // 0.0
extern const f32 lbl_1_rodata_1749C;      // pi
extern const f32 lbl_1_rodata_174A0;      // 2147483647.0
extern const f32 lbl_1_rodata_174A4;      // 1.0
void fn_1_13A57C(f32* outSin, f32* outCos, f32 x);
void fn_1_1F444C(Pool* self, f32* src);
void fn_800590E4(void* p);
}

extern "C" void fn_1_1F4BEC(Emitter* self) {
    if (self->child != 0) self->child->v8C();
}

extern "C" void fn_1_1F4C24(Emitter* self, const f32* pos, int color) {
    Config* cfg = self->cfg;
    Pool* pool = (Pool*)self->pool;
    f32* s = pool->src;
    Rng* rng = &lbl_1_bss_59A68;   // through a pointer: retail calls virtually
    Color* c = &cfg->colors[color];
    for (unsigned int i = 0; i < cfg->dirs; i++) {
        f32 sin1, cos1, sin2, cos2;
        fn_1_13A57C(&sin1, &cos1,
                    lbl_1_rodata_1749C * (rng->next() / lbl_1_rodata_174A0) + lbl_1_rodata_17498);
        fn_1_13A57C(&sin2, &cos2,
                    lbl_1_rodata_1749C * (rng->next() / lbl_1_rodata_174A0) + lbl_1_rodata_17498);
        f32 x = cos1 * cos2;
        f32 y = sin1 * cos2;
        f32 z = sin2;
        s[1] = pos[0] + x * lbl_1_data_2BE18;
        s[2] = pos[1] + y * lbl_1_data_2BE18;
        s[3] = pos[2] + z * lbl_1_data_2BE18;
        f32 max = cfg->speedMax;
        f32 min = cfg->speedMin;
        f32 speed = (max - min) * (rng->next() / lbl_1_rodata_174A0) + min;
        s[4] = x * speed;
        s[5] = y * speed;
        s[6] = z * speed;
        s[28] = c->r;
        s[29] = c->g;
        s[30] = c->b;
        s[31] = c->a;
        s[13] = lbl_1_rodata_174A4;
        s[12] = lbl_1_rodata_174A4;
        s[11] = lbl_1_rodata_174A4;
        s[10] = lbl_1_rodata_174A4;
        s[0] = lbl_1_rodata_17498;
        for (unsigned int j = 0; j < cfg->perDir; j++) {
            s[10] -= cfg->sizeStep;
            s[11] -= cfg->sizeStep;
            s[12] -= cfg->sizeStep;
            s[13] -= cfg->sizeStep;
            fn_1_1F444C((Pool*)self->pool, ((Pool*)self->pool)->src);
            s[0] += cfg->timeStep;
        }
    }
}

extern "C" void fn_1_1F4F90() {
    lbl_1_bss_59A68.seed4 = 0xFFFF;
    lbl_1_bss_59A68.seed8 = 0xFFFF;
}

extern "C" void fn_1_1F4FAC(Emitter* self) {
    Ref* p = self->pool;
    if (p != 0) {
        p->rc--;
        if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
    self->pool = 0;
}
