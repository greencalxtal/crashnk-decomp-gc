// main_rel unit .text 0x2F2864-0x2F3140
// Fourth-order Runge-Kutta step over n floats, and the integrator's constructor.

typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

struct Time {
    s32 i;  // whole part
    f32 f;  // fraction, kept in (-1, 1)
};

// derivative source; eval at vtable offset 0x14
struct Deriv {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
#ifdef PORT  // PowerPC passes a struct by address
    virtual void eval(const Time& t, f32** y, f32** dydt);
#else
    virtual void eval(Time t, f32** y, f32** dydt);
#endif
};

struct Vec {
    u32 cap;
    u32 count;
    void* data;
};

struct Buffer {
    f32* data;
    Vec vec;
};

struct Rk4 {
    void* vtable;
    u32 size;
    Buffer k[3];
};

extern "C" {
extern char lbl_1_data_369F8[];
extern char lbl_1_data_392A4[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_data_392A0;
double floor(double x);
double ceil(double x);
void fn_1_2574E0(Vec* v, s32 n, f32* fill);
void fn_1_288F98(Buffer* b);
}

static inline Time advance(const Time* t, f32 dt) {
    Time r;
    f32 f = t->f + dt;
    s32 i = t->i;
    if ((f32)__fabs(f) >= 1.0f) {
        f32 whole = f > 0.0f ? (f32)floor(f) : (f32)ceil(f);
        f -= whole;
        i += (s32)whole;
    }
    r.i = i;
    r.f = f;
    return r;
}

static inline void resize(Buffer* b, s32 n) {
    fn_1_2574E0(&b->vec, n, &lbl_1_data_392A0);
    b->data = (f32*)b->vec.data;
}

extern "C" void fn_1_2F2864(Rk4* self, const Time* t, f32** y0, f32** dydt, Deriv* deriv,
                            f32** y, s32 n, f32 h) {
    s32 i;
    f32 half;
    resize(&self->k[0], n);
    resize(&self->k[1], n);
    resize(&self->k[2], n);

    half = 0.5f * h;
    for (i = 0; i < n; i++) {
        (*y)[i] = half * (*dydt)[i] + (*y0)[i];
    }
    deriv->eval(advance(t, half), y, &self->k[0].data);
    for (i = 0; i < n; i++) {
        (*y)[i] = half * self->k[0].data[i] + (*y0)[i];
    }
    deriv->eval(advance(t, half), y, &self->k[1].data);
    for (i = 0; i < n; i++) {
        (*y)[i] = h * self->k[1].data[i] + (*y0)[i];
    }
    deriv->eval(advance(t, h), y, &self->k[2].data);

    f32* d = *dydt;
    f32* base = *y0;
    f32 sixth = h / 3.0f;
    for (i = 0; i < n; i++) {
        (*y)[i] = sixth * (0.5f * self->k[2].data[i] +
                           (self->k[1].data[i] + (0.5f * d[i] + self->k[0].data[i]))) +
                  base[i];
    }
}

extern "C" Rk4* fn_1_2F30D4(Rk4* self) {
    self->vtable = lbl_1_data_3CF0;
    self->vtable = lbl_1_data_369F8;
    self->vtable = lbl_1_data_392A4;
    fn_1_288F98(&self->k[0]);
    fn_1_288F98(&self->k[1]);
    fn_1_288F98(&self->k[2]);
    return self;
}
