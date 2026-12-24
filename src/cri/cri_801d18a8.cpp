// cri unit .text 0x801D18A8-0x801D1934: registers a user stream and its callback for stream id 0xBC..0xFF.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
}

extern "C" int fn_801D18A8(void* self, int id, void* sj, void* cb, void* arg) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xFF000171);
    if (id < 0xBC || id > 0xFF) return 0;
    char* st = (char*)FP(self, 0x1aec);
    FP(st, 0x144) = cb;
    FP(st, 0x148) = arg;
    FP(st + id * 4, -0x2bc) = sj;
    return 0;
}
