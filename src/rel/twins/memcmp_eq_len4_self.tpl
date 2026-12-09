//@ reference: fn_1_1A64D4
extern "C" int ${s1}(const void*, const void*, unsigned long);
extern "C" bool ${name}(void* self, void* a, void* b) {
    (void)self;
    return ${s1}(a, b, 4) == 0;
}
