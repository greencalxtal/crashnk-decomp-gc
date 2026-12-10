//@ reference: fn_1_18745C
// Class field registration: count the fields, register one by name,
// then register the name/slot/offset tables. Variant of fieldreg_8009a17c
// with the first registered field at +0x20.
#include "ig/ig_twins.h"
struct Desc_18745C {
    char _pad0[32];
    char _f0[4];  // 0x20
    char _pad1[8];
    char _f1[4];  // 0x2C
    char _f2[4];  // 0x30
    char _f3[4];  // 0x34
};
struct Field_18745C { char _00[0x34]; igU8 _34; char _35[3]; void* _38; };
extern "C" igMetaObject* ${s1};
extern "C" char ${s2}[];
extern "C" igS32 ${s3}(igMetaObject*);
extern "C" void ${s4}(igMetaObject*, void*, igS32);
extern "C" Field_18745C* ${s5}(igMetaObject*, igS32);
extern "C" void* ${s6};
extern "C" void* ${s8}(void*);
extern "C" void ${s9}(igMetaObject*, void*, void*, void*, igS32);
extern "C" void ${name}() {
    igMetaObject* meta = ${s1};
    Desc_18745C* desc = (Desc_18745C*) ${s2};
    igS32 n = ${s3}(meta);
    ${s4}(meta, &desc->_f0, 1);
    Field_18745C* f = ${s5}(meta, n);
    if (${s6} == 0)
        ${s6} = ${s8}(*(void**)((char*)lbl_802329D0 + 0x34));
    f->_38 = ${s6};
    f->_34 = 1;
    ${s9}(meta, &desc->_f1, &desc->_f2, &desc->_f3, n);
}
