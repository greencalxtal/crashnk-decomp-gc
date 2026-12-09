//@ reference: fn_80023820
// getMetaObject with a field description table, instance size 0x14
// (the IG_GMO_FIELDS shape of include/ig/ig_twins.h, with the meta init
// helper as a parameter: some classes call their own)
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
    fn_80057240(&v[0], 0, &${s3}, ${s4}, ${s5}, ${s6}, ${s8}, 0x14,
                (void*)${s2}, 0, 0, 0, ${s7});
    IG_META_RETURN(v, out)
}
