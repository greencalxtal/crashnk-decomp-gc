//@ reference: fn_1_22B080
// calls eight functions in order
extern "C" void ${s1}();
extern "C" void ${s2}();
extern "C" void ${s3}();
extern "C" void ${s4}();
extern "C" void ${s5}();
extern "C" void ${s6}();
extern "C" void ${s7}();
extern "C" void ${s8}();
extern "C" void ${name}() {
    ${s1}();
    ${s2}();
    ${s3}();
    ${s4}();
    ${s5}();
    ${s6}();
    ${s7}();
    ${s8}();
}
