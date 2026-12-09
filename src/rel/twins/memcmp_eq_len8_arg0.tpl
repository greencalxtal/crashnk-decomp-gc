//@ reference: fn_1_1ADEF0
typedef int s32;
extern "C" int ${s1}(const void*, const void*, unsigned long);
extern "C" bool ${name}(s32 arg0, s32 arg1, s32 arg2) {
    (void)arg0;
    return ${s1}((void*)arg1, (void*)arg2, 8) == 0;
}
