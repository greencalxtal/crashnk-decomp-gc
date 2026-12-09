//@ reference: fn_8002CABC
// getMetaObject of a class: instance size 0x34, create and a trailing fields
// table, shared init guard.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s5}();
extern "C" igMetaObject* ${s6}();
extern "C" char ${s8}[];
extern "C" void* ${s2}();
extern "C" char ${s7}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 0, &${s3}, ${s4}, ${s5}, ${s6}, ${s8}, 0x34,
                (void*)${s2}, (void*)0, (void*)0, (void*)0, (void*)${s7});
    IG_META_RETURN(v, out)
}
