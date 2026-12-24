// REL unit .text 0x27E34..0x27E48 (cold): fn_1_27E34, the event-name table
// lookup. It returns entry idx of the 0xF-entry string pointer table at
// lbl_1_data_3544 (the last entry is NULL).
//
// EQUIVALENT (docs/EQUIVALENT.md): the table read is the same single lwzx;
// the function is the same five instructions as retail.

typedef signed int s32;

extern "C" char* lbl_1_data_3544[];

extern "C" char* fn_1_27E34(s32 idx) {
    return lbl_1_data_3544[idx];
}
