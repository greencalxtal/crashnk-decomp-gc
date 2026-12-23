// REL unit .text 0x1DFE30..0x1DFF20: igObject-style create (ctor, vptr, two
// refcounted members released, dtor). Equivalent, not matched.
// shortcut: retail reads the ctx field from obj even when the allocation failed;
// here a NULL obj returns NULL instead of reading low memory.

typedef unsigned long u32;

// Release of an intrusive refcount at +4: drop it, free the slot at zero (low 9 bits).
#define RC_RELEASE(p) do { void* _p = (p); if (_p) { \
    u32 _n = *(u32*)((char*)_p + 4) - 1; *(u32*)((char*)_p + 4) = _n; \
    if ((_n & 0x1FF) == 0) fn_800590E4(_p); } } while (0)

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_1_data_28DC4[];
extern char* lbl_802329D0;
}

extern "C" void* fn_1_1DFE30(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    void* r30 = 0;
    if (obj) {
        __ct__8igObjectFv(obj);
        *(char**)obj = lbl_1_data_28DC4;
        *(u32*)((char*)obj + 0x10) = 0;
        *(u32*)((char*)obj + 0x14) = 0;
        r30 = *(void**)((char*)obj + *(u32*)(lbl_802329D0 + 0x390));
    }
    if (obj) {
        *(char**)obj = lbl_1_data_28DC4;
        RC_RELEASE(*(void**)((char*)obj + 0x14));
        RC_RELEASE(*(void**)((char*)obj + 0x10));
        __dl__8igObjectFPv(obj);
    }
    return r30;
}
