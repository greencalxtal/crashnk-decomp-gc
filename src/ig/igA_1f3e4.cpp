// Engine unit .text 0x8001F3E4..0x8001F49C: creates a meta registry entry
// from the current engine pool (fn_8001F3E4, the 0x34-byte class).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80232A00;
extern void* lbl_802334E4;

void* fn_80058F80(igS32 offset, igS32 size, void* pool);
void* fn_8001F3A8(void* block);
void fn_80058A78(void* object, void* meta);
void* fn_8001F2B0(void* block);
}

// The meta object members read here beyond igMetaObject.
struct MetaEx {
    igU8 _00[0x20];
    igS32 _20;
    igU32 _24;
};

extern "C" void* fn_8001F3E4(void* pool) {
    MetaEx* meta = (MetaEx*)lbl_80232A00;
    if (meta != 0 && (meta->_24 & 4) != 0) {
        void* block = fn_80058F80(0x34, meta->_20, pool);
        if (block != 0)
            block = fn_8001F3A8(block);
        fn_80058A78(block, meta);
        return block;
    }
    void* block = fn_80058F80(0x34, 0, pool);
    if (block != 0)
        block = fn_8001F2B0(block);
    return block;
}
