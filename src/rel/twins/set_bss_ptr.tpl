//@ reference: fn_1_1985F0
// setter of a global pointer: runs a hook with the pointer, then stores it
extern "C" void ${s1}(void* p);
extern "C" void* ${s2};
extern "C" void ${name}(void* p) {
    ${s1}(p);
    ${s2} = p;
}
