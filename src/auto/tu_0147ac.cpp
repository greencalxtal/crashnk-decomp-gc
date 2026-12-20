// REL unit .text 0x147AC..0x147EC (inside auto/tu_0147ac): looks a value up in
// a caller-provided table. When table[i] equals the object's index at +8, it
// returns the entry at self+0xC+index*4; otherwise 0 after the whole table.
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;

struct Self {
    u8 pad0[8];
    s32 index;     // 0x08
    s32 entries[1];  // 0x0C
};

extern "C" s32 fn_1_147AC(Self* self, const s32* table, s32 count) {
    for (s32 i = 0; i < count; i++) {
        if (self->index == table[i]) {
            return self->entries[self->index];
        }
    }
    return 0;
}
