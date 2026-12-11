// REL unit .text 0x59CFC..0x59D58 (part of tu_05950c).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): id-to-string mapping into
// the REL .data at lbl_1_data_B318: 0 and every out-of-range id use +0x47C,
// 1 +0x4A0, 2 +0x4DC, 3 +0x4E4 and 4 +0x5D0 (from the retail compare tree).

typedef unsigned int u32;

extern "C" char lbl_1_data_B318[];

extern "C" char* fn_1_59CFC(int id) {
    switch (id) {
    case 1:
        return lbl_1_data_B318 + 0x4A0;
    case 2:
        return lbl_1_data_B318 + 0x4DC;
    case 3:
        return lbl_1_data_B318 + 0x4E4;
    case 4:
        return lbl_1_data_B318 + 0x5D0;
    default:
        return lbl_1_data_B318 + 0x47C;
    }
}
