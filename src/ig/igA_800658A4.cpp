// Engine unit .text 0x800658A4..0x80065E48: three engine traversal helpers
// (fn_800658A4 merges two name-driven sub-objects into self's children,
// fn_80065B84 rebuilds the default object graph, fn_80065DAC resolves a name
// and finalises the object). Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233818;
extern void* lbl_80233368;
extern void* lbl_802337FC;
extern void* lbl_80233850;
extern void* lbl_80233838;
extern char lbl_801FBBF8[];
extern char lbl_801FBC14[];
extern char lbl_801FBC48[];

void* fn_80056AE8(void* name);
void* fn_80056B18(void* name);
void* fn_80056674(void* reg, void* idx);
void* fn_80056688(void* reg, void* idx);
void* fn_800561AC(void* reg);
igU8 fn_8005A5AC(void* obj, void* name);
void* fn_8002ACB4(void* self, igU32 i);
void fn_8002AD30(void* self, void** a, void** b);
void fn_8002B0BC(void* self, void* obj);
void* fn_8002B8F0(void* self, void* name);
void fn_80055178(void* a, void* b, void* c);
void fn_8005D484(void* a, void* b, void* c);
void fn_8005BE88(void* a, void* b);
void fn_800648F4(void** out, void* self, char* name);
}

static inline void keepRef(igObject* p) {
    if (p)
        p->addRef();
}

static inline void dropRef(igObject* p) {
    if (p)
        p->release();
}

static inline void* slot4C(void* o) {
    return ((void* (*)(void*))((void**)*(void**)o)[19])(o);
}

extern "C" void fn_800658A4(void* self, void* a1, void* a2) {
    if (!self)
        return;
    void* n1 = fn_80056AE8(a1);
    void* n2 = fn_80056AE8(a2);
    if (!n1)
        return;
    igU32 count = *(igU32*)((char*)self + 8);
    for (igU32 i = 0; i < count; i++) {
        void* o = fn_8002ACB4(self, i);
        if (!o || !fn_8005A5AC(o, lbl_80233818))
            continue;
        if (!fn_8005A5AC(*(void**)((char*)o + 0x18), n1))
            continue;
        if (!n2)
            return;
        igObject* ref14 = (igObject*)*(void**)((char*)o + 0x18);
        keepRef(ref14);
        igObject* ref10 = (igObject*)fn_800561AC(n2);
        keepRef(ref10);
        dropRef(ref10);
        void* hi = fn_80056B18(n1);
        void* lo = fn_80056B18(lbl_802337FC);
        while ((igS32)lo < (igS32)hi) {
            void* e = fn_80056674(n1, lo);
            void* f = fn_80056688(n2, *(void**)((char*)e + 0xC));
            if (f) {
                if (fn_8005A5AC(f, slot4C(e))) {
                    char* base = (char*)ref10 + *(igU32*)((char*)f + 8);
                    fn_80055178(e, base - *(igU32*)((char*)e + 8), &ref14);
                }
            }
            lo = (char*)lo + 1;
        }
        igObject* ref0C = ref14;
        keepRef(ref0C);
        igObject* ref08 = ref10;
        keepRef(ref08);
        fn_8002AD30(self, (void**)&ref0C, (void**)&ref08);
        dropRef(ref08);
        dropRef(ref0C);
        if (fn_8005A5AC(ref10, lbl_80233368))
            fn_8002B0BC(self, ref10);
        dropRef(ref10);
        dropRef(ref14);
    }
}

extern "C" void fn_80065B84(void* self) {
    if (!self)
        return;
    char* base = lbl_801FBBF8;
    void* n = fn_80056AE8(base + 0xC);
    if (!n)
        return;
    void* o = fn_8002B8F0(self, base + 0x14);
    if (!o)
        return;
    if (!fn_8005A5AC(o, n))
        return;
    void* q = fn_80056AE8(base + 0x1C);
    if (!q)
        return;
    igObject* ref8 = (igObject*)fn_800561AC(q);
    if (ref8)
        ref8->addRef();
    if (ref8)
        ref8->release();
    void* r1 = slot4C(ref8);
    void* a = fn_80056688(r1, base + 0x28);
    if (a && fn_8005A5AC(a, lbl_80233850))
        ;
    else
        a = 0;
    fn_8005D484(a, ref8, o);
    void* r2 = slot4C(ref8);
    void* b = fn_80056688(r2, base + 0x34);
    if (b && fn_8005A5AC(b, lbl_80233850))
        ;
    else
        b = 0;
    void* r3 = slot4C(ref8);
    void* c = fn_80056688(r3, base + 0x40);
    if (c && fn_8005A5AC(c, lbl_80233850))
        ;
    else
        c = 0;
    void* d = *(void**)((char*)ref8 + *(igU32*)((char*)c + 8));
    if (d && fn_8005A5AC(d, lbl_80233838))
        ;
    else
        d = 0;
    if (d)
        fn_8005BE88(d, o);
    fn_8005D484(b, ref8, 0);
    fn_8002B0BC(self, ref8);
    if (ref8)
        ref8->release();
}

extern "C" void fn_80065DAC(void* self, void* name) {
    if (!*(igU8*)((char*)self + 0x24))
        return;
    igObject* ref;
    fn_800648F4((void**)&ref, self, (char*)name);
    if (ref)
        ref->release();
    if (!ref)
        return;
    fn_800658A4(ref, lbl_801FBC48, lbl_801FBC14);
    fn_80065B84(ref);
    *(igU8*)((char*)ref + 0x2E) = 1;
}
