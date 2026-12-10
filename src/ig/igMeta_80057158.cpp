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
//
// The reference is spelled with an array and explicit refcount code (like
// IG_META_RETURN): a real igRef destructor makes mwcc emit a weak out-of-line
// copy whose release calls the global delete, which the DOL does not define.
#include "ig/ig_meta_class.h"

extern "C" void fn_80057158(igMetaObjectGetter getter) {
    igObject* v[2];
    ((void (*)(igObject**))getter)(&v[0]);
    v[1] = v[0];
    if (v[1])
        v[1]->addRef();
    if (v[0]) {
        v[0]->_refCount--;
        if ((v[0]->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(v[0]);
    }
    if (v[1]) {
        igMetaList* callbacks = (igMetaList*)v[1];
        igS32 count = callbacks->_count;
        for (igS32 i = 0; i < count; i++)
            ((void (*)())callbacks->_data[i])();
    }
    if (v[1])
        v[1]->release();
}
