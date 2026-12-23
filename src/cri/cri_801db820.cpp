// cri unit .text 0x801DB820-0x801DB8A0: this->acc64 (+0x128) += (this->a64 (+0x130) * arg64) / div64,
// arg = 4 words (arg64 = w0:w1, div64 = w2:w3). Low 64 bits of the product, as retail.

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" long long __div2i(long long a, long long b);

extern "C" {

void fn_801DB820(void* self, const void* arg) {
    const unsigned int* a = (const unsigned int*)arg;
    if (CRI_AT(int, self, 0x0C) != 0) return;
    unsigned long long x = CRI_AT(unsigned long long, self, 0x130);
    unsigned long long y = ((unsigned long long)a[0] << 32) | a[1];
    unsigned long long d = ((unsigned long long)a[2] << 32) | a[3];
    long long q = __div2i((long long)(x * y), (long long)d);
    CRI_AT(long long, self, 0x128) += q;
}

}
