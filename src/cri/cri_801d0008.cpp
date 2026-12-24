// cri unit .text 0x801D0008-0x801D0014: reads word +0x14 of the struct at self+0x1aec.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" int fn_801D0008(void* self) {
    return FI(FP(self, 0x1aec), 0x14);
}
