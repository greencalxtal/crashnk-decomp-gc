//@ reference: igGamecubeMultiTextureExt_getMetaObject
// getMetaObject of a class, generated from the retail code shape.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s6}();
extern "C" igMetaObject* ${s8}();
extern "C" char ${s9}[];
extern "C" char ${s2}[];
extern "C" char ${s5}[];
extern "C" char ${s7}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 0x0, &${s3}, ${s4}, ${s6}, ${s8}, ${s9}, 0x98,
                (void*)${s2}, (void*)0, (void*)${s5}, (void*)0, (void*)${s7});
    IG_META_RETURN(v, out)
}
