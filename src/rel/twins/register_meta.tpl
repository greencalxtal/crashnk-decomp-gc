//@ reference: fn_1_1D4CF8
// hands a class's getMetaObject function to the meta registry (fn_80057158)
extern "C" void ${s1}(void* out);
extern "C" void ${s2}(void (*getMeta)(void*));
extern "C" void ${name}() {
    ${s2}(${s1});
}
