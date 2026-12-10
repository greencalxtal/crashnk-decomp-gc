// Engine unit .text 0x8006A7E4..0x8006A894: two string parsers with sscanf
// (fn_8006A7E4, fn_8006A83C). Each takes the string from the object (or the
// empty-string default), scans it with a format string and reports whether
// exactly one conversion succeeded (the retail test is the leading-zero
// count of 1 - result, not a bool comparison).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern char* lbl_801FC674;
extern char lbl_801FC678[];
extern char lbl_801FC680[];
int sscanf(const char*, const char*, ...);
int __cntlzw(unsigned int value);
}

extern "C" int fn_8006A7E4(void* self, char* out) {
    char* text = *(char**)((char*)self + 8);
    if (!text)
        text = lbl_801FC674;
    return (unsigned int)__cntlzw(1 - sscanf(text, lbl_801FC678, out)) >> 5;
}

extern "C" int fn_8006A83C(void* self, char* out) {
    char* text = *(char**)((char*)self + 8);
    if (!text)
        text = lbl_801FC674;
    return (unsigned int)__cntlzw(1 - sscanf(text, lbl_801FC680, out)) >> 5;
}
