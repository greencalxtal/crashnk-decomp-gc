// REL unit .text 0x1E8FEC..0x1E9718: one-field meta setup plus the
// double-buffered slot pair at +0x34/+0x38 (selected by the
// lbl_1_bss_58960 toggle): lazy creation through
// fn_800DE390(fn_8005A8B4), slot-0x54/0xDC forwards, the indexed
// slot-0x60/0x64 calls, the fn_800D84C8 copy loops seeded by
// slot-0x58, and the current-reference swaps into +0xC. Verified
// against the retail disassembly. Type and member names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Glob {
    u8 pad00[0x34];
    void* at34;       // +0x34
};

struct SlotObj {
    u8 pad00[0xC];
    s32 fC;           // +0x0C (count for the copy loops)
    u8 pad10[0x14 - 0x10];
    u32 f14;          // +0x14
};

struct Arg94E8 {
    u8 pad00[0xC];
    Rt* fC;           // +0x0C
    u32 f10;          // +0x10
    s32 f14;          // +0x14
    s32 f18;          // +0x18
    s32 f1C;          // +0x1C
};

struct Self8F {
    u8 pad00[0xC];
    Rt* fC;           // +0x0C
    u8 pad10[0x34 - 0x10];
    Rt* f34;          // +0x34
    Rt* f38;          // +0x38
};

struct Vt54 {
    u8 pad000[0x54];
    s32 (*slot54)(void* self, s32 a, s32 b, s32 c, s32 d); // +0x54
    void* (*slot58)(void* self);         // +0x58
    u8 pad5C[0x60 - 0x5C];
    void (*slot60)(void* self, s32 a);                     // +0x60
    void (*slot64)(void* self, s32 a);                     // +0x64
};

struct VtDCA {
    u8 pad000[0xDC];
    s32 (*slotDC)(void* self, s32 a, s32 b, s32 c, s32 d); // +0xDC
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);       // +0x90
    void (*slot94)(void* self, s32 a, void* b);            // +0x94
    void* (*slot98)(void* self, s32 a);                    // +0x98
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
Rt* fn_800DE390(void* a);
void fn_800D84C8(void* a, s32 b, void* c, s32 d, void* e);
void fn_8008E524(void* a);
void fn_8008E8B8(void* a, s32 b);
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void* fn_800575B0(void* p);
extern Glob* lbl_802329D0;
extern void* lbl_1_bss_58950;
extern void* lbl_8023ADA8;
extern char lbl_1_data_2A498[];
extern s32 lbl_1_bss_58960;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline Rt* currentSlot(Self8F* arg0) {
    return *(Rt**)((char*)arg0 + lbl_1_bss_58960 * 4 + 0x34);
}

static inline void swapfeC(Self8F* arg0) {
    Rt* cur = currentSlot(arg0);
    keepRef(cur);
    releaseRef(arg0->fC);
    arg0->fC = cur;
}

extern "C" void fn_1_1E8FEC() {
    void* meta = lbl_1_bss_58950;
    char* base = lbl_1_data_2A498;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1C, 1);
    u8* field = (u8*)fn_80056674(meta, idx);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(field + 0x38) = lbl_8023ADA8;
    *(s32*)(field + 0x40) = 2;
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, idx);
}

extern "C" s32 fn_1_1E90B8(Self8F* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->f34 == 0) {
        void* created = fn_8005A8B4(arg0);
        releaseRef(arg0->f34);
        arg0->f34 = fn_800DE390(created);
    }
    s32 result = ((Vt54*)*(void***)arg0->f34)->slot54(arg0->f34, arg1, arg2, arg3, arg4);
    if (arg0->f38 == 0) {
        void* created = fn_8005A8B4(arg0);
        releaseRef(arg0->f38);
        arg0->f38 = fn_800DE390(created);
    }
    ((Vt54*)*(void***)arg0->f38)->slot54(arg0->f38, arg1, arg2, arg3, arg4);
    swapfeC(arg0);
    return result;
}

extern "C" s32 fn_1_1E9238(Self8F* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 result = ((VtDCA*)*(void***)arg0->f34)->slotDC(arg0->f34, arg1, arg2, arg3, arg4);
    ((VtDCA*)*(void***)arg0->f38)->slotDC(arg0->f38, arg1, arg2, arg3, arg4);
    return result;
}

extern "C" void fn_1_1E92BC(Self8F* arg0) {
    Rt* obj = currentSlot(arg0);
    ((Vt54*)*(void***)obj)->slot60(obj, lbl_1_bss_58960 * 4);
}

extern "C" void fn_1_1E92FC(Self8F* arg0) {
    Rt* obj = currentSlot(arg0);
    ((Vt54*)*(void***)obj)->slot64(obj, lbl_1_bss_58960 * 4);
}

extern "C" void fn_1_1E933C(Self8F* arg0, s32 arg1) {
    s32 var = arg1;
    if (var == -1)
        var = lbl_1_bss_58960;
    Rt* slotA = *(Rt**)((char*)arg0 + var * 4 + 0x34);
    Rt* slotB = *(Rt**)((char*)arg0 + (((var + 1) * 4) & 4) + 0x34);
    s32 sp8 = *(s32*)((Vt54*)*(void***)arg0->f34)->slot58(arg0->f34);
    for (u32 i = 0; i < (u32)((SlotObj*)slotA)->fC; i++)
        fn_800D84C8(slotB, (s32)i, slotA, (s32)i, &sp8);
    swapfeC(arg0);
}

extern "C" void fn_1_1E9438() {
    lbl_1_bss_58960 = (lbl_1_bss_58960 + 1) & 1;
}

extern "C" void fn_1_1E9454(Self8F* arg0, s32 arg1) {
    swapfeC(arg0);
    fn_8008E8B8(arg0, arg1);
}

extern "C" void fn_1_1E94E8(Self8F* arg0, Arg94E8* arg1) {
    Rt* new34 = arg1->fC;
    keepRef(new34);
    releaseRef(arg0->f34);
    arg0->f34 = new34;
    if (arg1->f10 != 0)
        fn_8008E524(arg0);
    ((Vt90*)*(void***)arg0)->slot90(arg0, arg1->f14, arg1->f18, arg1->f1C);
    if (arg1->f14 == 4) {
        for (s32 i = 0; i < arg1->f18; i++) {
            void* v = ((Vt90*)*(void***)arg1)->slot98(arg1, i);
            ((Vt90*)*(void***)arg0)->slot94(arg0, i, v);
        }
    }
    {
        void* created = fn_8005A8B4(arg0);
        releaseRef(arg0->f38);
        arg0->f38 = fn_800DE390(created);
    }
    void* s58res = ((Vt54*)*(void***)arg0->f34)->slot58(arg0->f34);
    ((Vt54*)*(void***)arg0->f38)->slot54(arg0->f38, (s32)s58res, ((SlotObj*)arg0->f34)->fC, ((SlotObj*)arg0->f34)->f14, 0);
    Rt* obj34 = arg0->f34;
    Rt* obj38 = arg0->f38;
    s32 sp8 = *(s32*)((Vt54*)*(void***)obj34)->slot58(obj34);
    for (u32 i = 0; i < (u32)((SlotObj*)obj34)->fC; i++)
        fn_800D84C8(obj38, (s32)i, obj34, (s32)i, &sp8);
    swapfeC(arg0);
}
