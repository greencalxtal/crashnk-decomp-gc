// main_rel unit .text 0x27CC9C-0x27CF58
// Vector helpers of the Havok GJK simplex solver (fn_1_27B354).

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

// a/b are the per-point support vertices kept in step with the points.
struct SimplexState {
    int a[4];
    int b[4];
    int n;
};

static inline Vec4 Sub(const Vec4& a, const Vec4& b) {
    Vec4 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float Dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// out = cross(a - o, b - o); retail stores an unset register into w
extern "C" void fn_1_27CC9C(Vec4* out, const Vec4* o, const Vec4* a, const Vec4* b) {
    float ax = a->x - o->x;
    float ay = a->y - o->y;
    float az = a->z - o->z;
    float bx = b->x - o->x;
    float by = b->y - o->y;
    float bz = b->z - o->z;
    out->x = ay * bz - az * by;
    out->y = az * bx - ax * bz;
    out->z = ax * by - ay * bx;
}

extern "C" void fn_1_27CD04(float* out1, float* out2, float* out3, const Vec4* a, const Vec4* b,
                            const Vec4* c, const Vec4* d) {
    Vec4 ab = Sub(*a, *b);
    Vec4 ac = Sub(*a, *c);
    Vec4 ad = Sub(*a, *d);
    *out1 = Dot(ab, *a);
    *out2 = Dot(ac, *a);
    *out3 = Dot(ad, *a);
}

extern "C" void fn_1_27CDD8(SimplexState* state, Vec4* p, int i, int j) {
    int a = state->a[i];
    state->a[i] = state->a[j];
    state->a[j] = a;
    int b = state->b[i];
    state->b[i] = state->b[j];
    state->b[j] = b;

    float x = p[i].x;
    float y = p[i].y;
    float z = p[i].z;
    float w = p[i].w;
    p[i].x = p[j].x;
    p[i].y = p[j].y;
    p[i].z = p[j].z;
    p[i].w = p[j].w;
    p[j].x = x;
    p[j].y = y;
    p[j].z = z;
    p[j].w = w;
}

extern "C" void fn_1_27CE5C(float* out1, float* out2, const Vec4* a, const Vec4* b, const Vec4* c,
                            const Vec4* d) {
    Vec4 ab = Sub(*a, *b);
    Vec4 ac = Sub(*a, *c);
    *out1 = Dot(ab, *d);
    *out2 = Dot(ac, *d);
}

extern "C" void fn_1_27CEF4(float* out, const Vec4* a, const Vec4* b, const Vec4* c) {
    Vec4 ab = Sub(*a, *b);
    *out = Dot(ab, *c);
}
