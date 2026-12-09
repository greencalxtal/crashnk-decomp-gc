//@ reference: igContextExt_getMetaObject
// getMetaObject of a class: abstract flag set, instance size 0x14, no extra
// stack arguments and its own meta init guard.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s2};
extern "C" void ${s3}(igMetaObject**);
extern "C" igU32 ${s4}();
extern "C" igMetaObject* ${s5}();
extern "C" char ${s6}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 1, &${s2}, ${s3}, ${s4}, ${s5}, ${s6}, 0x14,
                (void*)0, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
