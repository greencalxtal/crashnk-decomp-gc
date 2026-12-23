// REL unit .text 0xE3C4..0xE414 (auto unit tu_00e3c4).
//
//   fn_1_E3C4: swap the two cursor words self+0xC and self+0x10, then pass
//              them on: F31C(self+8, new self+0x10) and EEF4(self+4, new self+0xC).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
void fn_1_F31C(void* object, void* owner);
void fn_1_EEF4(void* object, void* owner);
}

extern "C" void fn_1_E3C4(void* self) {
    void* old_c = RDP(self, 0xc);
    void* old_10 = RDP(self, 0x10);
    RDP(self, 0xc) = old_10;
    RDP(self, 0x10) = old_c;
    fn_1_F31C(RDP(self, 8), RDP(self, 0x10));
    fn_1_EEF4(RDP(self, 4), RDP(self, 0xc));
}
