// REL unit .text 0x58268..0x59508 (unidentified race code): two thunks, a
// setup that builds the object's widget set (fn_1_58278), a flag setter
// (fn_1_58740) and the race object constructor (fn_1_58768).
// Every offset and call argument was read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_058268.s).
//
// EQUIVALENT, not matching: same calls, stores and control flow; r5..r10 of
// calls whose callee prototype is unknown are not reproduced where retail
// passes stale registers.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
// virtual call: slot at byte offset off of the vtable at obj+0
#define VT(o, off) ((*(void***)(o))[(off) >> 2])
#define VC1(o, off, a) ((void (*)(void*, s32))VT(o, off))(o, a)
#define VC2(o, off, a, b) ((void (*)(void*, s32, s32))VT(o, off))(o, a, b)
#define REL(x)                                \
    do {                                      \
        void* _o = (x);                       \
        if (_o != 0) {                        \
            W(_o, 4) = W(_o, 4) - 1;          \
            if ((W(_o, 4) & 0x7FFFFF) == 0) { \
                fn_800590E4(_o);              \
            }                                 \
        }                                     \
    } while (0)

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    void* val;   // 0x8
};
struct List {
    void** owner;  // 0x0 (vtable slot 0x1C allocates)
    Node* store;   // 0x4
    Node* head;    // 0x8
    Node* free;    // 0xC
    Node* sent;    // 0x10
    s32 size;      // 0x14
    s32 cap;       // 0x18
};
struct Spawn {  // fn_1_58278 / fn_1_1DC70C parameter block
    void* obj;  // 0x0
    void* a;    // 0x4
    void* b;    // 0x8
    void* c;    // 0xC
    void* d;    // 0x10
    u32 flags;  // 0x14
    u32 mask;   // 0x18
};
struct Fx {  // fn_1_1DE2B8 parameter block (0x2C bytes)
    void* obj;  // 0x0
    s32 n;      // 0x4
    f32 f[7];   // 0x8
    s32 a;      // 0x24
    s32 b;      // 0x28
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern List* lbl_1_bss_14254;
extern s32 lbl_1_bss_14248[];
extern s32 lbl_1_bss_16CB0;
extern s32 lbl_1_bss_1330C;
extern s32 lbl_802408D8;
extern s32 lbl_802420A0;
extern u8 lbl_1_data_CC8C[];
extern u8 lbl_1_data_CC9C[];
extern u8 lbl_1_data_B318[];
extern const f32 lbl_1_rodata_1468C;
extern const f32 lbl_1_rodata_14688;
extern const f32 lbl_1_rodata_14690;
extern const f32 lbl_1_rodata_14694;
extern const f32 lbl_1_rodata_14698;
extern const f32 lbl_1_rodata_1469C;
extern const f32 lbl_1_rodata_146A0;
extern const f32 lbl_1_rodata_146A4;
extern const f32 lbl_1_rodata_146A8;
extern const f32 lbl_1_rodata_146AC;
extern const f32 lbl_1_rodata_146B0;

void fn_1_5821C(void* p, void*);
void fn_1_57614(void* p, void*);
void fn_1_59508(void* p);
void fn_1_5950C(void* p);
void fn_800590E4(void*);
void* fn_800F5AD0(s32 a);
void* fn_1_1F71A8(s32 a);
u32 fn_1_1DC6FC();
void* fn_80089F80(s32 a);
void* fn_80089144(s32 a);
void* fn_800924F0(s32 a);
void* fn_8008BA80(s32 a);
void* fn_8009ACD8(s32 a);
void* fn_8008CC54(s32 a);
void* fn_8008C8E0(s32 a);
void* fn_80098284(s32 a);
void fn_8005B9F8(void* a, void* b);
void fn_80112E94(void* a, void* b);
void fn_80007024(void* p, void* fn, s32 a, s32 b, s32 c);
void fn_1_1061B0(void* dst, void* name, f32 a, f32 b, f32 c);
void* fn_1_5FDA8(s32 id);
void* fn_1_59A10(s32 id);
void* fn_1_59C14(void*);
void* fn_1_59CFC(s32 kind);
s32 fn_1_59B08(s32 id);
u8 fn_1_59D80(void* self);
int sprintf(char* dst, const char* fmt, ...);
void** fn_1_68E30(s32 mgr, char* name, s32 flag);
void fn_1_60F48(void* self, void* child, s32 flag);
void* fn_1_6C3DC(void* obj, s32 flag);
void fn_1_6C43C(void* obj, s32 flag);
void fn_1_6C160(void* obj, s32 a, s32 b);
u8 fn_8005A5AC(void* obj, s32 v);
void fn_8012DCE0(void* obj);
void fn_8012DC28(void* obj, s32 v);
void fn_1_E340(Node** dst, List* src);
void fn_1_1F9D8(Node** dst, List* src);
void* fn_1_4FFD8(s32 a, s32 b, f32 f1, f32 f2, f32 f3);
s32 fn_1_1DC70C(Spawn* sp, void* out);
s32 fn_1_1DC854(s32 a, s32 b, const f32* p5, const f32* p6, const f32* p7, s32 r8, s32 r9, s32 r10, f32 f1, f32 f2, f32 f3,
                f32 f4);
void fn_1_1DE2B8(s32 h, Fx* fx);
u8 fn_1_1DD040(s32 v);
}

extern "C" void fn_1_58268(void* self, void* a2) { fn_1_5821C((u8*)self - 0x30, a2); }

extern "C" void fn_1_58270(void* self, void* a2) { fn_1_57614((u8*)self - 0x30, a2); }

// Owning reference: retail keeps each one on the stack and releases it at scope end.
struct Ref {
    void* p;
    Ref(void* o) : p(o) {}
    ~Ref() { REL(p); }
    operator void*() const { return p; }
};

extern "C" s32 fn_1_58278(void* self) {
    s32 ctx = S(lbl_1_bss_730, 0x64);
    Ref a(fn_800F5AD0(ctx));
    Ref b(fn_1_1F71A8(ctx));
    u32 hi = fn_1_1DC6FC();

    if (!(W(self, 0x14) & 0x20) || (((W(self, 0x18) >> 5) & 1) != 1)) {
        Ref t(fn_80089F80(ctx));
        VC1(t.p, 0x74, 1);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 0x40) || ((W(self, 0x18) >> 6) & 1)) {
        Ref t(fn_80089144(ctx));
        VC1(t.p, 0x74, 4);
        VC1(t.p, 0x78, 5);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 2) || ((W(self, 0x18) >> 1) & 1)) {
        Ref t(fn_800924F0(ctx));
        VC1(t.p, 0x74, 0);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 0x10) || ((W(self, 0x18) >> 4) & 1)) {
        Ref t(fn_8008BA80(ctx));
        VC1(t.p, 0x78, 0);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 1) || ((W(self, 0x18) & 1) != 1) || (hi == 0)) {
        Ref t(fn_8009ACD8(ctx));
        VC1(t.p, 0x58, 0);
        VC1(t.p, 0x74, hi != 0);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 4) || ((W(self, 0x18) >> 2) & 1)) {
        Ref t(fn_8008CC54(ctx));
        VC1(t.p, 0x74, 0);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    if (!(W(self, 0x14) & 8) || (((W(self, 0x18) >> 3) & 1) != 1)) {
        Ref t(fn_8008C8E0(ctx));
        VC1(t.p, 0x74, 1);
        fn_8005B9F8(P(a.p, 0x20), t);
    }
    Ref t(fn_80098284(ctx));
    VC1(t.p, 0x58, 0);
    VC1(t.p, 0x78, hi);
    fn_8005B9F8(P(a.p, 0x20), t);
    P(self, 0x10) = t;
    VC2(a.p, 0x64, 0x40, 1);
    fn_80112E94(P(self, 0), a);
    fn_80112E94(a, b);
    P(self, 0xC) = b;
    P(self, 0) = P(self, 0xC);
    return 1;
}

extern "C" void fn_1_58740(void* self, u32 mask, u8 on) {
    if (on != 0) {
        W(self, 0x14) = W(self, 0x14) | mask;
        return;
    }
    W(self, 0x14) = W(self, 0x14) & ~mask;
}

#define G(off) ((void*)(lbl_1_data_B318 + (off)))
#define FA(o, n) fn_1_1061B0((u8*)self + (o), G(n), lbl_1_rodata_14694, lbl_1_rodata_14698, lbl_1_rodata_1469C)
#define FC(o, n) fn_1_1061B0((u8*)self + (o), G(n), lbl_1_rodata_14690, lbl_1_rodata_14690, lbl_1_rodata_14690)

extern "C" void* fn_1_58768(void* self, void** heap, void* arg2, u8 id) {
    char nameA[0x40];  // sp 0xA0
    char nameB[0x40];  // sp 0xE0
    char nameC[0x40];  // sp 0x120
    char nameD[0x40];  // sp 0x60
    Spawn sp;
    Fx fx;
    u8 used[8];
    Node* it;
    Node* end;
    f32 zero = lbl_1_rodata_1468C;
    s32 i;

    P(self, 0) = heap;
    P(self, 4) = lbl_1_data_CC9C;
    P(self, 8) = arg2;
    B(self, 0xC) = id;
    S(self, 0x10) = 4;
    P(self, 4) = lbl_1_data_CC8C;
    S(self, 0x50) = 0;
    S(self, 0x54) = 0;
    F(self, 0x58) = lbl_1_rodata_14688;
    F(self, 0x5C) = lbl_1_rodata_14688;
    F(self, 0x60) = lbl_1_rodata_14688;
    F(self, 0x64) = zero;
    F(self, 0x68) = zero;
    F(self, 0x6C) = lbl_1_rodata_14690;
    F(self, 0x70) = zero;
    F(self, 0x74) = zero;
    F(self, 0x78) = zero;
    F(self, 0x7C) = zero;
    F(self, 0x80) = zero;
    B(self, 0x84) = 0;
    fn_80007024((u8*)self + 0x8C, (void*)fn_1_5950C, 0, 0x20, 0x40);
    F(self, 0x8A4) = lbl_1_rodata_1468C;
    F(self, 0x8A0) = lbl_1_rodata_1468C;
    F(self, 0x89C) = lbl_1_rodata_1468C;
    F(self, 0x898) = lbl_1_rodata_1468C;
    F(self, 0x894) = lbl_1_rodata_1468C;
    B(self, 0x8AC) = 0;
    B(self, 0x8AB) = 0;
    B(self, 0x8AA) = 0;
    B(self, 0x8A9) = 0;
    B(self, 0x8A8) = 0;
    B(self, 0x8AF) = 0;
    B(self, 0x8AE) = 0;
    B(self, 0x8AD) = 0;
    S(self, 0x8B0) = -1;
    F(self, 0x8C4) = lbl_1_rodata_1468C;
    F(self, 0x8C0) = lbl_1_rodata_1468C;
    F(self, 0x8BC) = lbl_1_rodata_1468C;
    F(self, 0x8B8) = lbl_1_rodata_1468C;
    F(self, 0x8B4) = lbl_1_rodata_1468C;
    B(self, 0x8CC) = 0;
    B(self, 0x8CB) = 0;
    B(self, 0x8CA) = 0;
    B(self, 0x8C9) = 0;
    B(self, 0x8C8) = 0;
    B(self, 0x8CF) = 0;
    B(self, 0x8CE) = 0;
    B(self, 0x8CD) = 0;
    F(self, 0x8E0) = lbl_1_rodata_1468C;
    B(self, 0x8E4) = 0;
    B(self, 0x8E5) = 0;
    B(self, 0x8E6) = 0;
    B(self, 0x8E7) = 0;
    S(self, 0x900) = 0;
    S(self, 0x908) = -1;
    S(self, 0x90C) = 0;
    B(self, 0x914) = 0;
    fn_80007024((u8*)self + 0x920, (void*)fn_1_59508, 0, 0x1C, 2);
    B(self, 0x960) = 0;
    F(self, 0x964) = lbl_1_rodata_1468C;

    fn_1_1061B0((u8*)self + 0x968, fn_1_5FDA8(id), lbl_1_rodata_14694, lbl_1_rodata_14698, lbl_1_rodata_1469C);
    FA(0x98C, 0x174);
    FA(0x9B0, 0x188);
    fn_1_1061B0((u8*)self + 0x9D4, G(0x1A0), lbl_1_rodata_14694, lbl_1_rodata_14698, lbl_1_rodata_146A0);
    FA(0x9F8, 0x1B4);
    FA(0xA1C, 0x1C8);
    FA(0xA40, 0x1DC);
    FA(0xA64, 0x1F0);
    FA(0xA88, 0x204);
    FA(0xAAC, 0x218);
    FA(0xAD0, 0x22C);
    FA(0xAF4, 0x240);
    FA(0xB18, 0x254);
    FA(0xB3C, 0x268);
    FA(0xB60, 0x27C);
    FA(0xB84, 0x290);
    FC(0xBA8, 0x2A4);
    FA(0xBCC, 0x2B8);
    FA(0xBF0, 0x2C4);
    FC(0xC14, 0x2D8);

    B(self, 0xC38) = 0;
    P(self, 0xC44) = G(0xFC);
    S(self, 0xC48) = 6;
    B(self, 0xC4C) = 0;
    P(self, 0xC58) = G(0x144);
    S(self, 0xC5C) = 4;
    S(self, 0xC60) = 0;
    S(self, 0xC64) = 0;
    S(self, 0xC68) = 0;
    B(self, 0xC6C) = 0;
    S(self, 0xC70) = 0;
    B(self, 0xC74) = 0;
    B(self, 0xC7C) = 0;
    B(self, 0xC7D) = 0;
    B(self, 0xC7E) = 0;
    B(self, 0xC7F) = 0;
    B(self, 0xC80) = 0;
    B(self, 0xC81) = 0;
    B(self, 0xC82) = 0;
    S(self, 0xC84) = 0;
    B(self, 0xC8C) = 0;
    S(self, 0xC90) = 0;
    S(self, 0xC94) = 0;
    S(self, 0xC98) = 6;
    B(self, 0xCA0) = 0;
    B(self, 0xCA1) = 0;
    B(self, 0xCA2) = 0;
    FA(0xCA4, 0x2F0);
    B(self, 0xCC8) = 0;
    S(self, 0xCCC) = 0;
    S(self, 0xCD0) = 0;
    S(self, 0xCD4) = -1;
    FC(0xCE0, 0x304);
    B(self, 0xD04) = 0;
    B(self, 0xD05) = 0;
    S(self, 0xD08) = 0x4E20;
    S(self, 0xD0C) = 0;
    S(self, 0xD10) = -1;
    S(self, 0xD14) = 0;
    S(self, 0xD18) = 0x2AF8;
    S(self, 0xD1C) = 0;
    S(self, 0x48) = 0;
    S(self, 0xC9C) = 0;

    if (lbl_1_bss_14254 == 0) {
        List* l = (List*)((void* (*)(void*, s32))VT(heap, 0x1C))(heap, 0x1C);
        if (l != 0) {
            l->owner = heap;
            l->cap = 8;
            l->size = 0;
            l->store = (Node*)((void* (*)(void*, s32))VT(l->owner, 0x1C))(l->owner, (l->cap + 2) * 0xC);
            l->sent = l->store;
            l->sent->next = l->sent;
            l->sent->prev = l->sent;
            l->head = l->sent;
            for (i = 1; (u32)i < (u32)(l->cap + 2); i++) {
                l->store[i].next = &l->store[i + 1];
                l->store[i].prev = &l->store[i - 1];
            }
            l->store[1].prev = &l->store[l->cap + 1];
            l->store[l->cap + 1].next = &l->store[1];
            l->free = &l->store[1];
        }
        lbl_1_bss_14254 = l;
        lbl_1_bss_14248[1] = 0xFFFF;
        lbl_1_bss_14248[2] = 0xFFFF;
    }

    sprintf(nameC, (const char*)G(0x310), fn_1_59C14(fn_1_59A10(id)));
    sprintf(nameA, (const char*)G(0x31C));
    s32 kind = fn_1_59B08(id);
    if (kind != 4) {
        sprintf(nameB, (const char*)G(0x32C), fn_1_59CFC(kind));
    } else {
        s32 v = S(lbl_1_bss_28B0, 0x17C);
        const char* s;
        if (v < 8) {
            if (v < 5) {
                s = v < 2 ? (const char*)G(0x374) : (const char*)G(0x338);
            } else {
                s = (const char*)G(0x344);
            }
        } else if (v < 0xE) {
            if (v < 0xB) {
                s = (const char*)G(0x35C);
                if (B(self, 0xC) == 0x13) {
                    s = (const char*)G(0x350);
                }
            } else {
                s = (const char*)G(0x368);
            }
        } else {
            s = (const char*)G(0x374);
        }
        sprintf(nameB, (const char*)G(0x32C), s);
    }
    sprintf(nameD, (const char*)G(0x380));

    P(self, 0x3C) = fn_1_68E30(lbl_1_bss_16CB0, nameA, 0);
    P(self, 0x38) = fn_1_68E30(lbl_1_bss_16CB0, nameC, 1);
    B(*(void**)P(self, 0x38), 0xFA) = 0;
    P(self, 0x44) = fn_1_68E30(lbl_1_bss_16CB0, (char*)G(0x398), 1);
    B(*(void**)P(self, 0x44), 0xFA) = 0;
    fn_1_60F48(self, P(self, 0x44), 0);

    if ((u8)(id - 0x17) <= 2 || id == 0x1A) {
        void* o;
        P(self, 0x40) = 0;
        o = fn_1_6C3DC(P(self, 0x38), 1);
        if (o != 0 && fn_8005A5AC(o, lbl_802420A0) != 0) {
        } else {
            o = 0;
        }
        if (o != 0) {
            fn_8012DCE0(o);
            fn_8012DC28(o, 1);
        }
    } else {
        P(self, 0x40) = fn_1_68E30(lbl_1_bss_16CB0, nameB, 1);
        B(*(void**)P(self, 0x40), 0xFA) = 0;
    }
    fn_1_60F48(self, P(self, 0x38), 0);
    if (P(self, 0x40) != 0) {
        fn_1_60F48(self, P(self, 0x40), 0);
    }
    if (fn_1_59D80(self) != 0) {
        P(self, 0x4C) = 0;
    } else {
        P(self, 0x4C) = fn_1_68E30(lbl_1_bss_16CB0, nameD, 1);
        fn_1_6C43C(P(self, 0x4C), 1);
        fn_1_60F48(self, P(self, 0x4C), 0);
    }

    for (i = 0; i < 8; i++) {
        used[i] = 0;
    }
    fn_1_E340(&it, lbl_1_bss_14254);
    for (;;) {
        fn_1_1F9D8(&end, lbl_1_bss_14254);
        if (it == end) {
            break;
        }
        void* o = it->val;
        it = it->next;
        used[S(o, 0x900)] = 1;
    }
    S(self, 0x900) = -1;
    for (i = 0; i < 8; i++) {
        if (used[i] == 0) {
            S(self, 0x900) = i;
            break;
        }
    }

    {
        List* l = lbl_1_bss_14254;
        Node* n = l->free;
        l->free = n->next;
        l->free->prev = n->prev;
        l->free->prev->next = l->free;
        n->val = self;
        n->next = l->head;
        n->prev = l->head->prev;
        l->head->prev->next = n;
        l->head->prev = n;
        l->head = n;
        l->size = l->size + 1;
    }

    F(self, 0x8EC) = lbl_1_rodata_1468C;
    F(self, 0x8E8) = lbl_1_rodata_1468C;
    F(self, 0x8F8) = lbl_1_rodata_1468C;
    F(self, 0x8FC) = lbl_1_rodata_146A4;
    F(self, 0x8F0) = lbl_1_rodata_146A8;
    F(self, 0x8F4) = lbl_1_rodata_146AC;
    P(self, 0x904) = fn_1_4FFD8(lbl_1_bss_1330C, S(self, 0x900), lbl_1_rodata_146A8, lbl_1_rodata_146A4,
                                lbl_1_rodata_1468C);
    P(P(self, 0x904), 4) = self;
    W(P(self, 0x904), 8) = W(arg2, 0x88);

    s32 ctx = S(lbl_1_bss_730, 0x64);
    void* fxobj = fn_1_6C3DC(P(self, 0x44), 0);
    if (fxobj != 0 && fn_8005A5AC(fxobj, lbl_802408D8) != 0) {
    } else {
        fxobj = 0;
    }

    if (P(self, 0x40) != 0) {
        sp.obj = 0;
        sp.a = 0;
        sp.b = 0;
        sp.c = 0;
        sp.d = 0;
        sp.flags = 0;
        sp.mask = 0;
        sp.obj = fxobj;
        sp.flags = 0x7F;
        sp.mask = 0x29;
        fn_1_58278(&sp);
        for (i = 0; i < 2; i++) {
            sp.a = (u8*)self + 0x924 + i * 0x1C;
            sp.b = (u8*)self + 0x930 + i * 0x1C;
            S(self, 0x920 + i * 0x1C) = fn_1_1DC70C(&sp, sp.a);
        }
    }

    if (P(self, 0x40) != 0 && fn_1_1DD040(S(lbl_1_bss_28B0, 0x17C)) != 0) {
        fx.obj = 0;
        fx.a = 0;
        fx.b = 0;
        fx.n = 1;
        fx.f[0] = lbl_1_rodata_14690;
        fx.f[1] = lbl_1_rodata_14690;
        fx.f[2] = lbl_1_rodata_1468C;
        fx.f[6] = lbl_1_rodata_14690;
        fx.f[3] = lbl_1_rodata_14690;
        fx.f[4] = lbl_1_rodata_14690;
        fx.f[5] = lbl_1_rodata_14690;
        fx.obj = fxobj;
        fx.n = 0xA;
        fx.f[0] = lbl_1_rodata_146B0;
        fx.f[1] = lbl_1_rodata_14698;
        fx.f[2] = lbl_1_rodata_14690;
        fx.f[6] = lbl_1_rodata_14694;
        fx.a = 0x7F;
        fx.b = 0x29;
        S(self, 0x958) = fn_1_1DC854(ctx, 0x7F, &lbl_1_rodata_14694, &lbl_1_rodata_14698, &lbl_1_rodata_146B0, 0xA,
                                     1, 0, lbl_1_rodata_14698, lbl_1_rodata_146B0, lbl_1_rodata_1468C,
                                     lbl_1_rodata_14690);
        fn_1_1DE2B8(S(self, 0x958), &fx);
    } else {
        S(self, 0x958) = 0;
    }
    if (P(self, 0x40) != 0) {
        S(P(self, 0x40), 0x18) = -1;
        fn_1_6C160(P(self, 0x40), 0, 1);
    }
    return self;
}
