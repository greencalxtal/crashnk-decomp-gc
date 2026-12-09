//@ reference: fn_1_1AB294
// smart pointer copy: stores the source pointer and bumps its reference count
#include "rel/twins.h"
extern "C" TwinRefObj*& ${name}(TwinRefObj** dst, TwinRefObj** src) {
    *dst = *src;
    if (*dst != 0) {
        (*dst)->refs++;
    }
    return *dst;
}
