//@ reference: fn_1_1ADF28
typedef int s32;
// calls ${s2} for each index below the count returned by ${s1}, in reverse
extern "C" s32 ${s1}(s32);
extern "C" void ${s2}(s32 object, s32 index);
extern "C" void ${name}(s32 arg0) {
    for (s32 i = ${s1}(arg0) - 1; i >= 0; i--) {
        ${s2}(arg0, i);
    }
}
