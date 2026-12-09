//@ reference: igQueue_getMetaObject
// getMetaObject of a class: general shape with the abstract flag set, the
// instance size 0xC and its own meta init guard (s1).
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s5}();
extern "C" igMetaObject* ${s7}();
extern "C" char ${s8}[];
extern "C" void* ${s2}();
extern "C" char ${s6}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 1, &${s3}, ${s4}, ${s5}, ${s7}, ${s8}, 0xC,
                (void*)0, (void*)0, (void*)${s2}, (void*)0, (void*)${s6});
    IG_META_RETURN(v, out)
}
