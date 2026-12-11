// REL unit .text 0xC1530..0xC1584 (inside auto/tu_0c0804): forwards the
// embedded handle's value from fn_1_5744C to fn_1_C1010.

extern "C" {
int fn_1_5744C(int);
int fn_1_C1010(char*, int, int, int);

int fn_1_C1530(char* self, int a, int b) {
    return fn_1_C1010(self, a, fn_1_5744C(*(int*)(self + 4)), b);
}
}
