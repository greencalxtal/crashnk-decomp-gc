//@ reference: fn_80087D10
// getMetaObject of a class, generated from the retail code shape.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s5}();
extern "C" igMetaObject* ${s10}();
extern "C" char ${s9}[];
extern "C" char ${s2}[];
extern "C" char ${s6}[];
extern "C" char ${s7}[];
extern "C" char ${s8}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 0x0, &${s3}, ${s4}, ${s5}, ${s10}, ${s9}, 0x14,
                (void*)${s2}, (void*)0, (void*)${s6}, (void*)${s7}, (void*)${s8});
    IG_META_RETURN(v, out)
}
