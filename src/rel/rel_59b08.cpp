// REL unit .text 0x59B08..0x59B60: maps an event/state index (0..26) to a
// small mode number through the retail jump table jumptable_1_data_B728;
// out-of-range indexes return 0. EQUIVALENT, not matching
// (docs/EQUIVALENT.md): the table is written as a byte array instead of the
// retail jump table of code labels.

extern "C" int fn_1_59B08(unsigned int index) {
    static const unsigned char table[27] = {
        0, 0, 0, 0, 1, 1, 1, 3, 3, 3, 2, 2, 2, 1,
        0, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    };
    if (index > 0x1A)
        return 0;
    return table[index];
}
