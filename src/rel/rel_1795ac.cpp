// REL unit .text 0x1795AC..0x179630 (tu_1795ac).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): a holder constructor that
// keeps its manager at +0, allocates a 0x18-byte object through the
// manager's vtable +0x1C, wraps it with fn_1_17927C and stores it at +4,
// then initialises it with fn_1_17946C(two arguments).

typedef unsigned int u32;

extern "C" void* fn_1_17927C(void*, void*);
extern "C" void fn_1_17946C(void*, void*, void*);

static void** vt(void* o) { return *(void***)o; }

extern "C" void* fn_1_1795AC(void* self, void* mgr, void* a, void* b) {
    *(void**)self = mgr;
    void* obj = 0;
    void* p = ((void* (*)(void*, u32))vt(mgr)[0x1C / 4])(mgr, 0x18);
    if (p != 0)
        obj = fn_1_17927C(p, mgr);
    *(void**)((char*)self + 4) = obj;
    fn_1_17946C(obj, a, b);
    return self;
}
