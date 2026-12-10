//@ reference: fn_1_42E68
// calls ${s2} on the pointer in ${s1} with the second, fourth and fifth
// arguments, and returns the low byte of the result
extern "C" char ${s1};
extern "C" int ${s2}(void* a, void* b, void* c, void* d);
extern "C" unsigned char ${name}(void* a, void* b, void* c, void* d, void* e) {
    return (unsigned char)${s2}(*(void**)&${s1}, b, d, e);
}
