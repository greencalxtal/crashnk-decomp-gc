// cri unit .text 0x801DA69C-0x801DA790
// Copies the 15-slot callback table at src into dst, then calls each slot
// (the record's first word is the function, called with four zeros) until one returns nonzero.

extern "C" {

typedef int (*CriSlotFn)(int, int, int, int);

int fn_801DA69C(void* dst, void* src) {
    void** d = (void**)dst;
    void** s = (void**)src;
    d[0] = s[0];   d[1] = s[1];   d[2] = s[2];   d[3] = s[3];   d[4] = s[4];
    d[5] = s[5];   d[6] = s[6];   d[7] = s[7];   d[8] = s[8];   d[9] = s[9];
    d[10] = s[10]; d[11] = s[11]; d[12] = s[12]; d[13] = s[13]; d[14] = s[14];

    int r = 0;
    for (int i = 0; i < 15; i++) {
        void* obj = s[i];
        if (obj == 0) break;
        r = (*(CriSlotFn*)obj)(0, 0, 0, 0);
        if (r != 0) break;
    }
    return r;
}

}
