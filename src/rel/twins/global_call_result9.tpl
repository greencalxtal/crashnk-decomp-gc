//@ reference: fn_1_758EC
typedef int s32;
// passes a global, the result of ${s2} on the argument, the argument and six
// zeros to ${s3}
extern "C" void* ${s1};
extern "C" void* ${s2}(void* object);
extern "C" void ${s3}(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void ${name}(void* arg0) {
    void* global = ${s1};
    void* result = ${s2}(arg0);
    ${s3}(global, result, arg0, 0, 0, 0, 0, 0, 0);
}
