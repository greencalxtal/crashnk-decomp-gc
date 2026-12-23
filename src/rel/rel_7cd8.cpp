// REL unit .text 0x7CD8..0x86EC (tu_007cd8).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md). The unit is a resource
// loader family plus two helpers:
//  - six loader steps (fn_1_7CD8, fn_1_7F9C, fn_1_80F0, fn_1_8204, fn_1_8324,
//    fn_1_8404) that take an entry from fn_1_13B96C, fetch its payload through
//    vtable +0x3C, create a handle from a manager slot, register it with
//    fn_1_13C8AC, release the entry and publish a state (+0x4C) and result
//    (+0x50) into the request object;
//  - fn_1_84E0, the name-to-id string table matcher;
//  - fn_1_860C, the deferred-callback sweep over the 0xFA fixed entries.
// Every call argument, vtable offset and field offset follows the retail asm
// (build/GCNE7D/main_rel/asm/auto/tu_007cd8.s).

typedef unsigned int u32;
typedef signed int s32;

#ifdef PORT
#include <string.h>
#else
extern "C" char* strstr(const char*, const char*);
#endif

extern "C" {
extern void* lbl_1_bss_730;
extern char lbl_1_data_D58[];

void* fn_1_13B96C(void* mgr, void* request, u32 flags);
void fn_1_13C8AC(void*, void*, void*);
void* fn_1_136A10(void*, int);
void* fn_1_178AA4(void*, void*);
void* fn_1_17927C(void*, void*);
int fn_1_178AF4(void*, void*, void*, void*);
void fn_1_17929C(void*, int);
void fn_1_178AB8(void*, int);
int fn_1_1796B4(void*);
void fn_1_179630(void*, int);
void* fn_1_1795A0(void*, void*, void*);
void* fn_1_1795AC(void*, void*, void*, void*);
void* fn_1_17A134(void*, void*, void*, void*);
void* fn_1_1B9840(void*, void*, void*);
void fn_1_13A368(void*, void*, u32);
}

// A request object: state at +0x4C, published result at +0x50, flags at
// +0x5C, two manager slots at +0x40/+0x44.
struct Request {
    char pad0[0x40];
    void* mgr40;
    void* mgr44;
    char pad1[0x4C - 0x48];
    u32 state;
    void* result;
    char pad2[0x5C - 0x54];
    u32 flags;
};

static inline void** vt(void* o) { return *(void***)o; }

// Releases the reference-counted object held in a slot: vtable (at
// object+4) +0x38.
static inline void release_slot(void* o, void* slot) {
    if (o != 0) {
        void** v = *(void***)((char*)o + 4);
        ((void (*)(void*, void*))v[0x38 / 4])(o, slot);
    }
}

// vtable +0x2C destroy through the object's first word: slot from
// **o, this = *o, argument = o.
static inline void destroy(void* o, void* arg) {
    void* self = *(void**)o;
    void** v = *(void***)self;
    ((void (*)(void*, void*))v[0x2C / 4])(self, arg);
}

// Payload of the object in a slot: vtable (at object+4) +0x3C.
static inline void* payload_of(void* slot) {
    void* o = *(void**)slot;
    if (o == 0)
        return 0;
    void** v = *(void***)((char*)o + 4);
    return ((void* (*)(void*, void*))v[0x3C / 4])(o, slot);
}

extern "C" void fn_1_7CD8(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* alloc = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
    void* payload = payload_of(slot);
    if (payload == 0) {
        release_slot(*(void**)slot, slot);
        a->state = 4;
        return;
    }
    void* handle = ((void* (*)(void*, void*))vt(alloc)[0x1C / 4])(alloc, payload);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);

    void* buf = ((void* (*)(void*, u32))vt(alloc)[0x1C / 4])(alloc, 0x20C);
    if (buf != 0)
        buf = fn_1_178AA4(buf, alloc);
    void* mgr = *(void**)((char*)a + 0x40);
    void* holder = ((void* (*)(void*, u32))vt(mgr)[0x1C / 4])(mgr, 0x18);
    if (holder != 0)
        holder = fn_1_17927C(holder, mgr);

    if (!fn_1_178AF4(buf, handle, payload, holder)) {
        fn_1_17929C(holder, -1);
        destroy(holder, holder);
        fn_1_178AB8(buf, -1);
        destroy(buf, buf);
        ((void (*)(void*, void*))vt(alloc)[0x2C / 4])(alloc, handle);
        a->state = 4;
        return;
    }
    fn_1_178AB8(buf, -1);
    destroy(buf, buf);
    ((void (*)(void*, void*))vt(alloc)[0x2C / 4])(alloc, handle);

    mgr = *(void**)((char*)a + 0x40);
    void* x = ((void* (*)(void*, u32))vt(mgr)[0x1C / 4])(mgr, 8);
    if (x != 0)
        x = fn_1_1795A0(x, mgr, holder);
    if (fn_1_1796B4(x)) {
        a->result = x;
        a->state = 2;
    } else {
        fn_1_179630(x, -1);
        destroy(x, x);
        a->state = 4;
    }
}

extern "C" void fn_1_7F9C(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* payload = payload_of(slot);
    void* mgr = *(void**)((char*)a + 0x40);
    void* handle = ((void* (*)(void*, void*))vt(mgr)[0x1C / 4])(mgr, payload);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);

    mgr = *(void**)((char*)a + 0x40);
    void* x = ((void* (*)(void*, u32))vt(mgr)[0x1C / 4])(mgr, 8);
    if (x != 0)
        x = fn_1_1795AC(x, mgr, handle, payload);
    if (fn_1_1796B4(x)) {
        a->result = x;
        a->state = 2;
    } else {
        fn_1_179630(x, -1);
        destroy(x, x);
        a->state = 4;
    }
}

extern "C" void fn_1_80F0(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* payload = payload_of(slot);
    void* mgr = *(void**)((char*)a + 0x40);
    void* handle = ((void* (*)(void*, void*))vt(mgr)[0x1C / 4])(mgr, payload);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);

    mgr = *(void**)((char*)a + 0x40);
    void* x = ((void* (*)(void*, u32))vt(mgr)[0x1C / 4])(mgr, 0x18);
    if (x != 0)
        x = fn_1_17A134(x, mgr, handle, payload);
    a->result = x;
    a->state = 2;
}

extern "C" void fn_1_8204(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* payload = payload_of(slot);
    void* mgr = *(void**)((char*)lbl_1_bss_730 + 0x80);
    void* handle = ((void* (*)(void*, void*))vt(mgr)[0xB4 / 4])(mgr, payload);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);

    void* x = fn_1_1B9840(*(void**)((char*)a + 0x40), handle, payload);
    mgr = *(void**)((char*)lbl_1_bss_730 + 0x80);
    ((void (*)(void*, void*))vt(mgr)[0xE4 / 4])(mgr, handle);
    a->result = x;
    a->state = 2;
}

extern "C" void fn_1_8324(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* payload = payload_of(slot);
    void* mgr = *(void**)((char*)a + 0x44);
    void* handle = ((void* (*)(void*, void*, u32))vt(mgr)[0xB8 / 4])(mgr, payload, 0x20);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);
    a->result = handle;
    a->state = 2;
}

extern "C" void fn_1_8404(void* self, Request* a) {
    void* slot = fn_1_13B96C(*(void**)((char*)self + 4), a, a->flags | 1);
    if (slot == 0) {
        a->state = 4;
        return;
    }
    void* payload = payload_of(slot);
    void* mgr = *(void**)((char*)a + 0x44);
    void* handle = ((void* (*)(void*, void*))vt(mgr)[0xB4 / 4])(mgr, payload);
    fn_1_13C8AC(slot, handle, payload);
    release_slot(*(void**)slot, slot);
    a->result = handle;
    a->state = 2;
}

// Name-to-id table: the strings sit in the REL .data block at
// lbl_1_data_D58 + 0xC70 .. +0xCB8, checked in address order: ".igb" 1,
// ".hke" 2, ".csv" 3, ".rcf" 4, ".dict"/".dct" 5, ".dat" 6, ".gst" 7,
// ".bin" 8, anything else 9. The last pair shares one branch.
// r3 is the owner (unused): the name comes in r4.
extern "C" int fn_1_84E0(void* self, const char* s) {
    if (strstr(s, lbl_1_data_D58 + 0xC70))
        return 1;
    if (strstr(s, lbl_1_data_D58 + 0xC78))
        return 2;
    if (strstr(s, lbl_1_data_D58 + 0xC80))
        return 3;
    if (strstr(s, lbl_1_data_D58 + 0xC88))
        return 4;
    if (strstr(s, lbl_1_data_D58 + 0xC90) || strstr(s, lbl_1_data_D58 + 0xC98))
        return 5;
    if (strstr(s, lbl_1_data_D58 + 0xCA0))
        return 6;
    if (strstr(s, lbl_1_data_D58 + 0xCA8))
        return 7;
    if (strstr(s, lbl_1_data_D58 + 0xCB0))
        return 8;
    return 9;
}

// 0xFA fixed 0x60-byte entries, each with a header at +0x40: kind at +0x48,
// state at +0x4C, pending callback at +0x54 and its argument at +0x58.
// First run every pending callback (kind != 9, state 3), copying the entry
// name into a 0x40-byte buffer with fn_1_13A368; then report whether any entry
// is free (kind != 9, state 0).
struct Entry {
    char pad0[0x48];
    s32 kind;
    s32 state;
    void* pad2;
    void (*callback)(void*, void*);
    void* arg;
};

extern "C" int fn_1_860C(char* self) {
    char buf[0x40];
    int i;
    for (i = 0; i < 0xFA; i++) {
        Entry* e = (Entry*)(self + 8 + i * 0x60);
        if (e->kind != 9 && e->state == 3 && e->callback != 0) {
            void (*callback)(void*, void*) = e->callback;
            e->callback = 0;
            fn_1_13A368(buf, e, 0x40);
            callback(buf, e->arg);
        }
    }
    for (i = 0; i < 0xFA; i++) {
        Entry* e = (Entry*)(self + 8 + i * 0x60);
        if (e->kind != 9 && e->state == 0)
            return 1;
    }
    return 0;
}
