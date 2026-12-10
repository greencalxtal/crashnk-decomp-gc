//@ reference: fn_1_1E5598
// calls four functions in sequence, no arguments and no return value
extern "C" void ${s1}();
extern "C" void ${s2}();
extern "C" void ${s3}();
extern "C" void ${s4}();
extern "C" void ${name}() {
    ${s1}();
    ${s2}();
    ${s3}();
    ${s4}();
}
