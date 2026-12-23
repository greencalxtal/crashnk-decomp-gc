//@ reference: fn_1_198624
// clearer of a global pointer: zeroes it, then forwards the argument to a hook
extern "C" void* ${s1};
extern "C" int ${s2}(void* p);
extern "C" int ${name}(void* p) {
    ${s1} = 0;
    return ${s2}(p);
}
