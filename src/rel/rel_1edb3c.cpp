// REL unit .text 0x1EDB3C..0x1EDC40.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Lazily adopts the shared ref-counted object at lbl_1_bss_58FB8 into
// self+0x14 (addRef, release of the old value with a deferred delete when the
// count reaches zero), fills four pairs of slots at +0x58/+0x68 with
// addresses inside that object, then calls vtable slot +0x60 of the object at
// +0x0C with the base object and its +0x258/+0x25C words.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

struct Ref {
    char pad[4];
    int count;      // 0x04
};

struct VTable60 {
    char pad[0x60];
    void (*slot)(void* self, void* a, void* b, void* c);
};

extern "C" Ref* lbl_1_bss_58FB8;
extern "C" void fn_800590E4(void* p);

extern "C" void fn_1_1EDB3C(void* self) {
    char* p = (char*)self;
    if (*(Ref**)(p + 0x14) == 0) {
        Ref* r = lbl_1_bss_58FB8;
        if (r != 0) {
            r->count = r->count + 1;
        }
        Ref* old = *(Ref**)(p + 0x14);
        if (old != 0) {
            old->count = old->count - 1;
            if ((old->count & 0x7FFFFF) == 0) {
                fn_800590E4(old);
            }
        }
        *(Ref**)(p + 0x14) = r;
        int off = 0;
        int inner = 0;
        for (int k = 0; k < 4; k++) {
            if (*(void**)(p + 0x58 + off) == 0) {
                *(void**)(p + 0x58 + off) = (char*)r + 0x124 + inner;
            }
            if (*(void**)(p + 0x68 + off) == 0) {
                *(void**)(p + 0x68 + off) = (char*)r + 0x24 + inner;
            }
            inner += 0x40;
            off += 4;
        }
    }
    Ref* base = *(Ref**)(p + 0x14);
    if (base != 0) {
        void* obj = *(void**)(p + 0x0C);
        VTable60* vt = *(VTable60**)obj;
        vt->slot(obj, base, *(void**)((char*)base + 0x258), *(void**)((char*)base + 0x25C));
    }
}
