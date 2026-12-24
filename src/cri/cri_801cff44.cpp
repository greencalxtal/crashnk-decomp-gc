// cri unit .text 0x801CFF44-0x801CFF74: forwards to fn_801CD3C8 with the slot value at self+0x1ab4.
#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" int fn_801CD3C8(void* self, int slot, int a, int b);

extern "C" void fn_801CFF44(void* self, int a, int b) {
    fn_801CD3C8(self, FI(self, 0x1ab4), a, b);
}
