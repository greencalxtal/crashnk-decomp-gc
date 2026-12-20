// REL unit .text 0x24688..0x246CC (inside auto/tu_024688): one function,
// fn_1_24688, that resets a small input-state object: two byte flags, three
// zeroed words, two floats (0.0 and 9999.0 from the shared .rodata constants
// lbl_1_rodata_140B8 / lbl_1_rodata_140D8), a word 12 at +0x18 and the zero
// float again at +0x9C.
//
// The retail body loads the zero float once (f1) and reuses it for +0x10
// and +0x9C. The constants are the shared auto rodata unit's symbols, so the
// unit references them as externs instead of pooling its own copies.
//
// Names are local placeholders: only offsets and stored values are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" float lbl_1_rodata_140B8;
extern "C" float lbl_1_rodata_140D8;

struct InputState24688 {
    u8 flag00;                // 0x00
    u8 flag01;                // 0x01
    unsigned char pad02[2];   // 0x02
    int field04;              // 0x04
    int field08;              // 0x08
    int field0C;              // 0x0C
    float field10;            // 0x10
    float field14;            // 0x14
    int field18;              // 0x18
    unsigned char pad1C[0x80]; // 0x1C
    float field9C;            // 0x9C
};

extern "C" void fn_1_24688(InputState24688* self) {
    self->flag00 = 0;
    float zero = lbl_1_rodata_140B8;
    self->flag01 = 0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = zero;
    self->field14 = lbl_1_rodata_140D8;
    self->field18 = 0xC;
    self->field9C = zero;
}
