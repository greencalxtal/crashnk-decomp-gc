// REL unit .text 0x4DAC4..0x4E088 (tu_04dac4): teardown of the front-end
// owner object. Releases the sub-objects and globals in retail order, drains
// the two intrusive lists into their allocators, then the ring index.
//
// EQUIVALENT, not matching: behaviour taken from the retail instructions;
// register allocation and scheduling not compared. Null checks on pointers
// the retail code always dereferences are kept only where a live object is
// possible (retail dereferences unconditionally there).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

struct ListNode {
    ListNode* next;   // +0
    ListNode* prev;   // +4
    void* item;       // +8
};

// Intrusive list header: +0 allocator object (vtbl method 0x2C frees),
// +4 element, +8 head, +0xC tail, +0x10 end sentinel (fn_1_1B804), +0x14 count.
struct ListHdr {
    void* alloc;
    void* elem;
    ListNode* head;
    ListNode* tail;
    void* end;
    s32 count;
};

// Owner object. Offsets from the disassembly; 0x2C..0x68 holds four 0x14-byte
// slots (see the loop in fn_1_4DAC4).
struct Owner {
    void* a0;            // +0x00 object, vtbl 0x2C takes (obj, aBC)
    void* a4;            // +0x04 holder: +0 allocator, +4 ListHdr*
    void* a8;            // +0x08 object whose vtable is at +4
    void* aC;            // +0x0C object, vtbl 0xC
    void* a10;           // +0x10 object, vtbl 0xC
    u8 pad14[0x7C - 0x14];
    void* a7C;           // +0x7C holder, vtbl 0x2C takes (obj, a80)
    void* a80;
    s32 a84;             // ring modulus
    u32 a88;             // ring index
    u32 a8C;             // ring end
    ListHdr list90;      // +0x90 list
    u8 padA8[0xBC - 0xA8];
    void* aBC;           // +0xBC
};

struct Game28B0 { u8 pad[0x80]; u8 flag80; u8 pad81[0x180 - 0x81]; s32 mode; };

typedef void (*Fn1)(void*);
typedef void (*Fn2)(void*, void*);
typedef void (*Dtor)(void*, s32);
typedef void (*ListFn)(void*, void*);

static inline void vcall1(void* o, u32 off) {
    ((Fn1)(*(void**)((u8*)*(void**)o + off)))(o);
}

static inline void vcall2(void* o, u32 off, void* a) {
    ((Fn2)(*(void**)((u8*)*(void**)o + off)))(o, a);
}

// Object whose vtable is at +4 (the Item layout used by the other units).
static inline void vcall1At4(void* o, u32 off) {
    ((Fn1)(*(void**)((u8*)*(void**)((u8*)o + 4) + off)))(o);
}

extern "C" {
void fn_1_A1F6C(void* self, s32 flag);
void fn_1_DC7C(void);
void fn_1_39218(void* obj);
void fn_1_1F2880(void);
void fn_1_4D9E4(void);
void fn_1_4DA54(void);
void fn_1_1DCFE8(void);
void fn_1_1DC678(void);
void fn_1_E2E68(void* self, s32 mode);
void fn_1_5194C(void* self);
void fn_1_10B60(void* obj);
void fn_1_AB974(void* obj);
void fn_1_E4AC0(void* self, s32 flag);
void fn_1_10FC20(void* self, s32 flag);
void fn_1_4FF20(void* self, s32 flag);
void fn_1_113A0(void* obj);
void fn_1_11510(void* obj);
void fn_1_106C8(void* obj);
void fn_1_103B9C(void* obj);
void fn_1_103174(void* obj);
void fn_1_69170(void* obj, s32 flag);
void fn_1_105E4(void* obj);
void fn_1_1D634C(void);
void fn_1_4E088(void* out, void* list);
void fn_1_1B804(void* out, void* list);
void fn_1_4D9D8(void* out, void* list);
void fn_1_4D9CC(void* out, void* list);
void fn_80006E00(void* p);

extern Game28B0* lbl_1_bss_28B0;
extern void* lbl_1_bss_23B84;
extern void* lbl_1_bss_3A794;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_1330C;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_2B3D4;
extern void* lbl_1_bss_B834;
extern u8 lbl_1_bss_5F628;
extern u8 lbl_1_bss_5A1F0;
extern u8 lbl_1_bss_5551C;
extern u8 lbl_1_bss_5EB50;
extern u8 lbl_1_bss_5A1E8;
extern u8 lbl_1_bss_59A58;
extern u8 lbl_1_bss_5F8F8;
extern u8 lbl_1_bss_5F659;
extern u8 lbl_1_data_2EAD8;
extern u8 lbl_1_data_2EEC0;
}

// Unlink n and append it before the tail; the tail pointer moves to n.
static void moveToTail(ListHdr* L, ListNode* n) {
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = L->tail;
    n->prev = L->tail->prev;
    L->tail->prev->next = n;
    L->tail->prev = n;
    L->tail = n;
    L->count -= 1;
}

// Walks the list from begin() to end(); each node is moved to the tail.
static void drainList(ListHdr* L, ListFn begin, ListFn end) {
    ListNode* cur;
    ListNode* last;
    begin(&cur, L);
    for (;;) {
        end(&last, L);
        if (cur == last) {
            break;
        }
        ListNode* next = cur->next;
        if (cur == L->head) {
            L->head = next;
        }
        moveToTail(L, cur);
        cur = next;
    }
}

// Destroys the object held in a global: dtor(obj, -1), then the object's
// allocator frees it (vtbl 0x2C). The global is cleared last.
static void releaseGlobal(void** slot, Dtor dtor) {
    void* obj = *slot;
    void* alloc = *(void**)obj;
    dtor(obj, -1);
    vcall2(alloc, 0x2C, *slot);
    *slot = 0;
}

extern "C" void* fn_1_4DAC4(void* selfp, s16 freeSelf) {
    Owner* self = (Owner*)selfp;
    if (self == 0) {
        return selfp;
    }

    vcall2(self->aBC, 0x8, (void*)-1);
    vcall2(self->a0, 0x2C, self->aBC);

    lbl_1_data_2EAD8 = 1;
    lbl_1_bss_5F628 = 0;
    lbl_1_bss_5A1F0 = 0;
    lbl_1_bss_5551C = 0;
    lbl_1_bss_5EB50 = 0;
    lbl_1_bss_5A1E8 = 0;
    lbl_1_data_2EEC0 = 0;
    lbl_1_bss_59A58 = 0;
    lbl_1_bss_5F8F8 = 0;
    lbl_1_bss_5F659 = 0;

    if (lbl_1_bss_28B0->flag80 == 0 && lbl_1_bss_23B84 != 0) {
        releaseGlobal(&lbl_1_bss_23B84, fn_1_A1F6C);
    }
    if (lbl_1_bss_28B0->mode == 1) {
        fn_1_DC7C();
    }
    fn_1_39218(lbl_1_bss_B834);
    fn_1_1F2880();
    vcall1(self->aC, 0xC);
    vcall1(self->a10, 0xC);
    fn_1_4D9E4();
    fn_1_4DA54();
    fn_1_1DCFE8();
    fn_1_1DC678();
    releaseGlobal(&lbl_1_bss_3A794, fn_1_E2E68);

    for (s32 i = 0; i < 4; i++) {
        fn_1_5194C(*(void**)((u8*)self + 0x2C + i * 0x14));
        fn_1_10B60(lbl_1_bss_4604);
    }

    fn_1_AB974(lbl_1_bss_2B3D4);
    releaseGlobal(&lbl_1_bss_3AEC0, fn_1_E4AC0);
    releaseGlobal(&lbl_1_bss_46584, fn_1_10FC20);
    releaseGlobal(&lbl_1_bss_1330C, fn_1_4FF20);
    fn_1_113A0(lbl_1_bss_4604);
    fn_1_11510(lbl_1_bss_4604);
    fn_1_106C8(lbl_1_bss_4604);
    vcall1At4(self->a8, 0xC);

    // Holder at +4: its ListHdr (at its +4) is drained, then both are freed.
    void* holder = self->a4;
    if (holder != 0) {
        ListHdr* L = *(ListHdr**)((u8*)holder + 4);
        if (L != 0) {
            drainList(L, fn_1_4E088, fn_1_1B804);
            vcall2(L->alloc, 0x2C, L->elem);
            vcall2(L->alloc, 0x2C, L);
        }
        vcall2(*(void**)holder, 0x2C, holder);
    }

    fn_1_103B9C(lbl_1_bss_43CDC);
    fn_1_103174(lbl_1_bss_43CDC);
    fn_1_69170(lbl_1_bss_16CB0, 2);
    fn_1_105E4(lbl_1_bss_4604);
    fn_1_1D634C();

    drainList(&self->list90, fn_1_4D9D8, fn_1_4D9CC);
    vcall2(self->list90.alloc, 0x2C, self->list90.elem);

    while (self->a88 != self->a8C) {
        self->a88 = (self->a88 + 1) % (u32)self->a84;
    }
    vcall2(self->a7C, 0x2C, self->a80);

    if (freeSelf > 0) {
        fn_80006E00(self);
    }
    return selfp;
}
