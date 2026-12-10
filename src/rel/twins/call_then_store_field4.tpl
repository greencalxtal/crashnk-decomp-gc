//@ reference: fn_1_A0E40
typedef int s32;
// calls ${s1} on the object, sets its word at +4 to ${s2}, returns the object
extern "C" void ${s1}(void* object);
extern "C" char ${s2};
extern "C" void* ${name}(void* arg0) {
    ${s1}(arg0);
    *(void**)((char*)arg0 + 4) = &${s2};
    return arg0;
}
