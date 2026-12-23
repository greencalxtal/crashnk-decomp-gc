// DOL unit .text 0x80082268..0x800822F8: MSL sqrt (double). Retail uses frsqrte
// plus four Newton steps; the same sequence is written with __frsqrte.
// Non-positive input returns +0.0 for zero, __float_nan otherwise. The second
// zero test mirrors the retail compare order; its __float_huge arm is dead.
//
// EQUIVALENT. Newton steps are unrolled; the rest of the code shape matches.

#include "dolphin/types.h"

extern "C" {
extern float __float_nan;
extern float __float_huge;

double fn_80082268(double x) {
    if (x > 0.0) {
        double y = __frsqrte(x);
        y = (0.5 * y) * (3.0 - x * (y * y));
        y = (0.5 * y) * (3.0 - x * (y * y));
        y = (0.5 * y) * (3.0 - x * (y * y));
        y = (0.5 * y) * (3.0 - x * (y * y));
        return x * y;
    }
    if (x == 0.0) {
        return 0.0;
    }
    if (x == 0.0) {
        return __float_huge;
    }
    return __float_nan;
}
}
