//@ reference: fn_1_A8F8
typedef int s32;
typedef short s16;
// When the object is non-null, sets its word at +4 to ${s1} (then ${s2} under
// the same null test), and frees it through ${s3} when the count is positive.
extern "C" char ${s1};
extern "C" char ${s2};
extern "C" void ${s3}(void* object);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &${s1};
        if (arg0 != 0) {
            *(void**)((char*)arg0 + 4) = &${s2};
        }
        if ((s16)arg1 > 0) {
            ${s3}(arg0);
        }
    }
    return arg0;
}
