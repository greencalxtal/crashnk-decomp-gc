//@ reference: fn_1_13566C
// forward a call with the two arguments swapped, no return value
extern "C" void ${s1}(void*, void*);
extern "C" void ${name}(void* a, void* b) {
    ${s1}(b, a);
}
