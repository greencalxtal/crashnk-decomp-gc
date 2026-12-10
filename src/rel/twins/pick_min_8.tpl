//@ reference: fn_1_67130
// scans 8 entries of a global table and keeps the one whose value from the
// second call is the smallest (5 more copies).
#include "rel/twins.h"

struct ${name}_item;

extern "C" void* ${s1};
extern "C" ${name}_item* ${s2}(void*, int);
extern "C" int ${s3}(${name}_item*);

extern "C" ${name}_item* ${name}() {
    void* obj = ${s1};
    int bestVal = 9;
    ${name}_item* best = 0;
    for (int i = 0; i < 8; i++) {
        ${name}_item* x = ${s2}(obj, i);
        if (x) {
            if (bestVal > ${s3}(x)) {
                int v = ${s3}(x);
                best = x;
                bestVal = v;
            }
        }
    }
    return best;
}
