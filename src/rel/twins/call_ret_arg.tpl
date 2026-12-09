//@ reference: fn_1_1DAC08
// runs one side-effect call and returns the argument unchanged
extern "C" void ${s1}();
extern "C" int ${name}(int arg0) {
    ${s1}();
    return arg0;
}
