//@ reference: igLocationTable_getMetaObject
// getMetaObject of a class: instance size 0x20, explicit stack arguments
// (create, init, fields) and the shared meta init guard.
#include "ig/ig_twins.h"
extern "C" void ${s1}();
extern "C" igMetaObject* ${s3};
extern "C" void ${s4}(igMetaObject**);
extern "C" igU32 ${s6}();
extern "C" igMetaObject* ${s8}();
extern "C" char ${s9}[];
extern "C" void* ${s2}();
extern "C" void ${s5}();
extern "C" char ${s7}[];
extern "C" void ${name}(igMetaObject** out) {
    igMetaObject* v[2];
    ${s1}();
    fn_80057240(&v[0], 0, &${s3}, ${s4}, ${s6}, ${s8}, ${s9}, 0x20,
                (void*)${s2}, (void*)0, (void*)${s5}, (void*)0, (void*)${s7});
    IG_META_RETURN(v, out)
}
