// REL unit .text 0x27A6BC..0x27A72C: sift-down insert
// of *arg3 into the s32 heap at arg0 (count arg1),
// starting at index arg2: move the smaller child up
// while it is below the value, then store the value
// (reloaded from arg3) into the hole.

typedef signed int s32;

extern "C" void fn_1_27A6BC(s32* arg0, s32 arg1, s32 arg2,
                           s32* arg3) {
    s32* hole = &arg0[arg2];
    s32 val = *arg3;
    s32 idx = (arg2 + 1) * 2;
    s32* child;
    while (idx <= arg1) {
        child = &arg0[idx];
        if (idx == arg1 || arg0[idx - 1] < arg0[idx]) {
            idx -= 1;
            child -= 1;
        }
        s32 childVal = *child;
        if (!(childVal < val)) {
            break;
        }
        *hole = childVal;
        hole = child;
        idx = (idx + 1) * 2;
    }
    *hole = *arg3;
}
