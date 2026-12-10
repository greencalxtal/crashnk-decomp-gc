//@ reference: fn_1_241C5C
typedef int s32;
typedef short s16;
// The object is tested for null four times (kept as in retail). Its member at
// +8 goes to ${s1} when non-null; then, when the count (a short) is positive,
// ${s2} is called with the object, 0xC and 0xE. Returns the object.
extern "C" void ${s1}(void* object);
extern "C" void ${s2}(void* object, s32 a, s32 b);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    void* member = *(void**)((char*)arg0 + 8);
                    if (member != 0) {
                        ${s1}(member);
                    }
                }
            }
        }
        if ((s16)arg1 > 0) {
            ${s2}(arg0, 0xc, 0xe);
        }
    }
    return arg0;
}
