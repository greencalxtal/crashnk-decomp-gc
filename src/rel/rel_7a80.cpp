// REL unit .text 0x7A80..0x7B6C (tu_007cd8).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one object attach.
// Finds a slot through fn_1_13B96C, takes its payload, allocates a handle from
// the global manager (vtable +0xB4), links payload and handle, then releases
// the slot. Every vtable offset and call argument follows the retail code.

typedef unsigned int u32;

extern void* lbl_1_bss_730;
extern "C" void* fn_1_13B96C(void* mgr, void* request, u32 flags);
extern "C" void fn_1_13C8AC(void*, void*, void*);

extern "C" void fn_1_7A80(void* self, void* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, *(u32*)((char*)a + 0x5C) | 1);
    if (slot == 0) {
        *(u32*)((char*)a + 0x4C) = 4;
        return;
    }
    void* obj = *(void**)slot;
    void* payload = 0;
    if (obj != 0) {
        void** vt = *(void***)((char*)obj + 4);
        payload = ((void* (*)(void*, void*))vt[0x3C / 4])(obj, slot);
    }
    void* mgr = *(void**)((char*)lbl_1_bss_730 + 0x80);
    void** mgr_vt = *(void***)mgr;
    void* handle = ((void* (*)(void*, void*))mgr_vt[0xB4 / 4])(mgr, (char*)payload + 4);
    *(void**)((char*)a + 0x50) = handle;
    *(void**)handle = payload;
    fn_1_13C8AC(slot, (char*)handle + 4, payload);
    void* o = *(void**)slot;
    if (o != 0) {
        void** vt = *(void***)((char*)o + 4);
        ((void (*)(void*, void*))vt[0x38 / 4])(o, slot);
    }
    *(u32*)((char*)a + 0x4C) = 2;
}
