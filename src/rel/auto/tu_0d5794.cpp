// main_rel unit .text 0xD5794-0xD5C0C
// Two collision-box builders. Both rotate the point p by the quaternion in
// s[0x60] (w) and s[0x70..0x78] (xyz), build four corners around s+0x10 and
// hand them to the collision code: fn_1_D5794 returns the new collision,
// fn_1_D59E0 adds the corners to the object passed as its third argument.
//
// EQUIVALENT, not matching: the float order differs from retail. Retail
// stores uninitialised FPRs into dead slots (sp+0x6c, and the spare words of
// the quaternion, which fn_1_17E3C/17D24 never read); the port leaves those unset.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

typedef float f32;

extern "C" {
void fn_1_17D24(f32* q, f32* v);
void fn_1_17E3C(f32* out, f32* q, f32* v);
char* fn_1_13A638(char* self, void* a, void* b, void* c, void* d, void* e);
void fn_1_13A790(void* object, void* a, void* b, void* c, void* d);
int fn_1_13B048(void* list, void* item);
}

// pts[0] = base, pts[1..3] = base + p.x / p.y / p.z rotated by q.
// s: 0x10 = centre, 0x60 = w, 0x70..0x78 = quaternion xyz, p: the point.
static void build_corners(f32* s, f32* p, f32 pts[4][3]) {
    f32 q[8] = {0};                       // only q[0] and q[4..6] are read
    f32 r[4];
    f32 a[4] = {p[0], 0.0f, 0.0f, 1.0f};
    f32 b[4] = {0.0f, p[1], 0.0f, 1.0f};
    f32 c[4] = {0.0f, 0.0f, p[2], 1.0f};

    q[0] = s[24];
    q[4] = s[28];
    q[5] = s[29];
    q[6] = s[30];

    fn_1_17E3C(r, q, p);
    fn_1_17D24(q, a);
    fn_1_17D24(q, b);
    fn_1_17D24(q, c);

    for (int i = 0; i < 3; i++) {
        f32 base = s[4 + i] - 0.5f * r[i];
        pts[0][i] = base;
        pts[1][i] = base + a[i];
        pts[2][i] = base + b[i];
        pts[3][i] = base + c[i];
    }
}

extern "C" char* fn_1_D5794(char* self, f32* s, f32* p) {
    f32 pts[4][3];
    build_corners(s, p, pts);

    char* result = fn_1_13A638(*(char**)self, pts[0], pts[1], pts[2], pts[3], s);
    fn_1_13B048(*(void**)(self + 0x10), result);
    return result;
}

extern "C" void fn_1_D59E0(void* unused, f32* s, void* object) {
    f32 pts[4][3];
    build_corners(s, s + 20, pts);   // p = s+0x50

    fn_1_13A790(object, pts[0], pts[1], pts[2], pts[3]);
}
