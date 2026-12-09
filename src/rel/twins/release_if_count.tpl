//@ reference: fn_1_9474
typedef int s32;
typedef short s16;
// Calls ${s1} on the object when it is non-null and the count (a short) is
// positive; returns the object.
extern "C" void ${s1}(void* object, s32 count);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0 && (s16)arg1 > 0) {
        ${s1}(arg0, arg1);
    }
    return arg0;
}
