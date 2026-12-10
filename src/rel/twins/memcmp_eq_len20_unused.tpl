//@ reference: fn_1_1A0628
extern "C" int ${s1}(const void*, const void*, unsigned long);
extern "C" bool ${name}(void* unused, void* a, void* b) {
    (void)unused;
    return ${s1}(a, b, 0x14) == 0;
}
