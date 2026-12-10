//@ reference: fn_1_144C74
// calls ${s1} with the second and fourth arguments
extern "C" void ${s1}(void*, void*);
extern "C" void ${name}(void* a, void* b, void* c, void* d) {
    ${s1}(b, d);
}
