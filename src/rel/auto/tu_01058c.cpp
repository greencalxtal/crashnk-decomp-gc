// main_rel unit .text 0x1058C-0x10598
// Meta object "registered" bit.

extern "C" unsigned char fn_1_1058C(const char* meta) {
    return (*(const unsigned long*)(meta + 0x24) >> 2) & 1;
}
