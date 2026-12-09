//@ reference: fn_1_1988AC
// registers a component with the GUI aspect singleton
extern "C" void ${s1}();
extern "C" void* ${s2};
extern "C" void ${s3}(void* a, void* b);
extern "C" void ${name}(void* p) {
    ${s1}();
    ${s3}(${s2}, p);
}
