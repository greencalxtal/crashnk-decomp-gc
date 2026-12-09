//@ reference: fn_8009A17C
// Class field registration: count the fields, register one by name,
// then register the name/slot/offset tables.
#include "ig/ig_twins.h"
struct Desc_8009A17C {
    char _pad0[24];
    char _f0[4];  // 0x18
    char _pad1[16];
    char _f1[4];  // 0x2C
    char _f2[4];  // 0x30
    char _f3[4];  // 0x34
};
struct Field_8009A17C { char _00[0x34]; igU8 _34; char _35[3]; void* _38; };
extern "C" igMetaObject* ${s1};
extern "C" char ${s2}[];
extern "C" igS32 ${s3}(igMetaObject*);
extern "C" void ${s4}(igMetaObject*, void*, igS32);
extern "C" Field_8009A17C* ${s5}(igMetaObject*, igS32);
extern "C" void* ${s6};
extern "C" void* ${s8}(void*);
extern "C" void ${s9}(igMetaObject*, void*, void*, void*, igS32);
extern "C" void ${name}() {
    igMetaObject* meta = ${s1};
    Desc_8009A17C* desc = (Desc_8009A17C*) ${s2};
    igS32 n = ${s3}(meta);
    ${s4}(meta, &desc->_f0, 1);
    Field_8009A17C* f = ${s5}(meta, n);
    if (${s6} == 0)
        ${s6} = ${s8}(*(void**)((char*)lbl_802329D0 + 0x34));
    f->_38 = ${s6};
    f->_34 = 1;
    ${s9}(meta, &desc->_f1, &desc->_f2, &desc->_f3, n);
}
