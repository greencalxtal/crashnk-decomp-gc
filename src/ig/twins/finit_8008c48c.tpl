//@ reference: fn_8008C48C
// Class field registration with a static description table.
#include "ig/ig_twins.h"
struct Table_8008C48C {
    char _pad0[12];
    char _f0[4];  // 0xC
    char _pad1[16];
    char _f1[4];  // 0x20
    char _f2[4];  // 0x24
    char _f3[4];  // 0x28
};
extern "C" igMetaObject* ${s1};
extern "C" char ${s2}[];
extern "C" igS32 ${s3}(igMetaObject*);
extern "C" void ${s4}(igMetaObject*, void*, igS32);
extern "C" void ${s5}(igMetaObject*, void*, void*, void*, igS32);
extern "C" void ${name}() {
    igMetaObject* meta = ${s1};
    Table_8008C48C* table = (Table_8008C48C*) ${s2};
    igS32 n = ${s3}(meta);
    ${s4}(meta, &table->_f0, 1);
    ${s5}(meta, &table->_f1, &table->_f2, &table->_f3, n);
}
