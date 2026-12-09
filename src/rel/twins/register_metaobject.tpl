//@ reference: fn_1_1989C0
// registers a meta object factory
extern "C" void ${s1}();
extern "C" void ${s2}(void* factory);
extern "C" void ${name}() {
    ${s2}((void*)${s1});
}
