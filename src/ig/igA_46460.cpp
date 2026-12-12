// Engine unit .text 0x80046460..0x80046518: creates a meta registry entry
// from the current engine pool (fn_80046460).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233398;
extern void* lbl_802334E4;

void* fn_80058F80(igS32 offset, igS32 size, void* pool);
void* fn_80046424(void* block);
void fn_80058A78(void* object, void* meta);
void* fn_80045EC8(void* block);
}

// The meta object members read here beyond igMetaObject.
struct MetaEx {
    igU8 _00[0x20];
    igS32 _20;
    igU32 _24;
};

extern "C" void* fn_80046460(void* pool) {
    MetaEx* meta = (MetaEx*)lbl_80233398;
    if (meta != 0 && (meta->_24 & 4) != 0) {
        void* block = fn_80058F80(16, meta->_20, pool);
        if (block != 0)
            block = fn_80046424(block);
        fn_80058A78(block, meta);
        return block;
    }
    void* block = fn_80058F80(16, 0, pool);
    if (block != 0)
        block = fn_80045EC8(block);
    return block;
}
