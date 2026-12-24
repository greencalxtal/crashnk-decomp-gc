// cri unit .text 0x801CFFCC-0x801CFFF8: sets flag 1 on the slot at self+0x1ab4, returns 0.
#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" void fn_801CCED4(void* self, int slot, int v);

extern "C" int fn_801CFFCC(void* self) {
    fn_801CCED4(self, FI(self, 0x1ab4), 1);
    return 0;
}
