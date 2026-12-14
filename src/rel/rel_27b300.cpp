// REL unit .text 0x27B300..0x27B324: return
// *(arg0+0x14) plus a fixed offset (0xF8, 0xEC, 0xC8).

extern "C" {
char* fn_1_27B300(char* arg0);
char* fn_1_27B30C(char* arg0);
char* fn_1_27B318(char* arg0);
}

extern "C" char* fn_1_27B300(char* arg0) {
    return *(char**)(arg0 + 0x14) + 0xF8;
}

extern "C" char* fn_1_27B30C(char* arg0) {
    return *(char**)(arg0 + 0x14) + 0xEC;
}

extern "C" char* fn_1_27B318(char* arg0) {
    return *(char**)(arg0 + 0x14) + 0xC8;
}
