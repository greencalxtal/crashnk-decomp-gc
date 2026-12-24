// cri unit .text 0x801D1B58-0x801D1C8C: fills the frame info block of the current slot from a decoded picture.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" void fn_801D1B58(void* self, int* src, int** out) {
    char* dec = (char*)FP(self, 0x1b30);
    char* e = (char*)FP((char*)self + FI(self, 0x1b3c) * 0x74, 0x1160);
    *out = (int*)(e + 4);
    FI(e, 0) = 1;
    FP(dec, 0x70) = src;
    int* d = *out;
    d[0] = src[10];
    d[1] = src[11];
    d[2] = src[12];
    d[3] = src[13];
    d[4] = src[16];
    d[5] = src[2];
    d[6] = src[3];
    d[7] = FI(self, 0x38);
    d[8] = src[1];
    d[9] = src[4];
    d[10] = src[5];
    d[11] = src[6];
    d[12] = src[7];
    d[13] = src[8];
    d[14] = src[9];
    d[15] = src[23];
    d[16] = src[24];
    d[17] = src[25];
    d[18] = src[26];
    d[19] = src[27];
    d[20] = src[28];
    d[21] = src[29];
}
