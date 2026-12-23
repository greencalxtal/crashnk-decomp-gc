//@ reference: TRKDestructEvent
// Forwards the pointer at +0x8 of the object to ${s1}. Retail never writes
// r3 after the call nor r4..r6 before it, so arguments and return value pass
// through; callees take up to three more arguments.
#include "main/twins.h"
extern "C" int ${s1}(void*, void*, void*, void*);
extern "C" int ${name}(void* self, void* a, void* b, void* c) {
    return ${s1}(*(void**)((char*)self + 0x8), a, b, c);
}
