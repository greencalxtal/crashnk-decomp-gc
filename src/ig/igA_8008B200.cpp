// Engine unit .text 0x8008B200..0x8008B454: five-field attribute registration
// of a colour-mask attribute and its per-pass submit (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_80239390;
extern char lbl_801FFC50[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_8001F2FC(void* field, igS32 n);

void fn_800B1B5C(void* arg, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e,
                 igS32 f, igS32 g, igS32 h);
void fn_800B1C34(void* arg, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e,
                 igS32 f, igS32 g, igS32 h);
void fn_800B1FB8(void* arg, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e,
                 igS32 f, igS32 g, igS32 h);
void fn_800B20D0(void* arg, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e,
                 igS32 f);
}

/* Submit source: the words this unit reads. */
struct Submit {
    igU8 _00[0x0C];
    igS32 kind;   // 0x0C
    void* p10;    // 0x10
    igS32 w14;    // 0x14
    void* p18;    // 0x18
    igS32 w1C;    // 0x1C
    igS32 w20;    // 0x20
    igS32 w24;    // 0x24
    igS32 w28;    // 0x28
    igS32 w2C;    // 0x2C
    igS32 w30;    // 0x30
};

struct Holder {
    igU8 _00[0x14];
    igS32 w14;    // 0x14
};

struct Resource {
    igU8 _00[0x24];
    igS32 w24;    // 0x24
};

typedef void (*Fn54)(void* self, void* arg);
typedef igS32 (*FnBC)(void*);

extern "C" void fn_8008B200() {
    igMetaObject* meta = lbl_80239390;
    char* const base = lbl_801FFC50;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 5);
    void* field = fn_80056674(meta, n);
    fn_8001F2FC(field, 1);
    field = fn_80056674(meta, n + 1);
    fn_8001F2FC(field, 1);
    field = fn_80056674(meta, n + 2);
    fn_8001F2FC(field, 1);
    field = fn_80056674(meta, n + 3);
    fn_8001F2FC(field, 1);
    fn_80056738(meta, base + 0x4C, base + 0x60, base + 0x74, n);
}

extern "C" void fn_8008B2C8(Submit* self, void* arg) {
    igS32 handle;
    if (self->p10 != 0)
        handle = ((Holder*)self->p10)->w14;
    else
        handle = ((FnBC)VT(arg)[0xBC / 4])(arg);
    switch (self->kind) {
    case 1: {
        if (((Resource*)self->p18)->w24 < 0)
            ((Fn54)VT(self->p18)[0x54 / 4])(self->p18, arg);
        fn_800B1B5C(arg, handle, ((Resource*)self->p18)->w24, self->w1C,
                    self->w20, self->w2C, self->w30, self->w24, self->w28);
        break;
    }
    case 2:
        fn_800B20D0(arg, handle, self->w14, self->w1C, self->w20, self->w2C,
                    self->w30);
        break;
    case 3: {
        if (((Resource*)self->p18)->w24 < 0)
            ((Fn54)VT(self->p18)[0x54 / 4])(self->p18, arg);
        fn_800B1C34(arg, handle, ((Resource*)self->p18)->w24, self->w1C,
                    self->w20, self->w2C, self->w30, self->w24, self->w28);
        break;
    }
    case 4:
        fn_800B1FB8(arg, handle, self->w14, self->w1C, self->w20, self->w2C,
                    self->w30, self->w24, self->w28);
        /* fall through */
    case 0:
        break;
    }
}
