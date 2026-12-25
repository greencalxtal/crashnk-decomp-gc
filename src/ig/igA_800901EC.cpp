// Engine unit .text 0x800901EC..0x80090494: attribute class registration with
// nine fields, a submit that forwards the +0x0C handle, and a getter that
// stores a virtual method's returned word (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_80239490;
extern char lbl_80200F08[];
extern void* lbl_8023ADA8;
extern void* lbl_8023AB90;
extern void* lbl_80232B20;
extern void* lbl_80239990;
extern igContext* lbl_802329D0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
void fn_80031D30(void* field, const char* name);
void fn_800C84E8();
void fn_8008FE88();
void fn_800B3B88(void* arg, void* value);
}

/* A registered meta field: only the bytes this unit writes. */
struct Field {
    igU8 _00[0x34];
    void* _34;
    void* _38;
};

struct EObj : igObject {
    igU32 _08;
    igS32 _0C;
};

/* Return slot of the virtual method read by fn_80090450. */
struct Word {
    igU32 value;
};

typedef void (*FnWord)(Word*, void*);  // the result comes back through a hidden pointer

extern "C" void fn_800901EC() {
    igMetaObject* meta = lbl_80239490;
    char* base = lbl_80200F08;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x24, 9);
    Field* f = (Field*)fn_80056674(meta, n);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_8023ADA8;
    f = (Field*)fn_80056674(meta, n + 1);
    if (lbl_8023AB90 == 0)
        lbl_8023AB90 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_8023AB90;
    f = (Field*)fn_80056674(meta, n + 2);
    fn_80031D30(f, base + 0x118);
    f->_34 = (void*)fn_800C84E8;
    f = (Field*)fn_80056674(meta, n + 5);
    if (lbl_80232B20 == 0)
        lbl_80232B20 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_80232B20;
    f = (Field*)fn_80056674(meta, n + 7);
    if (lbl_80239990 == 0)
        lbl_80239990 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_80239990;
    f = (Field*)fn_80056674(meta, n + 8);
    if (lbl_80239990 == 0)
        lbl_80239990 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_80239990;
    fn_80056738(meta, base + 0xAC, base + 0xD0, base + 0xF4, n);
    *(void**)((char*)meta + 0x3C) = (void*)fn_8008FE88;
}

extern "C" void fn_80090418(EObj* self, void* arg) {
    void* value = (void*)self->_0C;
    fn_800B3B88(arg, &value);
}

extern "C" void fn_80090450(EObj* self, void* arg) {
    Word w;
    ((FnWord)VT(arg)[0x108 / 4])(&w, arg);
    self->_0C = w.value;
}
