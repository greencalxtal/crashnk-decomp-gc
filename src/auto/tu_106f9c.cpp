// REL unit .text 0x106F9C..0x10700C (inside auto/tu_106f9c, 0x70 bytes).
// fn_1_106F9C: one-shot flag sweep over an owner object. The owner holds
// twelve slot pointers at +4..+0x30 and a mode word at +0x54. When the mode
// word shifted right by 1 equals 2 the function returns at once. Otherwise
// each non-null slot whose target pointer is non-null is cleared of bit 0x2
// in its flag word (+8), provided that flag word has bit 0x2 set, bit 0x4
// clear, and the target's +0x18 word has bit 0x8 clear.
//
// Offsets and bit tests are taken from the retail listing; names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

struct FlagSlot {
    unsigned char pad0[4];  // 0x00
    void* field04;          // 0x04 target object
    u32 field08;            // 0x08 flag word
};

struct FlagTarget {
    unsigned char pad0[0x18];  // 0x00
    u32 field18;               // 0x18 flag word
};

struct FlagOwner {
    u32 field00;               // 0x00
    FlagSlot* slots[12];       // 0x04..0x30
    unsigned char pad34[0x20]; // 0x34..0x53
    u32 field54;               // 0x54 mode word
};

extern "C" void fn_1_106F9C(FlagOwner* self) {
    if ((self->field54 >> 1) == 2) {
        return;
    }
    for (int i = 0; i < 12; i++) {
        FlagSlot* slot = self->slots[i];
        if (slot != 0) {
            FlagTarget* target = (FlagTarget*)slot->field04;
            if (target != 0) {
                if ((slot->field08 & 0x2) != 0) {
                    if ((slot->field08 & 0x4) == 0) {
                        if ((target->field18 & 0x8) == 0) {
                            slot->field08 = slot->field08 & ~0x2u;
                        }
                    }
                }
            }
        }
    }
}
