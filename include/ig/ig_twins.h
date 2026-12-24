#ifndef IG_TWINS_H
#define IG_TWINS_H

/* ============================================================================
 * include/ig/ig_twins.h - the code shapes that every Alchemy class repeats.
 *
 * The engine registers hundreds of classes the same way (see
 * tools/find_twins.py: the DOL holds the same ~15 instruction sequences
 * hundreds of times, with only data symbols and call targets changing). Each
 * macro below writes one of those functions; src/ig/twins/*.tpl use the same
 * macros with ${name} and ${s1}... for the symbols.
 *
 * Retail names of the class helpers are not known, so every function keeps its
 * fn_ symbol and an extern "C" declaration.
 * Evidence tags: [GC] verified by matching retail code in src/ig/.
 * ========================================================================== */

#include "ig/ig_meta_object.h"

/* [GC] Engine globals structure (pointer at lbl_802329D0). Only the member
 * read by the instance creation helpers is named. The full structure is
 * igContext in ig/ig_object.h; this is its historical name in the twin macros. */
typedef igContext igGlobals;

/* [GC] Raw instance allocation (__nw__8igObjectFUlP12igMemoryPool), the igObject base constructor
 * (__ct__8igObjectFv) and the allocation clean-up (__dl__8igObjectFPv). */
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

/* [GC] `return global;`: 16 bytes, hundreds of copies. */
#define IG_GETTER(NAME, SLOT)  \
    extern "C" igU32 SLOT;     \
    extern "C" igU32 NAME() { return SLOT; }

/* [GC] `return constant;`: 8 bytes, e.g. element-size or flag getters. */
#define IG_CONST(NAME, VALUE) \
    extern "C" int NAME() { return VALUE; }

/* Same, when SLOT is a class meta slot declared by another macro of the unit. */
#define IG_GETTER_META(NAME, SLOT)  \
    extern "C" igMetaObject* SLOT;  \
    extern "C" igU32 NAME() { return (igU32)SLOT; }

/* [GC] arkRegister thunk: registers a class through its getMetaObject. */
#define IG_ARK(NAME, GETMETAOBJECT)                   \
    extern "C" void GETMETAOBJECT(igMetaObject**);    \
    extern "C" void NAME() { fn_80057158(GETMETAOBJECT); }

/* [GC] Lazy meta object accessor: registers the class when its static slot is
 * empty or not flagged as registered. */
#define IG_GETMETA(NAME, SLOT, ARK)                   \
    extern "C" igMetaObject* SLOT;                    \
    extern "C" void ARK();                            \
    extern "C" igMetaObject* NAME() {                 \
        if (SLOT == 0 || !(SLOT->_flags & 4))            \
            ARK();                                    \
        return SLOT;                                  \
    }

/* [GC] Creates an instance of the class in a pool. */
#define IG_INSTANTIATE(NAME, ARK, SLOT)               \
    extern "C" void ARK();                            \
    extern "C" igMetaObject* SLOT;                    \
    extern "C" void* NAME(void* pool) {               \
        ARK();                                        \
        return fn_800561D8(SLOT, pool);               \
    }

/* [GC] Tail of every getMetaObject: copy the new reference into a second
 * slot (release the first), hand it to the caller (+1), release the second. */
#define IG_META_RETURN(V, OUT)           \
    V[1] = V[0];                         \
    if (V[1])                            \
        V[1]->addRef();                  \
    if (V[0]) {                          \
        V[0]->_refCount--;               \
        if ((V[0]->_refCount & 0x7FFFFF) == 0) \
            fn_800590E4(V[0]);           \
    }                                    \
    *OUT = V[1];                         \
    if (*OUT)                            \
        (*OUT)->addRef();                \
    if (V[1])                            \
        V[1]->release();

/* [GC] getMetaObject of a class: builds the meta object once through
 * fn_80057240 and returns a counted reference to it. `size` is the instance
 * size. Variant with an init function (the field setup of the class). */
#define IG_GMO_INIT(NAME, SLOT, PARENT, HOOK, GETMETA, STR, SIZE, CREATE, INIT) \
    extern "C" igMetaObject* SLOT;                                               \
    extern "C" void PARENT(igMetaObject**);                                 \
    extern "C" igU32 HOOK();                                                       \
    extern "C" igMetaObject* GETMETA();                                          \
    extern "C" char STR[];                                                       \
    extern "C" void* CREATE();                                                \
    extern "C" void INIT();                                                      \
    extern "C" void NAME(igMetaObject** out) {                                   \
        igMetaObject* v[2];                                                      \
        fn_80028178();                                                           \
        fn_80057240(&v[0], 0, &SLOT, PARENT, HOOK, GETMETA, STR, SIZE,           \
                    (void*)CREATE, 0, (void*)INIT, 0, 0);                        \
        IG_META_RETURN(v, out)                                                   \
    }

/* [GC] Same with a field description table instead of an init function. */
#define IG_GMO_FIELDS(NAME, SLOT, PARENT, HOOK, GETMETA, STR, SIZE, CREATE, FIELDS) \
    extern "C" igMetaObject* SLOT;                                                   \
    extern "C" void PARENT(igMetaObject**);                                     \
    extern "C" igU32 HOOK();                                                           \
    extern "C" igMetaObject* GETMETA();                                              \
    extern "C" char STR[];                                                           \
    extern "C" void* CREATE();                                                    \
    extern "C" char FIELDS[];                                                        \
    extern "C" void NAME(igMetaObject** out) {                                       \
        igMetaObject* v[2];                                                          \
        fn_80028178();                                                               \
        fn_80057240(&v[0], 0, &SLOT, PARENT, HOOK, GETMETA, STR, SIZE,               \
                    (void*)CREATE, 0, 0, 0, FIELDS);                                 \
        IG_META_RETURN(v, out)                                                       \
    }

/* [GC] General getMetaObject: the five stack arguments of fn_80057240 are
 * passed explicitly (0 or an expression); the caller declares any symbol it
 * passes. Used for the combinations the two macros above do not cover. */
#define IG_GMO_FULL(NAME, SLOT, PARENT, HOOK, GETMETA, STR, SIZE, ABS, A8, A9, A10, A11, A12) \
    extern "C" igMetaObject* SLOT;                                                   \
    extern "C" void PARENT(igMetaObject**);                                     \
    extern "C" igU32 HOOK();                                                           \
    extern "C" igMetaObject* GETMETA();                                              \
    extern "C" char STR[];                                                           \
    extern "C" void NAME(igMetaObject** out) {                                       \
        igMetaObject* v[2];                                                          \
        fn_80028178();                                                               \
        fn_80057240(&v[0], ABS, &SLOT, PARENT, HOOK, GETMETA, STR, SIZE,             \
                    (void*)(A8), (void*)(A9), (void*)(A10), (void*)(A11),            \
                    (void*)(A12));                                                  \
        IG_META_RETURN(v, out)                                                       \
    }

/* [GC] Same as IG_GMO_FULL, without the fn_80028178 once-guard: the classes
 * registered while the meta system is initialised do not call it (verified by
 * the retail code of igMemoryPool and the other units that use this). */
#define IG_GMO_FULL_NOSETUP(NAME, SLOT, PARENT, HOOK, GETMETA, STR, SIZE, ABS, A8, A9, A10, A11, A12) \
    extern "C" igMetaObject* SLOT;                                                   \
    extern "C" void PARENT(igMetaObject**);                                     \
    extern "C" igU32 HOOK();                                                           \
    extern "C" igMetaObject* GETMETA();                                              \
    extern "C" char STR[];                                                           \
    extern "C" void NAME(igMetaObject** out) {                                       \
        igMetaObject* v[2];                                                          \
        fn_80057240(&v[0], ABS, &SLOT, PARENT, HOOK, GETMETA, STR, SIZE,             \
                    (void*)(A8), (void*)(A9), (void*)(A10), (void*)(A11),            \
                    (void*)(A12));                                                  \
        IG_META_RETURN(v, out)                                                       \
    }

/* [GC] Instance creation of a class whose instances are `SIZE` bytes: allocate,
 * run the igObject constructor, then store the vtable of every class of the
 * inheritance chain, base first (the compiler keeps all of the stores).
 * IG_CREATE3 / IG_CREATE5 differ by the depth of the chain.
 * The value returned is read back from the new object at the offset the
 * engine globals hold (+0x390); the helper __dl__8igObjectFPv follows. */
#define IG_CREATE_HEAD(NAME, SIZE) \
    extern "C" void* NAME() {      \
        igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(SIZE, 0); \
        if (obj) {                 \
            __ct__8igObjectFv(obj);

#define IG_CREATE_TAIL                                             \
        }                                                          \
        void* result = *(void**)((char*)obj + lbl_802329D0->_390); \
        __dl__8igObjectFPv(obj);                                          \
        return result;                                             \
    }

#define IG_CREATE3(NAME, SIZE, V1, V2, V3)                         \
    extern "C" char V1[], V2[], V3[];                              \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
            *(void**)obj = V2;                                     \
            *(void**)obj = V3;                                     \
    IG_CREATE_TAIL

#define IG_CREATE5(NAME, SIZE, V1, V2, V3, V4, V5)                 \
    extern "C" char V1[], V2[], V3[], V4[], V5[];                  \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
            *(void**)obj = V2;                                     \
            *(void**)obj = V3;                                     \
            *(void**)obj = V4;                                     \
            *(void**)obj = V5;                                     \
    IG_CREATE_TAIL

#define IG_CREATE1(NAME, SIZE, V1)                                 \
    extern "C" char V1[];                                          \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
    IG_CREATE_TAIL

#define IG_CREATE2(NAME, SIZE, V1, V2)                             \
    extern "C" char V1[], V2[];                                    \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
            *(void**)obj = V2;                                     \
    IG_CREATE_TAIL

#define IG_CREATE4(NAME, SIZE, V1, V2, V3, V4)                     \
    extern "C" char V1[], V2[], V3[], V4[];                        \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
            *(void**)obj = V2;                                     \
            *(void**)obj = V3;                                     \
            *(void**)obj = V4;                                     \
    IG_CREATE_TAIL

#define IG_CREATE6(NAME, SIZE, V1, V2, V3, V4, V5, V6)             \
    extern "C" char V1[], V2[], V3[], V4[], V5[], V6[];            \
    IG_CREATE_HEAD(NAME, SIZE)                                     \
            *(void**)obj = V1;                                     \
            *(void**)obj = V2;                                     \
            *(void**)obj = V3;                                     \
            *(void**)obj = V4;                                     \
            *(void**)obj = V5;                                     \
            *(void**)obj = V6;                                     \
    IG_CREATE_TAIL

/* [GC] Meta object helpers used by the field setup of a class: look a field
 * up by name (fn_80056688), turn a field into an editable one (fn_8005A4DC)
 * and put it back at an index of the class field list (fn_800565F4). */struct igMetaField {
    igU8 _00[0x1C];
    void* _1C;
    igU8 _20[0x14];
    igS32 _34;
    igS32 _38;
    igMetaObject* _3C;
};
struct igFieldArray {
    igU8 _00[8];
    void** _08;
    igS32 _0C;

    igS32 indexOf(void* field) {
        igS32 count = _0C;
        void** data = _08;
        for (igS32 i = 0; i < count; i++) {
            if (data[i] == field)
                return i;
        }
        return -1;
    }
};
extern "C" void* fn_80056688(igMetaObject* meta, const char* name);
extern "C" igMetaField* fn_8005A4DC(void* field, igU32 flag);
extern "C" void fn_800565F4(igMetaObject* meta, igS32 index, igMetaField* field);

/* [GC] Field setup of a list class: its `_data` field gets the meta object of
 * the element type (ELEMSLOT, registered by ELEMARK on first use) and the
 * address of the class data slot SETTER. */
#define IG_LIST_INIT(NAME, SLOT, FIELD, ELEMSLOT, ELEMARK, SETTER)      \
    extern "C" igMetaObject* SLOT;                                      \
    extern "C" char FIELD[];                                            \
    extern "C" igMetaObject* ELEMSLOT;                                  \
    extern "C" void ELEMARK();                                          \
    extern "C" char SETTER[];                                           \
    extern "C" void NAME() {                                            \
        igMetaObject* meta = SLOT;                                      \
        void* field = fn_80056688(meta, FIELD);                         \
        igS32 index = ((igFieldArray*)meta->_fields)->indexOf(field);       \
        igMetaField* f = fn_8005A4DC(field, 1);                         \
        if (ELEMSLOT == 0)                                              \
            ELEMARK();                                                  \
        f->_3C = ELEMSLOT;                                              \
        f->_38 = 0;                                                     \
        f->_1C = SETTER;                                                \
        fn_800565F4(meta, index, f);                                    \
    }

/* [GC] Lazy singleton: the first call creates the object through the pool of
 * its class, registers it with the engine class table, sets its class index
 * (short at +0x12) and finishes the construction. The DOL holds 44 copies
 * with different class symbols. */
struct igSingletonObject {
    igU8 _00[0x12];
    igU16 _12;
};
extern "C" void* lbl_802335F0; /* engine class table, count at +0xC */
extern "C" void* fn_8004E1C0();
extern "C" void fn_80046340(void* table, void* object);
extern "C" void fn_80054E54(void* object);

#define IG_SINGLETON(NAME, OBJECT, META)                                \
    extern "C" igMetaObject* META;                                     \
    extern "C" void* OBJECT;                                           \
    extern "C" void NAME() {                                           \
        if (OBJECT == 0) {                                            \
            if ((OBJECT = fn_800561D8(META, fn_8004E1C0())) != 0) {    \
                fn_80046340(lbl_802335F0, OBJECT);                     \
                ((igSingletonObject*)OBJECT)->_12 =                   \
                    (igU16)(*(igS32*)((char*)lbl_802335F0 + 0xC) - 1); \
                fn_80054E54(OBJECT);                                  \
            }                                                         \
        }                                                             \
    }

/* [GC] Constructor of a class with a vtable of its own: run the base
 * constructor and store the class vtable, returning the object. 15 copies. */
#define IG_CTOR(NAME, BASE, VTABLE)    \
    extern "C" void BASE(void* self);  \
    extern "C" char VTABLE[];          \
    extern "C" void* NAME(void* self) { \
        BASE(self);                   \
        *(void**)self = VTABLE;       \
        return self;                  \
    }

/* [GC] Instantiates a class in a pool, registering it first: the fast path
 * uses the meta object once it is flagged registered, the slow path goes
 * through the fallback that registers it. 14 copies. */
#define IG_INSTANTIATE_LAZY(NAME, SLOT, FALLBACK) \
    extern "C" igMetaObject* SLOT;                \
    extern "C" void* FALLBACK(void* pool);        \
    extern "C" void* NAME(void* pool) {           \
        if (SLOT != 0 && (SLOT->_flags & 4))         \
            return fn_800561D8(SLOT, pool);       \
        return FALLBACK(pool);                   \
    }

#endif /* IG_TWINS_H */
