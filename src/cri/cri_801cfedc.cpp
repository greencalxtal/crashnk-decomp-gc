// cri unit .text 0x801CFEDC-0x801CFEEC: compares a request code against 0x29D8.

extern "C" int fn_801CFEDC(void* self, int code) {
    (void)self;
    return code == 0x29D8;
}
