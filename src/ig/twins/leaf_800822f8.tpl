//@ reference: fn_800822F8
#include "main/twins.h"
extern "C" double ${s1}(double, double);
extern "C" float ${name}(double a, double b) {
    return ${s1}(a, b);
}
