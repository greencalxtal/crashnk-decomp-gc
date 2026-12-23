// main_rel unit .text 0x2F0798-0x2F0904: out = a + s * b over n floats.

// The first two and the fifth integer arguments are never read by retail.
extern "C" void fn_1_2F0798(void*, int, float** a, float** b, int,
                            float** out, int n, float s) {
    for (int i = 0; i < n; i++) {
        (*out)[i] = (*a)[i] + s * (*b)[i];
    }
}
