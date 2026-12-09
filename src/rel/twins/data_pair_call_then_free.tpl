//@ reference: fn_1_C4B74
typedef int s32;
typedef short s16;
// Sets the word at +4 to ${s1}; under the same null test sets it to ${s2} and
// calls ${s3} (flag 0); frees the object through ${s4} when the count (a short)
// is positive. Returns the object.
extern "C" char ${s1};
extern "C" char ${s2};
extern "C" void ${s3}(void* object, s32 flags);
extern "C" void ${s4}(void* object);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &${s1};
        if (arg0 != 0) {
            *(void**)((char*)arg0 + 4) = &${s2};
            ${s3}(arg0, 0);
        }
        if ((s16)arg1 > 0) {
            ${s4}(arg0);
        }
    }
    return arg0;
}
