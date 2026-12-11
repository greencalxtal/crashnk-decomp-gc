// REL unit .text 0x39360..0x39374 (inside auto/tu_039238): element accessor,
// self + 0x30 + index * 0x18.

extern "C" {
char* fn_1_39360(char* self, int index) {
    return self + index * 0x18 + 0x30;
}
}
