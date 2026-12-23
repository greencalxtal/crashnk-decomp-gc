//@ reference: fn_1_A0E40
typedef int s32;
// calls ${s1} on the object, sets its word at +4 to ${s2}, returns the object
extern "C" void ${s1}(void* object, void*, void*, void*, void*);
extern "C" char ${s2};
extern "C" void* ${name}(void* arg0, void* a1, void* a2, void* a3, void* a4) {
    ${s1}(arg0, a1, a2, a3, a4);
    *(void**)((char*)arg0 + 4) = &${s2};
    return arg0;
}
