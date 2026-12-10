//@ reference: fn_1_1FBAD4
// calls three functions in sequence, no arguments and no return value
extern "C" void ${s1}();
extern "C" void ${s2}();
extern "C" void ${s3}();
extern "C" void ${name}() {
    ${s1}();
    ${s2}();
    ${s3}();
}
