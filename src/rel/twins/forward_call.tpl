//@ reference: fn_1_1D5EE4
// thunk: calls one function. Retail writes no argument register, so the
// callee's arguments and return value pass through.
#ifdef PORT
// ARM passes the fifth argument onwards on the stack, so it must be copied:
// twelve words cover every callee. The doubles keep the float registers.
#define WORDS(w) w(0), w(1), w(2), w(3), w(4), w(5), w(6), w(7), w(8), w(9), w(10), w(11)
#define TYPE(n) void*
#define PARAM(n) void* a##n
#define ARG(n) a##n
// own C++ name: ${s1} may be a libc function the host already declares
extern "C" int ${name}_to(WORDS(TYPE), double, double, double, double, double, double, double, double) __asm__("${s1}");
extern "C" int ${name}(WORDS(PARAM), double f1, double f2, double f3, double f4, double f5, double f6, double f7, double f8) {
    return ${name}_to(WORDS(ARG), f1, f2, f3, f4, f5, f6, f7, f8);
}
#undef WORDS
#undef TYPE
#undef PARAM
#undef ARG
#else
extern "C" int ${s1}(void*, void*, void*, void*, void*, double, double, double, double, double, double, double, double);
extern "C" int ${name}(void* a0, void* a1, void* a2, void* a3, void* a4, double f1, double f2, double f3, double f4, double f5, double f6, double f7, double f8) {
    return ${s1}(a0, a1, a2, a3, a4, f1, f2, f3, f4, f5, f6, f7, f8);
}
#endif
