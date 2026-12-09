//@ reference: fn_1_1DAC08
// runs one side-effect call and returns the argument unchanged
extern "C" void ${s1}();
extern "C" s32 ${name}(s32 arg0) {
    ${s1}();
    return arg0;
}
