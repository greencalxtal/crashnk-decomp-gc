//@ reference: igCallStackTracer_getMetaObject
// getMetaObject of a class: build the meta object through fn_80057240 and
// return a counted reference to it. Same shape as IG_GMO_INIT/IG_GMO_FULL but
// every symbol is a placeholder, so copies that call their own meta init
// helper are covered too.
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
    fn_80057240(&v[0], 0, &${s3}, ${s4}, ${s6}, ${s7}, ${s8}, 0x14,
                (void*)${s2}, 0, (void*)${s5}, 0, 0);
    IG_META_RETURN(v, out)
}
