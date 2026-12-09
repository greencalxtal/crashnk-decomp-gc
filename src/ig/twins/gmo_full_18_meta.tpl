//@ reference: igBlendMatricesAttr_getMetaObject
// getMetaObject of a class: instance size 0x18, its own meta init guard and
// explicit stack arguments (create, init).
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s6}();
extern "C" igMetaObject* ${s7}();
extern "C" char ${s8}[];
extern "C" void* ${s2}();
extern "C" void ${s5}();
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 0, &${s3}, ${s4}, ${s6}, ${s7}, ${s8}, 0x18,
                (void*)${s2}, (void*)0, (void*)${s5}, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
