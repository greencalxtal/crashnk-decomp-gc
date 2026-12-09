//@ reference: fn_1_1D4EB8
// returns a pointer-sized global (class meta pointer, singleton slot, ...)
extern "C" void* ${s1};
extern "C" void* ${name}() {
    return ${s1};
}
