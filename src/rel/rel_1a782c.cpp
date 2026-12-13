// REL unit .text 0x1A782C..0x1A81E8 (fn_1_1A782C): GUI screen-manager
// destructor. Releases the igRef members, destroys two pointer arrays
// (entries at +0x3C/+0x34), two list objects (+0x48/+0x44 with nested
// +0x14 sub-object), a container (+0x54, popping from the back), then
// the remaining members in reverse; frees self when flag > 0.
//
// Call arguments checked per call site against retail asm:
// fn_1_1A8340(self, self->f2C); fn_1_1BFC38(self->f4, &sp8);
// fn_8014B264(*(self->f4+0xC), 0); fn_1_1A823C(entry, 0);
// fn_1_1_1B8DCC/8E20/8EB8(array) by kind; fn_1_1A12E4(p, -1);
// fn_1_1006E4(*g4259C, -1) then vtable slot 0x2C(*g4259C->f0, *g4259C);
// fn_800288A4(container, idx-1); vtable at +4 slot 0x28 for +0x50.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct ListObj {
    void* f0;   // 0x00
    void* f4;   // 0x04 array
    void* f8;   // 0x08 vtable
    s32 fC;     // 0x0C kind
    s32 f10;    // 0x10 count
};

struct WrapObj {
    ListObj* f0; // 0x00
};

struct Entry2 {
    u8 pad00[0x04];
    RefObj* f04;    // 0x04 igRef
    u8 pad08[0x20];
    void* f28;      // 0x28 vtable
    void* f2C;
    void* f30;      // 0x30
    void* f34;      // 0x34 vtable
    void* f38;
    void* f3C;      // 0x3C
    void* f40;      // 0x40
    void* f44;      // 0x44 (helper dest)
    void* f48;      // 0x48
    void* f4C;
    void* f50;      // 0x50
    void* f54;
    void* f58;      // 0x58
    void* f5C;
    void* f60;      // 0x60
    void* f64;
};

struct Obj44 {
    void* f0;    // 0x00
    void* f4;    // 0x04 array
    void* f8;    // 0x08 vtable
    s32 fC;      // 0x0C kind
    u8 pad10[4];
    ListObj* f14; // 0x14
};

struct Container {
    u8 pad00[8];
    s32 count;   // 0x08
    u8 pad0C[4];
    RefObj** array; // 0x10
};

struct Self {
    RefObj* f00; // 0x00
    RefObj* f04; // 0x04
    u8 pad08[4];
    RefObj* f0C; // 0x0C
    u8 pad10[0x14];
    RefObj* f24; // 0x24
    RefObj* f28; // 0x28
    RefObj* f2C; // 0x2C
    u8 pad30[4];
    Entry2** f34;  // 0x34
    s32 f38;       // 0x38 count
    WrapObj** f3C; // 0x3C
    s32 f40;       // 0x40 count
    Obj44* f44;    // 0x44
    ListObj* f48;  // 0x48
    u8 pad4C[4];
    void* f50;     // 0x50 (vtable at +4)
    Container* f54; // 0x54
    void* f58;     // 0x58
    RefObj* f5C;   // 0x5C
    RefObj* f60;   // 0x60
    u8 pad64[4];
    RefObj* f68;   // 0x68
};

extern "C" {
extern void* lbl_1_bss_4259C;
extern u32 lbl_1_bss_4C070;
extern char lbl_1_data_24810[];
extern char lbl_1_data_24B0C[];
extern char lbl_1_data_24B18[];
extern char lbl_1_data_24B28[];
extern char lbl_1_data_24B34[];
extern char lbl_1_data_24B44[];
extern char lbl_1_data_24B54[];
extern char lbl_1_data_24B64[];
extern char lbl_1_data_24B70[];
extern char lbl_1_data_24B80[];
extern char lbl_1_data_24C0C[];
extern char lbl_1_data_24C24[];
extern char lbl_1_data_24C34[];
extern char lbl_1_data_24C44[];
extern char lbl_1_data_24C54[];
void fn_800590E4(void* p);
void fn_80006E00(void* p);
void fn_1_1A8340(void* self, void* f2C);
void fn_1_1BFC38(void* a, void** b);
void fn_8014B264(void* a, s32 b);
void fn_1_1A77BC();
void fn_1_1A0D28();
void fn_1_1C858C();
void fn_1_1C9600();
void fn_1_1B1420();
void fn_1_1BA044();
void fn_1_1BB04C();
void fn_1_1B99C0();
void fn_1_1BC590(void* a);
void fn_1_1006E4(void* a, s32 b);
void fn_800288A4(void* a, s32 b);
void fn_1_23E9A8();
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
s32 fn_1_1A823C(void* entry, s32 zero);
void fn_1_1A12E4(void* p, s32 neg1);
void fn_1_1AE18C(void* dst, void* src);
void fn_1_1AE108(void* dst, void* src);
void fn_1_1AE084(void* dst, void* src);
void fn_1_1AE000(void* dst, void* src);
void fn_1_1ADF7C(void* dst, void* src);
}

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void releaseByKind(ListObj* o) {
    if (o->f4 != 0) {
        switch (o->fC) {
        case 0:
            fn_1_1B8DCC(o->f4);
            break;
        case 1:
            fn_1_1B8E20(o->f4);
            break;
        case 2:
            fn_1_1B8EB8(o->f4);
            break;
        }
        o->f4 = 0;
    }
    o->f0 = 0;
}

extern "C" Self* fn_1_1A782C(Self* self, s16 flag) {
    if (self != 0) {
        if ((self->f2C != 0) && (self->f2C->refs != 0)) {
            fn_1_1A8340(self, self->f2C);
        }
        {
            void* sp8 = self->f00;
            refAdd((RefObj*)sp8);
            fn_1_1BFC38(self->f04, &sp8);
            refRelease((RefObj*)sp8);
        }
        fn_8014B264(*(void**)((char*)self->f04 + 0xC), 0);
        refRelease(self->f24);
        self->f24 = 0;
        refRelease(self->f28);
        self->f28 = 0;
        fn_1_1A77BC();

        if (self->f3C != 0) {
            for (s32 i = 0; i < self->f40; i++) {
                WrapObj* wrap = self->f3C[i];
                if (wrap != 0) {
                    ListObj* inner = wrap->f0;
                    if (inner != 0) {
                        inner->f8 = lbl_1_data_24B80;
                        for (s32 j = 0; j < inner->f10; j++) {
                            if (fn_1_1A823C((char*)inner->f4 + j * 0x14, 0) == 1) {
                                break;
                            }
                        }
                        inner->f8 = lbl_1_data_24B70;
                        inner->f8 = lbl_1_data_24B64;
                        releaseByKind(inner);
                        fn_1_1B8E20(inner);
                        wrap->f0 = 0;
                    }
                }
                fn_1_1B8E20(wrap);
                self->f3C[i] = 0;
            }
            fn_1_1B8E20(self->f3C);
            self->f3C = 0;
            self->f40 = 0;
        }

        if (self->f34 != 0) {
            for (s32 i = 0; i < self->f38; i++) {
                Entry2* e = self->f34[i];
                if (e != 0) {
                    fn_1_1AE18C((char*)e + 0x44, e->f40);
                    fn_1_1AE108((char*)e + 0x4C, e->f48);
                    fn_1_1AE084((char*)e + 0x54, e->f50);
                    fn_1_1AE000((char*)e + 0x5C, e->f58);
                    fn_1_1ADF7C((char*)e + 0x64, e->f60);
                    e->f34 = lbl_1_data_24C0C;
                    if (e->f3C != 0) {
                        fn_1_1A12E4(e->f3C, -1);
                        fn_1_1B8E20(e->f3C);
                        e->f3C = 0;
                    }
                    e->f34 = lbl_1_data_24810;
                    e->f28 = lbl_1_data_24C0C;
                    if (e->f30 != 0) {
                        fn_1_1A12E4(e->f30, -1);
                        fn_1_1B8E20(e->f30);
                        e->f30 = 0;
                    }
                    e->f28 = lbl_1_data_24810;
                    refRelease(e->f04);
                }
                fn_1_1B8E20(e);
                self->f34[i] = 0;
            }
            fn_1_1B8E20(self->f34);
            self->f34 = 0;
        }

        if (self->f48 != 0) {
            ListObj* o = self->f48;
            o->f8 = lbl_1_data_24C24;
            o->f8 = lbl_1_data_24C34;
            o->f8 = lbl_1_data_24C44;
            o->f8 = lbl_1_data_24C54;
            releaseByKind(o);
            fn_1_1B8E20(o);
            self->f48 = 0;
        }

        if (self->f44 != 0) {
            Obj44* o = self->f44;
            o->f8 = lbl_1_data_24B54;
            if (o->f14 != 0) {
                ListObj* sub = o->f14;
                sub->f8 = lbl_1_data_24B44;
                sub->f8 = lbl_1_data_24B34;
                sub->f8 = lbl_1_data_24B28;
                releaseByKind(sub);
                fn_1_1B8E20(sub);
                o->f14 = 0;
            }
            o->f8 = lbl_1_data_24B18;
            o->f8 = lbl_1_data_24B0C;
            if (o->f4 != 0) {
                switch (o->fC) {
                case 0:
                    fn_1_1B8DCC(o->f4);
                    break;
                case 1:
                    fn_1_1B8E20(o->f4);
                    break;
                case 2:
                    fn_1_1B8EB8(o->f4);
                    break;
                }
                o->f4 = 0;
            }
            o->f0 = 0;
            fn_1_1B8E20(o);
            self->f44 = 0;
        }

        fn_1_1A0D28();
        fn_1_1C858C();
        fn_1_1C9600();
        fn_1_1B1420();
        fn_1_1BA044();
        fn_1_1BB04C();
        fn_1_1B99C0();
        fn_1_1BC590(self->f04);

        refRelease(self->f00);
        self->f00 = 0;
        refRelease(self->f04);
        self->f04 = 0;

        if (lbl_1_bss_4259C != 0) {
            void** g = (void**)lbl_1_bss_4259C;
            void* obj = *g;
            fn_1_1006E4(g, -1);
            ((void (*)(void*, void*))(*(void***)obj)[11])(obj, g);
            lbl_1_bss_4259C = 0;
        }

        {
            Container* cont = self->f54;
            s32 count = cont->count;
            for (s32 i = 0; i < count; i++) {
                Container* c = self->f54;
                s32 idx = count - i;
                refRelease(c->array[idx - 1]);
                fn_800288A4(c, idx - 1);
                c->array[c->count] = 0;
            }
        }
        refRelease((RefObj*)self->f54);
        self->f54 = 0;

        if (self->f58 != 0) {
            fn_1_1B8E20(self->f58);
            self->f58 = 0;
        }
        refRelease(self->f0C);
        self->f0C = 0;
        refRelease(self->f5C);
        self->f5C = 0;

        if (self->f50 != 0) {
            void* o = self->f50;
            ((void (*)(void*))(*(void***)((char*)o + 4))[10])(o);
            self->f50 = 0;
            fn_1_23E9A8();
        }

        lbl_1_bss_4C070 = 0;
        refRelease(self->f68);
        refRelease(self->f60);
        refRelease(self->f5C);
        refRelease((RefObj*)self->f54);
        refRelease(self->f28);
        refRelease(self->f24);
        refRelease(self->f0C);
        refRelease(self->f04);
        refRelease(self->f00);

        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
