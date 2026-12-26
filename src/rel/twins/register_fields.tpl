//@ reference: fn_1_1D5654
// re-registers the class (first function), then calls the registry with the
// class's meta pointer and its argument
extern "C" void ${s1}();
extern void* ${s2};
extern "C" void* ${s3}(void* meta, int arg);
extern "C" void* ${name}(int arg) {
    ${s1}();
    return ${s3}(${s2}, arg);
}
