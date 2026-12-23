//@ reference: fn_1_1D5EE4
// thunk: calls one function. Retail writes no argument register, so the
// callee's arguments and return value pass through.
extern "C" int ${s1}(void*, void*, void*, void*, void*, double, double, double, double, double, double, double, double);
extern "C" int ${name}(void* a0, void* a1, void* a2, void* a3, void* a4, double f1, double f2, double f3, double f4, double f5, double f6, double f7, double f8) {
    return ${s1}(a0, a1, a2, a3, a4, f1, f2, f3, f4, f5, f6, f7, f8);
}
