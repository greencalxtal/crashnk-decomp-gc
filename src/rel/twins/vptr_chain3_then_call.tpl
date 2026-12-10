//@ reference: fn_1_240904
typedef int s32;
typedef short s16;
// Sets the word at +0 to ${s1}, then ${s2} and ${s3} under the same null test,
// and when the count (a short) is positive calls ${s4} with the object, its
// word at +4 and flag 0x1A. Returns the object.
extern "C" char ${s1};
extern "C" char ${s2};
extern "C" char ${s3};
extern "C" void ${s4}(void* object, void* field, s32 flags);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        if (arg0 != 0) {
            *(void**)arg0 = &${s2};
            if (arg0 != 0) {
                *(void**)arg0 = &${s3};
            }
        }
        if ((s16)arg1 > 0) {
            ${s4}(arg0, *(void**)((char*)arg0 + 4), 0x1a);
        }
    }
    return arg0;
}
