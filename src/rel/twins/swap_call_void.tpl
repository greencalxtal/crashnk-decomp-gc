//@ reference: fn_1_13566C
// forward a call with the two arguments swapped, no return value
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* a, void* b) {
    return ${s1}(b, a);
}
