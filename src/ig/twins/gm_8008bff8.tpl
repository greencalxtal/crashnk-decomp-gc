//@ reference: igCustomStateCollectionAttr_getMetaObject
// getMetaObject of a class, generated from the retail code shape.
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
    fn_80057240(&v[0], 0x1, &${s2}, ${s3}, ${s4}, ${s5}, ${s6}, 0xc,
                (void*)0, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
