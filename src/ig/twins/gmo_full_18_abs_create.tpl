//@ reference: igBlendEquationExt_getMetaObject
// getMetaObject of a class: abstract flag set, instance size 0x18, create only.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s5}();
extern "C" igMetaObject* ${s6}();
extern "C" char ${s7}[];
extern "C" void* ${s2}();
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 1, &${s3}, ${s4}, ${s5}, ${s6}, ${s7}, 0x18,
                (void*)0, (void*)0, (void*)${s2}, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
