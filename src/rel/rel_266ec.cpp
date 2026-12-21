// REL unit .text 0x266EC..0x26994: fn_1_266EC (680 bytes), the input/control
// teardown. Called with (handle, flag): it returns at once for a null handle,
// then shuts the handle's subsystems down in a fixed order:
//   1. vtable slot 0xC of the object at +0x3A0 (vptr at its +4);
//   2. the global lbl_1_bss_27C0: vtable slot 0x2C of its +0x44 object, then
//      the global is nulled (fn_1_9994 is called with the global first);
//   3. the active-object container at +0x3A4: a find cursor (fn_1_26B3C) is
//      copied and walked while its iterator is not the end sentinel; each
//      entry gets slot 0x14 of its object at +8, then is erased (fn_1_269AC);
//   4. the list at +0x3A4+4 (if present): every node is moved from the
//      first-list into the ring at +0xC, count at +0x14 decremented; then
//      slot 0x2C of the list's object (+0) with the list's +4 word, and again
//      with the list itself; then slot 0x2C of the +0x3A4 object with itself;
//   5. if *(handle+8) is set, fn_1_2667C(); then the global
//      lbl_1_bss_2C320 is torn down like step 2 (fn_1_AE888, slot 0x2C);
//   6. slot 0x2C of the handle's +0 object with the handle's +4 word;
//   7. if the flag word, read as a signed 16-bit value, is positive, the
//      handle is freed with fn_80006E00.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): every call, argument, vtable
// slot, field offset and branch of retail is kept (traced in
// build/GCNE7D/main_rel/asm/rel/rel_266ec.s). Register colouring and the
// cursor copy schedule differ.
//
// Retail dereferences the +0x3A4 container, its list and the list's object
// without a null check (the container is read unguarded by fn_1_26B3C
// first); they are non-null for every live handle. Names are local
// placeholders: only offsets and call targets are verified.

#ifndef NULL
#define NULL 0
#endif

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

// Object whose vtable pointer sits at +4: call the slot with `this` only.
static inline void call_v4(void* obj, u32 slot) {
    ((void (*)(void*))(*(void***)B(obj, 4))[slot / 4])(obj);
}

// Object whose vtable pointer is at +0: call slot 0x2C with one argument.
static inline void call_v0_2c(void* obj, void* arg) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x2C / 4])(obj, arg);
}

// Find cursor built by fn_1_26B3C: container, iterator, mask, kind byte.
struct Cursor {
    void* container;   // 0x00
    s32 it;            // 0x04
    s32 mask;          // 0x08
    u8 kind;           // 0x0C
};

// Intrusive list node: next, prev, entry object.
struct Node {
    Node* next;        // 0x00
    Node* prev;        // 0x04
    void* info;        // 0x08
};

// Container behind the +0x3A4 / +0x3A4+4 pointers.
struct NodeList {
    void* obj;         // 0x00 object, vptr at +0
    void* arg;         // 0x04
    Node* first;       // 0x08 first node (iteration starts here)
    Node* ring;        // 0x0C free ring
    Node* end;         // 0x10 end sentinel
    s32 count;         // 0x14
};

extern "C" {
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_2C320;

void fn_1_9994(void* g, s32 arg);
void fn_1_AE888(void* g, s32 arg);
void fn_1_2667C(void);
void fn_1_26994(s32* out, void* container);
void fn_1_269A0(s32* out, void* container);
void fn_1_26B3C(void* cursor, void* mgr, s32 mask, s32 kind);
void fn_1_269AC(void* mgr, void* cursor);
void fn_80006E00(void* p);
}

static inline s32 list_begin(void* list) {
    s32 b;
    fn_1_26994(&b, list);
    return b;
}

static inline s32 list_end(void* list) {
    s32 e;
    fn_1_269A0(&e, list);
    return e;
}

extern "C" void fn_1_266EC(void* handle, s32 flag) {
    u8* self = (u8*)handle;
    if (self == NULL)
        return;

    call_v4(A<void*>(self, 0x3A0), 0xC);

    if (lbl_1_bss_27C0 != NULL) {
        void* obj = A<void*>(lbl_1_bss_27C0, 0x44);
        fn_1_9994(lbl_1_bss_27C0, -1);
        call_v0_2c(obj, lbl_1_bss_27C0);
        lbl_1_bss_27C0 = NULL;
    }

    // Walk the +0x3A4 container with a copy of the find cursor.
    Cursor c1;
    fn_1_26B3C(&c1, A<void*>(self, 0x3A4), -1, 0xFF);
    Cursor c2;
    c2.container = c1.container;
    c2.it = c1.it;
    c2.mask = c1.mask;
    c2.kind = c1.kind;
    while (c2.it != list_end(c2.container)) {
        void* info = A<void*>((void*)c2.it, 8);
        call_v4(info, 0x14);
        fn_1_269AC(A<void*>(self, 0x3A4), &c2);
    }

    void* mgr = A<void*>(self, 0x3A4);
    if (mgr != NULL) {
        NodeList* list = (NodeList*)A<void*>(mgr, 4);
        if (list != NULL) {
            // Move every node of the first-list into the ring at +0xC.
            Node* node = (Node*)list_begin(list);
            while (node != (Node*)list_end(list)) {
                Node* cur = node;
                node = cur->next;
                if (cur == list->first)
                    list->first = node;
                cur->next->prev = cur->prev;
                cur->prev->next = cur->next;
                cur->next = list->ring;
                cur->prev = list->ring->prev;
                list->ring->prev->next = cur;
                list->ring->prev = cur;
                list->ring = cur;
                list->count = list->count - 1;
            }
            call_v0_2c(list->obj, list->arg);
        }
        call_v0_2c(list->obj, list);
    }
    call_v0_2c(A<void*>(mgr, 0), mgr);

    if (A<s32>(self, 8) != 0)
        fn_1_2667C();

    void* g2 = lbl_1_bss_2C320;
    if (g2 != NULL) {
        void* obj = A<void*>(g2, 0);
        fn_1_AE888(g2, -1);
        call_v0_2c(obj, lbl_1_bss_2C320);
        lbl_1_bss_2C320 = NULL;
    }

    call_v0_2c(A<void*>(self, 0), A<void*>(self, 4));

    if ((s16)flag > 0)
        fn_80006E00(self);
}
