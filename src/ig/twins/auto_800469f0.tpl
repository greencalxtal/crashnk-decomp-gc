//@ reference: igLibraryLoader_getMetaObject
// getMetaObject of a class: build the meta object through fn_80057240 and
// return a counted reference. IG_GMO_FULL shape with ABS 1 and instance size
// 0x8, every symbol a placeholder (the group had no solved member).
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
    fn_80057240(&v[0], 1, &${s2}, ${s3}, ${s4}, ${s5}, ${s6}, 0x8,
                0, 0, 0, 0, 0);
    IG_META_RETURN(v, out)
}
