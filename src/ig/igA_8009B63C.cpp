// Engine unit .text 0x8009B63C..0x8009BA2C: a refcounted global table
// (lbl_80239794) of per-index entries, its lazy initializer and the accessors
// that copy an entry's four floats to/from a node. The last function returns
// the table size.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU16 u16;
typedef igS16 s16;
typedef igS32 s32;
typedef igF32 f32;

#define VT(obj) (*(void***)(obj))

extern "C" {
extern s32 lbl_80239780;
extern void* lbl_80239794;
extern void fn_800282F4(void* obj, s32 n, s32 size);
extern s32 fn_8004E1C0(void);
extern void fn_80048270(void* field, s32 unused, s32 a, s32 b);
extern void* fn_80056674(s32 a, s32 b);
extern void fn_800566BC(s32 a, void* b, s32 c);
extern void fn_80056738(s32 a, void* b, void* c, void* d, s32 e);
extern s32 fn_80056B18(s32 a, void* b);
extern void fn_800590E4(void* obj);
extern void fn_8005B9F8(void* a, void* b);
extern void fn_80086E74(void* a, s16 b);
extern void fn_80086E7C(void* a);
extern void fn_8008BDE0(void* a, s32 b);
extern void* fn_800BA7F4(void);
extern void* fn_800BAB74(s32 a);
}

struct Node {
    void* vt;              // 0x00
    u8 _04[0x06];
    s16 f0A;               // 0x0A
    f32 f0C, f10, f14, f18; // 0x0C
    s32 f1C;               // 0x1C
};

struct Table {
    u8 _00[0x04];
    s32 ref;      // 0x04
    s32 f08;      // 0x08
    u8 _0C[0x04];
    void** f10;   // 0x10
};

struct InitData {
    u8 _00[0x0C];
    s32 f0C;
    u8 _10[0x08];
    s32 f18;
    s32 f1C;
    s32 f20;
};

extern InitData lbl_80204178;

extern "C" void fn_8009B63C(void) {
    s32 r30 = lbl_80239780;
    s32 r29 = fn_80056B18(lbl_80239780, &lbl_80204178);
    fn_800566BC(r30, &lbl_80204178.f0C, 1);
    fn_80048270((void*)fn_80056674(r30, r29), 0, 0, 0);
    fn_80056738(r30, &lbl_80204178.f18, &lbl_80204178.f1C,
                &lbl_80204178.f20, r29);
}

extern "C" void fn_8009B6CC(Node* self) {
    self->f0A = (s16)self->f1C;
}

extern "C" void fn_8009B6D8(Node* self, s16 v) {
    self->f1C = v;
    fn_80086E74(self, v);
}

extern "C" void fn_8009B700(Node* self) {
    fn_80086E7C(self);
    fn_80086E74(self, (s16)self->f1C);
}

extern "C" s32 fn_8009B73C(void) {
    return (s32)((Table*)lbl_80239794)->f10;
}

extern "C" s32 fn_8009B750(void) {
    return ((Table*)lbl_80239794)->f08;
}

extern "C" void fn_8009B764(Node* self, s32 arg) {
    u8 ok;
    if (((s32(*)(void*))VT(self)[0x88 / 4])(self) != -1) {
        ok = 1;
    } else {
        fn_8008BDE0(self, arg);
        ok = ((s32(*)(void*))VT(self)[0x88 / 4])(self) != -1;
    }
    if (ok) {
        Node* e = *((Node**)((char*)((Table*)lbl_80239794)->f10) +
                    self->f1C);
        self->f0C = e->f0C;
        self->f10 = e->f10;
        self->f14 = e->f14;
        self->f18 = e->f18;
    }
}

extern "C" void fn_8009B828(Node* self, s32 arg) {
    u8 ok;
    if (((s32(*)(void*))VT(self)[0x88 / 4])(self) != -1) {
        ok = 1;
    } else {
        fn_8008BDE0(self, arg);
        ok = ((s32(*)(void*))VT(self)[0x88 / 4])(self) != -1;
    }
    if (ok) {
        Node* e = *((Node**)((char*)((Table*)lbl_80239794)->f10) +
                    self->f1C);
        e->f0C = self->f0C;
        e->f10 = self->f10;
        e->f14 = self->f14;
        e->f18 = self->f18;
    }
}

extern "C" void fn_8009B8EC(void) {
    if (lbl_80239794 == 0) {
        s32 r31 = fn_8004E1C0();
        if (lbl_80239794 != 0) {
            Table* t = (Table*)lbl_80239794;
            t->ref--;
            if (!(t->ref & 0x7FFFFF))
                fn_800590E4(t);
        }
        lbl_80239794 = fn_800BAB74(r31);
        for (s32 i = 0; i < 0x80; i++) {
            void* h;
            fn_8004E1C0();
            h = fn_800BA7F4();
            fn_8005B9F8(lbl_80239794, h);
            if (h != 0) {
                s32* ref = (s32*)((char*)h + 4);
                *ref = *ref - 1;
                if (!(*ref & 0x7FFFFF))
                    fn_800590E4(h);
            }
        }
    }
}

extern "C" void fn_8009B9C8(void) {
    if (lbl_80239794 != 0) {
        Table* t = (Table*)lbl_80239794;
        t->ref--;
        if (!(t->ref & 0x7FFFFF))
            fn_800590E4(t);
        lbl_80239794 = 0;
    }
}

extern "C" s32 fn_8009BA24(void) {
    return 0x80;
}
