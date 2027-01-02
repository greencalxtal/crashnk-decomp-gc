// Engine unit .text 0x80069CA4..0x80069F50: three identical string-compare
// helpers (fn_80069CA4, fn_80069D88, fn_80069E6C). Each resolves both ids
// through fn_8004612C into scoped string references, then compares the
// resulting pointers: equal pointers are equal, a missing one is unequal,
// else strcmp decides.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_8004612C(char** out, void* field, void* object);
int strcmp(const char*, const char*);
}

static inline int compareIds(void* field, void* id1, void* id2) {
    char* t2;
    char* t1;
    fn_8004612C(&t1, field, id1);
    char* p1 = t1;
    if (t1) {
        igS32* count = (igS32*)(t1 - 4);
        void** block = (void**)(t1 - 8);
        if (--*count == 0)
            fn_8006BD54(*block, block);
    }
    fn_8004612C(&t2, field, id2);
    char* p2 = t2;
    if (t2) {
        igS32* count = (igS32*)(t2 - 4);
        void** block = (void**)(t2 - 8);
        if (--*count == 0)
            fn_8006BD54(*block, block);
    }
    if (p1 == p2)
        return 1;
    if (!p1 || !p2)
        return 0;
    return strcmp(p1, p2) ? 0 : 1;
}

extern "C" int fn_80069CA4(void* field, void* id1, void* id2) {
    return compareIds(field, id1, id2);
}

extern "C" int fn_80069D88(void* field, void* id1, void* id2) {
    return compareIds(field, id1, id2);
}

extern "C" int fn_80069E6C(void* field, void* id1, void* id2) {
    return compareIds(field, id1, id2);
}
