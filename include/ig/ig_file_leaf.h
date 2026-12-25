// Leaf classes of igFile (vtable lbl_801F5C54: named object with two more strings).
#ifndef IG_FILE_LEAF_H
#define IG_FILE_LEAF_H

#include "ig/ig_named_chain.h"

extern "C" char lbl_801F5C54[];

struct FileBase : named_chain::Named<named_chain::Str> {
    named_chain::Str path;  // +0x0C
    igU8 _10[0x28 - 0x10];
    named_chain::Str _28;
    FileBase() {
        vt = lbl_801F5C54;
        path.p = 0;
        _28.p = 0;
    }
    ~FileBase() { vt = lbl_801F5C54; }
};

#endif
