// REL unit .text 0x1D7844..0x1D7AA8 (inside auto/tu_1d73fc): builds a
// 0x10-byte vertex array from the source mesh, submits it through the
// collision builder, retries with a rounded box when the first test fails and
// records the attempt kind in *arg1. Returns the test result.

struct Src {
    char _00[0x08];
    int count;       // 0x08
    char _0C[0x04];
    float* verts;    // 0x10
};

struct List {
    char _00[0x08];
    int _08;
    int count;       // 0x0C
    float* data;     // 0x10
};

extern "C" {
void* fn_8004B15C(int size, int align);
void fn_8004B2E0(void* p);
void fn_1_1DA8F8(List* list, int count);
void fn_1_1DA4C4(List* list, void* dst, int n, void* src, float a, float b);
void fn_1_1DAA48(List* list, int arg);
int fn_1_23623C();
void fn_1_236124();
unsigned fn_1_2BAF4C(void* verts, int count, int n, void* table, float tol);
unsigned fn_1_2BAC74(List* list, void* a = 0, void* b = 0, float f = 0.0f);

extern float lbl_1_rodata_172C0;
extern float lbl_1_rodata_172C8;
extern float lbl_1_rodata_172CC;

unsigned fn_1_1D7844(Src** arg0, int* arg1) {
    Src* src = *arg0;
    float* verts = (float*)fn_8004B15C(src->count * 0x10, 0x10);
    List list;
    list._08 = 0;
    list.count = 0;
    list.data = 0;
    fn_1_1DA8F8(&list, src->count);
    float one = lbl_1_rodata_172C0;
    for (int i = 0; i < src->count; i++) {
        float* s = (float*)((char*)src->verts + i * 0x0C);
        float* d = (float*)((char*)verts + i * 0x10);
        float f0 = s[0];
        float f1 = s[2];
        float f2 = s[1];
        d[0] = f0;
        d[1] = f1;
        d[2] = f2;
        d[3] = one;
        fn_1_1DA4C4(&list, (char*)list.data + list.count * 0x10, 1, d, f1, f2);
    }
    if (fn_1_23623C() == 0)
        fn_1_236124();
    unsigned result = fn_1_2BAF4C(verts, src->count, 1, &lbl_1_rodata_172C8, lbl_1_rodata_172C8);
    if (arg1 != 0)
        *arg1 = 0;
    if (result == 0) {
        result = fn_1_2BAC74(&list);
        if (arg1 != 0)
            *arg1 = 1;
    }
    if (result == 0) {
        float d = lbl_1_rodata_172CC;
        float* p = list.data;
        p[0x00] += d;
        p[0x01] += d;
        p[0x02] += d;
        p[0x04] += d;
        p[0x05] -= d;
        p[0x06] -= d;
        p[0x08] -= d;
        p[0x09] -= d;
        p[0x0A] -= d;
        p[0x0C] -= d;
        p[0x0D] += d;
        p[0x0E] += d;
        result = fn_1_2BAC74(&list, p, p, 0.5f);
        if (arg1 != 0)
            *arg1 = 2;
    }
    fn_8004B2E0(verts);
    fn_1_1DAA48(&list, 0);
    return result;
}
}
