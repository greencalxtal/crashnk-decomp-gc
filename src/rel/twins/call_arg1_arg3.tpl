//@ reference: fn_1_144C74
// calls ${s1} with the second and fourth arguments
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* a, void* b, void* c, void* d) {
    return ${s1}(b, d);
}
