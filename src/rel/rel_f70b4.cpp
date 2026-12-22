// REL unit .text 0xF70B4..0xF70D4: HUD element reset (reached through a data
// table). Offsets are from the retail disassembly; names are placeholders.

extern "C" const float lbl_1_rodata_15B3C; // 0.0f
extern "C" const float lbl_1_rodata_15B70; // 0.3f

struct HudF70B4 {
    unsigned char pad0[0x6C];
    float unk6C;
    unsigned char pad70[0x28];
    float unk98;
    float unk9C;
};

extern "C" void fn_1_F70B4(HudF70B4* self) {
    self->unk6C = lbl_1_rodata_15B70;
    self->unk98 = lbl_1_rodata_15B3C;
    self->unk9C = lbl_1_rodata_15B3C;
}
