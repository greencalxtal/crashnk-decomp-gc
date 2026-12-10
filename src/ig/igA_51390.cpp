// Engine unit .text 0x80051390..0x800513B8: string comparison of two
// pointer-to-string entries (array sort callback).
extern "C" int strcmp(const char* a, const char* b);

extern "C" int fn_80051390(const char** a, const char** b) {
    const char* s = *a;
    return strcmp(s, *b);
}
