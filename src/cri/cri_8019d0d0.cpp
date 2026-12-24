// cri unit .text 0x8019D0D0-0x8019D3A8: one step of the stream table copier.
// State at +0x4: 1 = copy the table, 2 = notify through the callback at +0x80, then 3.
// The copy interleaves two u16 columns when the byte at +0xE is 2, else copies one column.

extern "C" {
int fn_801A5348(unsigned int);

void fn_8019D0D0(void* arg0) {
    char* o = (char*)arg0;
    unsigned short* src = *(unsigned short**)(o + 0x48);
    if (*(int*)(o + 0x4) == 1 && fn_801A5348(*(unsigned int*)(o + 0x8)) == 0) {
        ((void (*)(void*, int*, int*, int*))*(void**)(o + 0x78))(*(void**)(o + 0x7C), (int*)(o + 0x68),
                                                                  (int*)(o + 0x6C), (int*)(o + 0x70));
        int a = *(int*)(o + 0x68);
        int n = *(int*)(o + 0x60) - a;
        if (n > *(int*)(o + 0x6C)) {
            n = *(int*)(o + 0x6C);
        }
        if (n > *(int*)(o + 0x4C)) {
            n = *(int*)(o + 0x4C);
        }
        char* base = *(char**)(o + 0x5C);
        unsigned short* dst1 = (unsigned short*)(base + a * 2);
        int k;
        if ((signed char)o[0xE] == 2) {
            unsigned short* dst2 = (unsigned short*)(base + 2 * (*(int*)(o + 0x64) + a));
            for (k = 0; k < n; k++) {
                dst1[k] = src[2 * k];
                dst2[k] = src[2 * k + 1];
            }
        } else {
            for (k = 0; k < n; k++) {
                dst1[k] = src[k];
            }
        }
        *(int*)(o + 0x90) = n;
        *(int*)(o + 0x94) = (signed char)o[0xE] * (n * 2);
        *(int*)(o + 0x4) = 2;
    }
    if (*(int*)(o + 0x4) == 2) {
        ((void (*)(void*, int, int))*(void**)(o + 0x80))(*(void**)(o + 0x84), *(int*)(o + 0x94), *(int*)(o + 0x90));
        *(int*)(o + 0x4) = 3;
    }
}
}
