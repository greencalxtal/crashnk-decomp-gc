// Engine unit .text 0x80097298..0x800976B4: mode dispatch for a render
// object: create/attach the engine resource, register its elements and
// forward the mode settings (4 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_80086E7C(void* self);
igS32 fn_800E78EC(void* self, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f);
void fn_800E8A64(void* self, igS32 id, void* element, igS32 index);
void fn_800E8E8C(void* self, igS32 id, void* a);
void fn_800E8ED4(void* self, igS32 id, void* a);
void fn_800E8F4C(void* self, igS32 id, void* a, void* b);
void fn_800E9890(void* self, igS32 id, igS32 a);
void* fn_800CC6E4();
void fn_8005A8B4(void* self);
void fn_8005BAB8(void* list, igS32 index);
extern igU8 lbl_8023E161;
}

// Reference-counted engine objects: vtable at +0, count at +4.
struct Elem {
    void** vtable;  // 0x00
    igU32 refCount; // 0x04
};

// Element list: count at +8, elements at +0x10.
struct Cont {
    igU8 _00[8];
    igS32 count;   // 0x08
    igU8 _0C[4];
    void** items;  // 0x10
};

// The object these functions drive.
struct Obj {
    igU8 _00[0x0C];
    void* ref0C;   // 0x0C
    igU8 _10[4];
    void* ref14;   // 0x14
    void* ref18;   // 0x18
    void* ref1C;   // 0x1C
    void* ref20;   // 0x20
    igS32 id24;    // 0x24
    igS32 unk28;   // 0x28
    igS32 mode2C;  // 0x2C
    void* ref30;   // 0x30
    igU8 _34[8];
    igS32 unk3C;   // 0x3C
    Cont* cont40;  // 0x40
    igS32 unk44;   // 0x44
};

static void addRef(void* p) {
    if (p != 0)
        ++*(igU32*)((char*)p + 4);
}

static void release(void* p) {
    if (p == 0)
        return;
    igU32* count = (igU32*)((char*)p + 4);
    *count = *count - 1;
    if ((*count & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

extern "C" void fn_80097298(Obj* self) {
    if (self->unk3C == 0)
        self->unk3C = 1;
    fn_80086E7C(self);
}

extern "C" void fn_800972CC(Obj* self, void* arg1) {
    if (self->id24 < 0) {
        igS32 mode = self->mode2C;
        if (mode == 2) {
            void* e = self->ref30;
            if (e == 0)
                return;
            self->id24 = fn_800E78EC(arg1, *(igS32*)((char*)e + 8),
                                     *(igS32*)((char*)e + 0xC),
                                     *(igS32*)((char*)e + 0x2C), 2, 0, 1);
        } else if (mode >= 3 && mode < 5) {
            void* e = self->ref30;
            if (e == 0)
                return;
            self->id24 = fn_800E78EC(arg1, *(igS32*)((char*)e + 8),
                                     *(igS32*)((char*)e + 0xC),
                                     *(igS32*)((char*)e + 0x2C), 3, 0, 1);
        } else {
            void* e = self->ref30;
            if (e == 0)
                return;
            self->id24 = fn_800E78EC(arg1, *(igS32*)((char*)e + 8),
                                     *(igS32*)((char*)e + 0xC),
                                     *(igS32*)((char*)e + 0x2C), 0,
                                     self->unk28, self->unk3C);
            for (igS32 i = 0, off = 0; i < self->unk3C; ++i, off += 4) {
                void* elem;
                if (i == 0)
                    elem = self->ref30;
                else
                    elem = *(void**)((char*)self->cont40->items + (off - 4));
                fn_800E8A64(arg1, self->id24, elem, i);
            }
            if (lbl_8023E161 != 0) {
                fn_8005A8B4(self);
                void* t = fn_800CC6E4();
                ((void (*)(void*, void*, igS32))(*(void***)t)[0x50 / 4])(
                    t, self->ref30, 0);
                release(self->ref30);
                self->ref30 = 0;
                addRef(t);
                release(self->ref30);
                self->ref30 = t;
                release(t);
            }
        }
        addRef(arg1);
        release(self->ref0C);
        self->ref0C = arg1;
    }
    if (self->mode2C == 2)
        fn_800E9890(arg1, self->id24, self->unk44);
    fn_800E8F4C(arg1, self->id24, self->ref1C, self->ref20);
    fn_800E8E8C(arg1, self->id24, self->ref18);
    fn_800E8ED4(arg1, self->id24, self->ref14);
}

extern "C" void fn_80097578(Obj* self, void* arg1, igS32 index) {
    if (index == 0) {
        addRef(arg1);
        release(self->ref30);
        self->ref30 = arg1;
        return;
    }
    Cont* cont = self->cont40;
    if (cont->count == 0)
        fn_8005BAB8(cont, self->unk3C - 1);
    cont = self->cont40;
    addRef(arg1);
    igS32 off = index * 4;
    release(*(void**)((char*)cont->items + (off - 4)));
    if (cont->count != 0 && index - 1 >= 0 && index - 1 < cont->count)
        *(void**)((char*)cont->items + (off - 4)) = arg1;
}

extern "C" void* fn_8009768C(Obj* self, igS32 index) {
    if (index == 0)
        return self->ref30;
    return self->cont40->items[index - 1];
}
