//@ reference: fn_1_198624
// clearer of a global pointer: zeroes it, then forwards the argument to a hook
extern "C" void* ${s1};
extern "C" void ${s2}(void* p);
extern "C" void ${name}(void* p) {
    ${s1} = 0;
    ${s2}(p);
}
