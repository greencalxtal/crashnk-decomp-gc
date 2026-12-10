// REL unit .text 0x23C6C..0x23CF4 (auto/tu_023c6c).
// Four 0x20-byte pool entries at lbl_1_bss_7B90: one pass clears the word at
// +4 of each, another (after fn_801966B8) numbers the word at +8. Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_023c6c.s; names are local
// placeholders, only the offsets are verified from retail.
extern "C" {
extern char lbl_1_bss_7B90[];

void fn_801966B8(void* self);

struct Entry {
    char pad0[4];  // 0x0
    int field4;    // 0x4
    int field8;    // 0x8
    char padC[0x14];
};

void fn_1_23C6C(void) {
    Entry* entries = (Entry*)lbl_1_bss_7B90;
    for (int i = 0; i < 4; i++) {
        entries[i].field4 = 0;
    }
}

void* fn_1_23C98(void* self) {
    fn_801966B8(self);
    Entry* entries = (Entry*)lbl_1_bss_7B90;
    for (int i = 0; i < 4; i++) {
        entries[i].field8 = i;
    }
    return self;
}
}
