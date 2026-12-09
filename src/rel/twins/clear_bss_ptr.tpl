//@ reference: fn_1_198624
// clearer of a global pointer: zeroes it and forwards the argument to a hook
// (the argument is what keeps r3 live, so the address is built in r4)
extern "C" void ${s1}(void* p);
extern "C" void* ${s2};
extern "C" void ${name}(void* p) {
    ${s2} = 0;
    ${s1}(p);
}
