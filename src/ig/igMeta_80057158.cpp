// Engine unit .text 0x80057158..0x80057240: calls a getter that returns a
// counted meta-object reference and runs every callback the meta object's
// registration list holds (retail fn_80057158, 0xE8 bytes).
//
// Equivalent, not matching: 53 of 58 words are identical. The last five
// differ only in the callee-saved colouring of the list pointer and the
// callback count (GC/2.7 picks r30 for the list and r29 for the count, retail
// the other way round); every instruction is otherwise the same, including
// the getter call through the hidden result pointer, the reference
// copy/adopt/release sequence and the callback loop.
#include "ig/ig_meta_class.h"

extern "C" void fn_80057158(igMetaObjectGetter getter) {
    igMetaObjectRef ref = getter();
    igMetaList* callbacks = (igMetaList*)ref._p;
    if (callbacks) {
        igS32 count = callbacks->_count;
        for (igS32 i = 0; i < count; i++)
            ((void (*)())callbacks->_data[i])();
    }
}
