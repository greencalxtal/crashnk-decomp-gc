// main_rel unit .text 0x780B4-0x786A8 (fn_1_780B4, fn_1_7865C)
//
// fn_1_780B4 sorts the object's three node lists (A, B, C) against a
// threshold and moves nodes between them: it unlinks each node, relinks it at
// the tail or head of a list and updates the list counts. The final pass
// assigns a float at +0x1F4 of each node's object, interpolating between the
// two endpoints at +0x34..+0x40 with the value from fn_1_7C768.
// fn_1_7865C returns the index of the object's class, or 0 for none.
//
// Equivalent, not matching: the list operations are written as the retail
// word-by-word stores, in the retail order.
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define W(p, o) (*(s32*)((char*)(p) + (o)))
#define U(p, o) (*(u32*)((char*)(p) + (o)))
#define F(p, o) (*(f32*)((char*)(p) + (o)))

extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_1E0A4;

extern "C" void* fn_1_786A8(void* self);
extern "C" s32 fn_1_57480(void* self);
extern "C" f32 fn_1_57534(void* o);
extern "C" s32 fn_1_57474(void* o);
extern "C" void fn_1_77848(void* out, void* list);  // end iterator, hidden return
extern "C" void fn_1_77854(void* out, void* list);  // begin iterator, hidden return
extern "C" f32 fn_1_7C768(void* v);
extern "C" s32 fn_1_7865C(void* self);

static void* list_begin(void* l) { void* it; fn_1_77854(&it, l); return it; }
static void* list_end(void* l) { void* it; fn_1_77848(&it, l); return it; }

// Unlink n from L and relink it before L's tail node; L loses one. Returns n's old next.
static void* move_to_tail(void* L, void* n) {
    void* next = P(n, 0);
    if (n == P(L, 8)) P(L, 8) = next;
    P(P(n, 0), 4) = P(n, 4);
    P(P(n, 4), 0) = P(n, 0);
    void* T = P(L, 0xC);
    P(n, 0) = T;
    P(n, 4) = P(T, 4);
    P(P(T, 4), 0) = n;
    P(T, 4) = n;
    P(L, 0xC) = n;
    W(L, 0x14) -= 1;
    return next;
}

// Take L's tail node T, give it cur's object and link it at L's head; L gains one.
static void tail_to_head(void* L, void* cur) {
    void* T = P(L, 0xC);
    P(L, 0xC) = P(T, 0);
    P(P(L, 0xC), 4) = P(T, 4);
    void* last = P(L, 0xC);
    P(P(last, 4), 0) = last;
    P(T, 8) = P(cur, 8);
    P(T, 0) = P(L, 8);
    P(T, 4) = P(P(L, 8), 4);
    P(P(P(L, 8), 4), 0) = T;
    P(P(L, 8), 4) = T;
    P(L, 8) = T;
    W(L, 0x14) += 1;
}

extern "C" void fn_1_780B4(void* self, void* A, void* B, void* C) {
    void* r26 = fn_1_786A8(self);
    if (r26 != 0) {
        s32 r31 = W(lbl_1_bss_27C0, 0x4C);
        if (!(r31 > fn_1_57480(r26))) {
            if (F(self, 0x44) <= fn_1_57534(r26)) {
                W(self, 0x14) = W(self, 0x14) + 0x3D0900;
                void* it = list_begin(B);
                while (it != list_end(B)) it = move_to_tail(B, it);
                it = list_begin(C);
                while (it != list_end(C)) it = move_to_tail(C, it);
                it = list_begin(A);
                while (it != list_end(A)) {
                    if (U(P(it, 8), 0x158) == 0) {
                        tail_to_head(B, it);
                        F(P(it, 8), 0x1F4) = F(self, 0x48);
                    }
                    it = P(it, 0);
                }
                return;
            }
        }
    }

    W(self, 0x14) = W(self, 0x14) + W(self, 0x1C);
    void* it = list_begin(B);
    while (it != list_end(B)) it = move_to_tail(B, it);
    it = list_begin(C);
    while (it != list_end(C)) it = move_to_tail(C, it);

    s32 r31 = fn_1_7865C(self);
    f32 t = fn_1_7C768(lbl_1_bss_1E0A4);
    f32 x0 = F(self, 0x34);
    f32 dx = F(self, 0x38) - x0;
    f32 y0 = F(self, 0x3C);
    f32 dy = F(self, 0x40) - y0;
    f32 f31 = t * dx + x0;
    f32 f30 = t * dy + y0;

    void* cur = list_begin(A);
    while (cur != list_end(A)) {
        if (U(P(cur, 8), 0x158) == 0) {
            s32 ret = fn_1_57474(P(cur, 8));
            if (ret < r31) {
                tail_to_head(B, cur);
                F(P(cur, 8), 0x1F4) = f31;
            } else {
                tail_to_head(C, cur);
                F(P(cur, 8), 0x1F4) = f30;
            }
        }
        cur = P(cur, 0);
    }
}

extern "C" s32 fn_1_7865C(void* self) {
    s32 r31 = 9;
    void* t = fn_1_786A8(self);
    if (t != 0) r31 = fn_1_57474(t);
    if (r31 > 8) r31 = 0;
    return r31;
}
