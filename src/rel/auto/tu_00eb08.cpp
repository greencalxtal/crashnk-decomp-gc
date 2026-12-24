// main_rel unit .text 0xEB08-0xEB38
// Rewind the big track buffer (rel_e768.cpp): cursor back to its base.

#define RD32(p, off) (*(unsigned long*)((char*)(p) + (off)))

extern "C" void* lbl_1_bss_84C0;

extern "C" void fn_1_EB08(void* self) {
    RD32(self, 0x11960) = RD32(self, 0x1195c);
    RD32(self, 0x11950) = 0xFFFFFFFF;
    RD32(self, 0x11954) = RD32(*(void**)((char*)lbl_1_bss_84C0 + 0x10), 0xc);
}
