/* Synthetic discriminator: constructs whose codegen may differ between
 * CodeWarrior GC versions (switch, FP, division, struct copies). */

typedef struct {
    int a, b, c, d;
} S;

int sw_dense(int x) {
    switch (x) {
    case 0: return 10;
    case 1: return 21;
    case 2: return 32;
    case 3: return 43;
    case 4: return 54;
    case 5: return 65;
    case 6: return 76;
    case 7: return 87;
    default: return -1;
    }
}

int sw_sparse(int x) {
    switch (x) {
    case 3: return 1;
    case 40: return 2;
    case 100: return 3;
    case 1234: return 4;
    default: return 0;
    }
}

float fp_mix(float a, float b, float c) {
    return a * b + c / (a - b) - (float)(int)(a * 3.0f);
}

double dbl_mix(double a, double b) {
    return a * b / (a + b) + 1.5;
}

int idiv(int a, int b) {
    return a / b + a % b;
}

unsigned shift_mix(unsigned a, int s) {
    return (a << s) | (a >> (32 - s)) ^ (a >> 3);
}

S struct_copy(S a, S b) {
    S r = a;
    r.a += b.a;
    r.b ^= b.b;
    r.c *= b.c;
    r.d -= b.d;
    return r;
}
