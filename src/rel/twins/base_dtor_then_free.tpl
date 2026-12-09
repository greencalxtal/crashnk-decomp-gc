//@ reference: fn_1_25924
typedef int s32;
typedef short s16;
// Sets the vtable word at +4 to ${s1}, runs ${s2} (flags 0), then frees the
// object through ${s3} when the count (a short) is positive. Returns the object.
extern "C" char ${s1};
extern "C" void ${s2}(void* object, s32 flags);
extern "C" void ${s3}(void* object);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &${s1};
        ${s2}(arg0, 0);
        if ((s16)arg1 > 0) {
            ${s3}(arg0);
        }
    }
    return arg0;
}
