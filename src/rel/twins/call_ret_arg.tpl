//@ reference: fn_1_1DAC08
// runs one side-effect call and returns the argument unchanged
extern "C" void ${s1}(int, void*, void*, void*);
extern "C" int ${name}(int arg0, void* a1, void* a2, void* a3) {
    ${s1}(arg0, a1, a2, a3);
    return arg0;
}
