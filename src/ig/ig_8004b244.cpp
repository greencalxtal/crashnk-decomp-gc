// ig unit .text 0x8004B244-0x8004B2C0
// Engine unit: aligned realloc through the block's owning pool.
#include "ig/ig_types.h"
#include "ig/ig_vtable_header.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void* fn_8004B15C(igU32 size, igU32 align);
void* fn_8004E358(void* ptr);
}

// Dummy virtuals put realloc() at retail slot 0xC8 (8 + 4 * 48).
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); \
    virtual void p##8(); virtual void p##9();
struct PoolVt {
    IG_MWCC_VT_HEADER();
    VD10(a) VD10(b) VD10(c) VD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7();
    virtual void* realloc(void* ptr, igS32 bytes, igS32 align);
};

extern "C" void* fn_8004B244(void* ptr, igS32 bytes, igS32 align) {
    if (!ptr)
        return fn_8004B15C(bytes, align);
    void* pool = fn_8004E358(ptr);
    if (pool)
        return ((PoolVt*)pool)->realloc(ptr, bytes, align);
    return 0;
}
