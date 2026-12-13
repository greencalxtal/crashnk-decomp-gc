// REL unit .text 0x1A3D74..0x1A44F8 (fn_1_1A3D74): GUI screen-manager
// construction. Zeroes/initialises the object, installs a named string
// object (fn_8012D5F8 on the +0x60 ref, with the lbl_802333A8 string
// table singleton), builds two camera matrices (fn_800A7F1C basis +
// fn_800A6FB8 scale + fn_800A66FC reset, then fn_800A786C frustum)
// and attaches them through vtable slot 0x74, registers further
// objects with fn_8005B9F8, then lazily creates lbl_1_bss_4FD8C via
// vtable slot 0x1C + fn_1_1CA240(ret, owner).
//
// Call arguments checked per call site against retail asm:
// fn_8006BD54(block, header); fn_8004679C(alloc); fn_1_1CA240(r3, r4);
// fn_800A7F1C(m, t, q, s); fn_800A6FB8(m, v); fn_800A786C(m, f1..f6).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the stack-resident
// RefBox locals reproduce retail's frame; MWCC also emits the weak
// RefBox destructor, so the unit does not byte-match. Fuzzy 98.8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Glob730 {
    u8 pad00[0x54];
    void* f54; // 0x54
    void* f58; // 0x58
};

struct Self {
    RefObj* f00; // 0x00 igRef
    RefObj* f04; // 0x04 igRef
    u8 b08;      // 0x08
    u8 pad09[3];
    RefObj* f0C; // 0x0C igRef
    u8 b10;      // 0x10
    u8 b11;      // 0x11
    u8 pad12[2];
    s32 f14; // 0x14
    s32 f18; // 0x18
    s32 f1C; // 0x1C
    u8 b20;  // 0x20
    u8 b21;  // 0x21
    u8 pad22[2];
    RefObj* f24; // 0x24 igRef
    RefObj* f28; // 0x28 igRef
    s32 f2C;     // 0x2C
    s32 f30;     // 0x30
    s32 f34;     // 0x34
    s32 f38;     // 0x38
    s32 f3C;     // 0x3C
    s32 f40;     // 0x40
    s32 f44;     // 0x44
    s32 f48;     // 0x48
    s32 pad4C;   // 0x4C (never stored)
    s32 f50;     // 0x50
    RefObj* f54; // 0x54 igRef
    s32 f58;     // 0x58
    RefObj* f5C; // 0x5C igRef
    RefObj* f60; // 0x60 igRef
    u8 b64;      // 0x64
    u8 pad65[3];
    s32 f68; // 0x68
};

// Object stored at f60+8: a string block pointer whose header is at -8.
struct StrBox {
    u8 pad0[8];
    void* str; // 0x08
};

struct StrHeader {
    void* block; // 0x00
    s32 refs;    // 0x04 (signed decrement, zero test)
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct Mat44 {
    f32 m[16];
};

struct Obj20 {
    u8 pad00[0x20];
    void* f20; // 0x20
};

extern "C" {
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_557EC;
extern u8 lbl_1_bss_4C07C;
extern u32 lbl_802333A8;
extern u32 lbl_1_bss_4FD8C;
extern void* lbl_8023EBE8;
extern char lbl_1_data_24A34;
extern f32 lbl_1_rodata_17088;
extern f32 lbl_1_rodata_1708C;
extern f32 lbl_1_rodata_17090;
extern f32 lbl_1_rodata_17094;
extern f32 lbl_1_rodata_17098;
extern f32 lbl_1_rodata_1709C;
extern f32 lbl_1_rodata_170A0;
void fn_800590E4(void* p);
void __dl__8igObjectFPv(void* p);
void* fn_8012D5F8(void* a);
void* fn_80046988(s32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* pool, void* name, void** slot);
void fn_8006BD54(void* block, void* header);
void fn_1_1E1E3C();
void* fn_80093924(void* a);
void* fn_80094BD8(void* a);
void* fn_800924F0(void* a);
void* fn_8008C8E0(void* a);
void* fn_8008BA80(void* a);
void* fn_800F5AD0(void* a);
void* fn_8008829C(void* a);
void fn_8005B9F8(void* a, void* b);
int fn_8005A5AC(void* a, void* b);
void fn_800A66FC(void* m);
void fn_800A7F1C(void* m, void* t, void* q, void* s);
void fn_800A6FB8(void* m, void* v);
void fn_800A786C(void* m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void* fn_1_136A10(void* a, s32 b);
void* fn_1_1CA240(void* a, void* b);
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

static inline void vt74(void* obj, void* arg) {
    ((void (*)(void*, void*))(*(void***)obj)[29])(obj, arg);
}

static inline void vt78(void* obj, void* arg) {
    ((void (*)(void*, void*))(*(void***)obj)[30])(obj, arg);
}

extern "C" Self* fn_1_1A3D74(Self* self) {
    struct RefBox {
        RefObj* p;
        static void operator delete(void* p) { __dl__8igObjectFPv(p); }
        RefBox(RefObj* q) : p(q) {}
        ~RefBox() {
            if (p != 0) {
                p->refs = p->refs - 1;
                if ((p->refs & 0x7FFFFF) == 0) {
                    fn_800590E4(p);
                }
            }
        }
    };
    self->f00 = 0;
    refAdd(self->f00);
    self->f04 = 0;
    refAdd(self->f04);
    self->b08 = 0;
    self->f0C = 0;
    refAdd(self->f0C);
    self->b10 = 0;
    self->b11 = 0;
    self->f14 = 0;
    self->f18 = -1;
    self->f1C = -1;
    self->b20 = 0;
    self->b21 = 0;
    self->f24 = 0;
    refAdd(self->f24);
    self->f28 = 0;
    refAdd(self->f28);
    self->f2C = 0;
    self->f30 = -1;
    self->f34 = 0;
    self->f38 = 0;
    self->f3C = 0;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f54 = 0;
    refAdd(self->f54);
    self->f58 = 0;
    self->f5C = 0;
    refAdd(self->f5C);
    self->f60 = 0;
    refAdd(self->f60);
    self->b64 = 0;
    self->f68 = 0;
    lbl_1_bss_4C07C = 0;

    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(self->f60);
        self->f60 = (RefObj*)fn_8012D5F8(pool);
    }

    if (lbl_802333A8 == 0) {
        void* v = fn_80046988(0x10);
        if (v != 0) {
            v = fn_8004679C(v);
        }
        lbl_802333A8 = (u32)v;
    }
    {
        StrBox* box = (StrBox*)self->f60;
        void* newStr = fn_800468DC((void*)lbl_802333A8, &lbl_1_data_24A34, (void**)&lbl_802333A8);
        void* oldStr = box->str;
        if (oldStr != 0) {
            StrHeader* hdr = (StrHeader*)((char*)oldStr - 8);
            s32 r = hdr->refs - 1;
            hdr->refs = r;
            if (r == 0) {
                fn_8006BD54(hdr->block, hdr);
            }
        }
        box->str = newStr;
    }

    if ((lbl_1_bss_557EC == 0) || ((*(u32*)((char*)lbl_1_bss_557EC + 0x24) & 4) == 0)) {
        fn_1_1E1E3C();
    }

    {
    Mat44 mat;
    RefBox sp20((RefObj*)fn_80093924(lbl_1_bss_730->f58));
    fn_800A66FC(&mat);
    {
        Vec3 vc;
        Vec3 vb;
        Vec3 va;
        va.x = lbl_1_rodata_17090;
        va.y = lbl_1_rodata_17098;
        va.z = lbl_1_rodata_17090;
        vb.x = lbl_1_rodata_17090;
        vb.y = lbl_1_rodata_17090;
        vb.z = lbl_1_rodata_17094;
        vc.x = lbl_1_rodata_17090;
        vc.y = lbl_1_rodata_17090;
        vc.z = lbl_1_rodata_17090;
        fn_800A7F1C(&mat, &vc, &vb, &va);
    }
    {
        Vec3 v;
        v.x = lbl_1_rodata_17090;
        v.y = lbl_1_rodata_1708C;
        v.z = lbl_1_rodata_17090;
        fn_800A6FB8(&mat, &v);
    }
    fn_800A66FC(&mat);
    vt74(sp20.p, &mat);

    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(self->f5C);
        self->f5C = (RefObj*)fn_800F5AD0(pool);
    }
    RefBox sp1C((RefObj*)fn_80094BD8(lbl_1_bss_730->f58));
    fn_800A786C(&mat, lbl_1_rodata_17090, lbl_1_rodata_17088, lbl_1_rodata_1708C,
                lbl_1_rodata_17090, lbl_1_rodata_1709C, lbl_1_rodata_170A0);
    vt74(sp1C.p, &mat);

    {
        RefObj* arg = sp20.p;
        Obj20* var = (Obj20*)self->f5C;
        if ((var != 0) && ((fn_8005A5AC(var, lbl_8023EBE8) & 0xFF) != 0)) {
        } else {
            var = 0;
        }
        fn_8005B9F8(var->f20, arg);
    }
    {
        RefObj* arg = sp1C.p;
        Obj20* var = (Obj20*)self->f5C;
        if ((var != 0) && ((fn_8005A5AC(var, lbl_8023EBE8) & 0xFF) != 0)) {
        } else {
            var = 0;
        }
        fn_8005B9F8(var->f20, arg);
    }
    } // sp20/sp1C

    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(self->f0C);
        self->f0C = (RefObj*)fn_8008829C(pool);
    }

    {
    Mat44 mat2;
    RefBox sp18((RefObj*)fn_80093924(lbl_1_bss_730->f58));
    fn_800A66FC(&mat2);
    fn_800A66FC(&mat2);
    vt74(sp18.p, &mat2);

    RefBox sp14((RefObj*)fn_80094BD8(lbl_1_bss_730->f58));
    fn_800A786C(&mat2, lbl_1_rodata_17090, lbl_1_rodata_17088, lbl_1_rodata_17090,
                lbl_1_rodata_1708C, lbl_1_rodata_1709C, lbl_1_rodata_170A0);
    vt74(sp14.p, &mat2);

    RefBox sp10((RefObj*)fn_800924F0(lbl_1_bss_730->f58));
    vt74(sp10.p, 0);

    RefBox spC((RefObj*)fn_8008C8E0(lbl_1_bss_730->f58));
    vt74(spC.p, (void*)1);

    RefBox sp8((RefObj*)fn_8008BA80(lbl_1_bss_730->f58));
    vt78(sp8.p, 0);

    fn_8005B9F8(self->f0C, sp18.p);
    fn_8005B9F8(self->f0C, sp14.p);
    fn_8005B9F8(self->f0C, sp10.p);
    fn_8005B9F8(self->f0C, spC.p);
    fn_8005B9F8(self->f0C, sp8.p);
    } // sp18..sp8

    {
        void* owner = fn_1_136A10(lbl_1_bss_730->f54, 1);
        if (lbl_1_bss_4FD8C == 0) {
            void* created = ((void* (*)(void*, s32))(*(void***)owner)[7])(owner, 0x40);
            u32 v = (u32)created;
            if (v != 0) {
                v = (u32)fn_1_1CA240(created, owner);
            }
            lbl_1_bss_4FD8C = v;
        }
    }
    return self;
}
