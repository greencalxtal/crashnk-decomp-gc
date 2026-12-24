// cri unit .text 0x801CFF74-0x801CFF9C: forwards to fn_801CD670 with the slot value at self+0x1ab4.
#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" int fn_801CD670(void* self, int slot, int a);

extern "C" void fn_801CFF74(void* self, int a) {
    fn_801CD670(self, FI(self, 0x1ab4), a);
}
