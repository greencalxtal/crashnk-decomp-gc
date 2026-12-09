//@ reference: fn_1_23FC38
typedef int s32;
typedef short s16;
// Sets the word at +0 to ${s1}, runs ${s2} (flag 0), then when the count (a
// short) is positive calls ${s3} with the object, its word at +4 and flag 0x1A.
// Returns the object.
extern "C" char ${s1};
extern "C" void ${s2}(void* object, s32 flags);
extern "C" void ${s3}(void* object, void* field, s32 flags);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        ${s2}(arg0, 0);
        if ((s16)arg1 > 0) {
            ${s3}(arg0, *(void**)((char*)arg0 + 4), 0x1a);
        }
    }
    return arg0;
}
