// REL unit .text 0x5950C..0x59B08 (unidentified race code): a small field
// reset (fn_1_5950C), the race object destructor (fn_1_59550) and a mode id
// lookup (fn_1_59A10).
// Every offset and call argument was read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_05950c.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_59550 has the same calls
// and control flow.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    void* val;   // 0x8
};
struct List {
    void** owner;  // 0x0 (vtable at +0, slot 0x2C frees)
    void* aux;     // 0x4
    Node* head;    // 0x8
    Node* tail;    // 0xC
    s32 pad;       // 0x10
    s32 size;      // 0x14
};

extern "C" {
extern void* lbl_1_bss_16CB0;
extern List* lbl_1_bss_14254;
extern s32 lbl_1_bss_43CDC;
extern s32 lbl_1_bss_12C5C;
extern u32 lbl_1_bss_1330C;
extern u8 lbl_1_data_CC8C[];
extern u8 lbl_1_data_CC9C[];

void fn_1_103308(s32 a, ...);
void fn_1_1DC76C(s32 a);
void fn_1_E340(Node** dst, List* src);
void fn_1_1F9D8(Node** dst, List* src);
void fn_800590E4(void*);
u8 fn_1_59D80(void* self);
void fn_1_69010(void* mgr, void* obj);
void fn_1_4F16C(s32 a, void* b);
void fn_1_50058(u32 a, void* b);
void* fn_1_1061FC(void* self, s16 flag);
void fn_80006E00(void* p);
}

extern "C" void fn_1_5950C(void* self) {
    f32 zero = 0.0f;
    *(f32*)((u8*)self + 0x14) = zero;
    *(f32*)((u8*)self + 0x10) = zero;
    *(f32*)((u8*)self + 0xC) = zero;
    *(f32*)((u8*)self + 0x8) = zero;
    *(f32*)((u8*)self + 0x4) = zero;
    *((u8*)self + 0x1C) = 0;
    *((u8*)self + 0x1B) = 0;
    *((u8*)self + 0x1A) = 0;
    *((u8*)self + 0x19) = 0;
    *((u8*)self + 0x18) = 0;
    *((u8*)self + 0x1F) = 0;
    *((u8*)self + 0x1E) = 0;
    *((u8*)self + 0x1D) = 0;
}

// Unlink n from the list and push it at the tail slot (list erase inlined).
static inline void unlink_push(List* l, Node* n) {
    if (n == l->head) {
        l->head = n->next;
    }
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = l->tail;
    n->prev = l->tail->prev;
    l->tail->prev->next = n;
    l->tail->prev = n;
    l->tail = n;
    l->size = l->size - 1;
}

extern "C" void* fn_1_59550(void* self, s16 flag) {
    if (self != 0) {
        P(self, 4) = lbl_1_data_CC8C;
        if (S(self, 0xCD4) != -1) {
            fn_1_103308(lbl_1_bss_43CDC, S(self, 0xCD4));
        }
        if (W(self, 0x40) != 0) {
            s32 i = 0;
            s32 off = 0;
            do {
                fn_1_1DC76C(S(self, off + 0x920));
                i++;
                off += 0x1C;
            } while (i < 2);
        }
        void* t = P(self, 0x958);
        if (t != 0) {
            W(t, 4) = W(t, 4) - 1;
            if ((W(t, 4) & 0x7FFFFF) == 0) {
                fn_800590E4(t);
            }
        }

        List* l = lbl_1_bss_14254;
        Node* it;
        Node* e;
        fn_1_E340(&it, l);
        for (;;) {
            fn_1_1F9D8(&e, l);
            if (it == e) {
                break;
            }
            if (it->val == self) {
                fn_1_1F9D8(&e, l);
                if (it != e) {
                    Node* n = it;
                    it = it->next;
                    unlink_push(l, n);
                }
            } else {
                it = it->next;
            }
        }

        l = lbl_1_bss_14254;
        if (l->size == 0) {
            if (l != 0) {
                fn_1_E340(&it, l);
                for (;;) {
                    fn_1_1F9D8(&e, l);
                    if (it == e) {
                        break;
                    }
                    fn_1_1F9D8(&e, l);
                    if (it != e) {
                        Node* n = it;
                        it = it->next;
                        unlink_push(l, n);
                    }
                }
                void** o = l->owner;
                ((void (*)(void*, void*))(*(void***)o)[0x2C / 4])(o, l->aux);
            }
            void** o = l->owner;
            ((void (*)(void*, void*))(*(void***)o)[0x2C / 4])(o, l);
            lbl_1_bss_14254 = 0;
        }

        if (fn_1_59D80(self) == 0) {
            fn_1_69010(lbl_1_bss_16CB0, P(self, 0x4C));
        }
        fn_1_69010(lbl_1_bss_16CB0, P(self, 0x44));
        fn_1_69010(lbl_1_bss_16CB0, P(self, 0x3C));
        fn_1_69010(lbl_1_bss_16CB0, P(self, 0x38));
        if (P(self, 0x40) != 0) {
            fn_1_69010(lbl_1_bss_16CB0, P(self, 0x40));
        }
        if (P(self, 0x48) != 0) {
            fn_1_69010(lbl_1_bss_16CB0, P(self, 0x48));
        }
        if (P(self, 0x50) != 0) {
            fn_1_69010(lbl_1_bss_16CB0, P(self, 0x50));
        }
        if (P(self, 0x54) != 0) {
            fn_1_69010(lbl_1_bss_16CB0, P(self, 0x54));
        }
        if (S(self, 0xC9C) > 0) {
            fn_1_4F16C(lbl_1_bss_12C5C, P(self, 0x38));
        }
        if (lbl_1_bss_1330C != 0) {
            fn_1_50058(lbl_1_bss_1330C, P(self, 0x900));
        }
        // Sub-object destructors (no delete), retail order.
        fn_1_1061FC((u8*)self + 0xCE0, -1);
        fn_1_1061FC((u8*)self + 0xCA4, -1);
        fn_1_1061FC((u8*)self + 0xC14, -1);
        fn_1_1061FC((u8*)self + 0xBF0, -1);
        fn_1_1061FC((u8*)self + 0xBCC, -1);
        fn_1_1061FC((u8*)self + 0xBA8, -1);
        fn_1_1061FC((u8*)self + 0xB84, -1);
        fn_1_1061FC((u8*)self + 0xB60, -1);
        fn_1_1061FC((u8*)self + 0xB3C, -1);
        fn_1_1061FC((u8*)self + 0xB18, -1);
        fn_1_1061FC((u8*)self + 0xAF4, -1);
        fn_1_1061FC((u8*)self + 0xAD0, -1);
        fn_1_1061FC((u8*)self + 0xAAC, -1);
        fn_1_1061FC((u8*)self + 0xA88, -1);
        fn_1_1061FC((u8*)self + 0xA64, -1);
        fn_1_1061FC((u8*)self + 0xA40, -1);
        fn_1_1061FC((u8*)self + 0xA1C, -1);
        fn_1_1061FC((u8*)self + 0x9F8, -1);
        fn_1_1061FC((u8*)self + 0x9D4, -1);
        fn_1_1061FC((u8*)self + 0x9B0, -1);
        fn_1_1061FC((u8*)self + 0x98C, -1);
        fn_1_1061FC((u8*)self + 0x968, -1);
        if (self != 0) {
            P(self, 4) = lbl_1_data_CC9C;
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_59A10(u32 index) {
    switch (index) {
    case 1:
        return 0;
    case 2:
        return 2;
    case 3:
        return 3;
    case 14:
        return 1;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 13:
        return 7;
    case 10:
        return 8;
    case 11:
        return 9;
    case 12:
        return 10;
    case 15:
        return 11;
    case 7:
        return 12;
    case 8:
        return 13;
    case 9:
        return 14;
    case 16:
        return 15;
    case 17:
        return 16;
    case 18:
        return 17;
    case 19:
        return 18;
    case 20:
        return 19;
    case 21:
        return 20;
    case 22:
        return 21;
    case 23:
        return 22;
    case 24:
        return 23;
    case 25:
        return 24;
    case 26:
        return 25;
    default:
        return 0;
    }
}
