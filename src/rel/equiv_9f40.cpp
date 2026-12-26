// REL unit .text 0x9F40..0xA3B4 (six functions, no .ctors): fn_1_9F40,
// fn_1_9F9C, fn_1_9FF4 (look-ups through the fn_1_8E94 singleton),
// fn_1_A04C (tagged allocation), fn_1_A094 (release through the vtable +0x2C
// slot) and fn_1_A114 (constructor of the 0x268-byte object: copies the
// lbl_1_data_1C28 header and the lbl_1_bss_27C4 block, then links the
// self-pointers and the data tables).
//
// Names are retail symbols; the offsets and call targets come from
// build/GCNE7D/main_rel/asm/auto/tu_009f40.s. Not byte-matching: MWCC
// schedules and pools the stores differently, and the redundant stores of
// the retail code (the same word written twice) are kept in order.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

#define A(x) ((u32)(x))

extern "C" void* fn_1_8E94(void*);
extern "C" void* fn_1_8D8C(u32 size);
extern "C" void fn_1_8E10(void* p);
extern "C" void fn_1_9468(void* self);
extern "C" void fn_1_17A188(void* p, s32 arg);
extern "C" s32 fn_1_17A1EC(void* p, s32 arg);
extern "C" s32 fn_1_17A290(void* p, s32 arg);
extern "C" s32 fn_1_138698(s32 a, s32 b, s32 c, s32 d, void* e, void* f, void* g, void* h);

extern "C" char lbl_1_data_1C20[];
extern "C" char lbl_1_data_1C28[];
extern "C" char lbl_1_data_1C04[];
extern "C" char lbl_1_data_1CFC[];
extern "C" char lbl_1_data_1CE0[];
extern "C" char lbl_1_data_1B78[];
extern "C" char lbl_1_data_1BE8[];
extern "C" char lbl_1_data_1C8C[];
extern "C" char lbl_1_data_1BB0[];
extern "C" char lbl_1_data_1C54[];
extern "C" char lbl_1_data_1C38[];
extern "C" char lbl_1_bss_27C4[];

static inline void st32(void* base, unsigned off, u32 v) {
    *(u32*)((char*)base + off) = v;
}

static inline void st8(void* base, unsigned off, u32 v) {
    *(u8*)((char*)base + off) = (u8)v;
}

static inline u32 ld32(const void* base, unsigned off) {
    return *(const u32*)((const char*)base + off);
}

static inline u32 ld8(const void* base, unsigned off) {
    return *(const u8*)((const char*)base + off);
}

// fn_1_9F40: the word at singleton->unkC->+0x14 plus arg, or the
// lbl_1_data_1C20 string when the singleton is missing. The first argument is
// never read.
extern "C" void* fn_1_9F40(void* unused, s32 arg) {
    void* t0 = fn_1_8E94(unused);
    void* t = t0 != 0 ? t0 : (void*)0;
    if (t != 0) {
        void* p = *(void**)((char*)t + 0xC);
        u32 word = ld32(p, 0x14);
        return (void*)(word + arg);
    }
    return lbl_1_data_1C20;
}

// fn_1_9F9C: fn_1_17A1EC(singleton->unkC, arg), or arg without a singleton.
extern "C" s32 fn_1_9F9C(void* unused, s32 arg) {
    void* t0 = fn_1_8E94(unused);
    void* t = t0 != 0 ? t0 : (void*)0;
    if (t != 0) {
        return fn_1_17A1EC(*(void**)((char*)t + 0xC), arg);
    }
    return arg;
}

// fn_1_9FF4: fn_1_17A290(singleton->unkC, arg), or arg without a singleton.
extern "C" s32 fn_1_9FF4(void* unused, s32 arg) {
    void* t0 = fn_1_8E94(unused);
    void* t = t0 != 0 ? t0 : (void*)0;
    if (t != 0) {
        return fn_1_17A290(*(void**)((char*)t + 0xC), arg);
    }
    return arg;
}

// fn_1_A04C: allocate 0x10 bytes, tag them 0x54585444 at +8 and keep arg0
// at +0xC. The loader (fn_1_9214) keeps the returned object.
extern "C" void* fn_1_A04C(void* arg0) {
    char* p = (char*)fn_1_8D8C(0x10);
    if (p != 0) {
        st32(p, 0x8, 0x54585444);
        st32(p, 0xC, A(arg0));
    }
    return p;
}

// fn_1_A094: when arg0 is set, release its +0xC object: call the object's
// vtable slot 0x2C with (object, slot), clear +0xC and free arg0 (fn_1_8E10).
extern "C" void fn_1_A094(void* arg0) {
    void* r31 = arg0 != 0 ? arg0 : 0;
    if (r31 != 0) {
        void** r30 = *(void***)((char*)r31 + 0xC);
        fn_1_17A188(r30, -1);
        void* obj = *(void**)r30;
        void* vt = *(void**)obj;
        typedef void (*VSlot)(void*, void*);
        VSlot slot = *(VSlot*)((char*)vt + 0x2C);
        slot(obj, r30);
        st32(r31, 0xC, 0);
        fn_1_8E10(r31);
    }
}

// fn_1_A114: constructor. self gets arg1 at +0x44, the vtable-like table
// pointers (lbl_1_data_1C04 and the tables it is pointed at), a copy of the
// lbl_1_data_1C28 header (+0x4C, +0x60, bytes +0x74/+0x80/+0x8C/+0x16C/+0x260)
// and of the lbl_1_bss_27C4 block (+0x98..+0xD4, +0x178..+0x1B4, +0x194..).
// The last word, +0x268, is the fn_1_138698 result. Returns self.
extern "C" void* fn_1_A114(void* self, s32 arg1) {
    char* F = lbl_1_data_1C28;
    char* S = lbl_1_bss_27C4;

    fn_1_9468(self);
    st32(self, 0x44, arg1);
    st32(self, 0x48, A(lbl_1_data_1C04));
    st32(self, 0x48, A(lbl_1_data_1CFC));
    st32(self, 0x4C, ld32(F, 0));
    st32(self, 0x58, A(self));
    st32(self, 0x5C, A(lbl_1_data_1C04));
    st32(self, 0x5C, A(lbl_1_data_1CE0));
    st32(self, 0x60, ld32(F, 4));
    st32(self, 0x6C, A(self));
    st32(self, 0x70, A(lbl_1_data_1C04));
    st32(self, 0x70, A(lbl_1_data_1B78));
    st8(self, 0x74, ld8(F, 8));
    st32(self, 0x78, A(self));
    st32(self, 0x7C, A(lbl_1_data_1C04));
    st32(self, 0x7C, A(lbl_1_data_1B78));
    st8(self, 0x80, ld8(F, 9));
    st32(self, 0x84, A(self));
    st32(self, 0x88, A(lbl_1_data_1C04));
    st32(self, 0x88, A(lbl_1_data_1B78));
    st8(self, 0x8C, ld8(F, 0xA));
    st32(self, 0x90, A(self));
    st32(self, 0x94, A(lbl_1_data_1C04));
    st32(self, 0x94, A(lbl_1_data_1BE8));

    // lbl_1_bss_27C4 +0x00..+0x2C -> self +0x98..+0xC4 (words)
    st32(self, 0x98, ld32(S, 0x0));
    st32(self, 0x9C, ld32(S, 0x4));
    st32(self, 0xA0, ld32(S, 0x8));
    st32(self, 0xA4, ld32(S, 0xC));
    st32(self, 0xA8, ld32(S, 0x10));
    st32(self, 0xAC, ld32(S, 0x14));
    st32(self, 0xB0, ld32(S, 0x18));
    st32(self, 0xB4, ld32(S, 0x1C));
    st32(self, 0xB8, ld32(S, 0x20));
    st32(self, 0xBC, ld32(S, 0x24));
    st32(self, 0xC0, ld32(S, 0x28));
    st32(self, 0xC4, ld32(S, 0x2C));
    st8(self, 0xC8, ld8(S, 0x30));
    st32(self, 0xCC, ld32(S, 0x34));
    st8(self, 0xD0, ld8(S, 0x38));
    st8(self, 0xD1, 0);
    st32(self, 0xD4, ld32(S, 0x3C));
    st8(self, 0xD8, 0);
    st8(self, 0x115, 0);
    st32(self, 0x118, 0);
    st8(self, 0x159, 0);
    st32(self, 0x15C, 0);

    st32(self, 0x164, A(self));
    st32(self, 0x168, A(lbl_1_data_1C04));
    st32(self, 0x168, A(lbl_1_data_1B78));
    st8(self, 0x16C, ld8(F, 0xB));
    st32(self, 0x170, A(self));
    st32(self, 0x174, A(lbl_1_data_1C04));
    st32(self, 0x174, A(lbl_1_data_1BE8));

    // lbl_1_bss_27C4 +0x00..+0x18 -> self +0x178..+0x190 (words)
    st32(self, 0x178, ld32(S, 0x0));
    st32(self, 0x17C, ld32(S, 0x4));
    st32(self, 0x180, ld32(S, 0x8));
    st32(self, 0x184, ld32(S, 0xC));
    st32(self, 0x188, ld32(S, 0x10));
    st32(self, 0x18C, ld32(S, 0x14));
    st32(self, 0x190, ld32(S, 0x18));
    // lbl_1_bss_27C4 +0x1C..+0x2C -> self +0x194..+0x1A4 (words)
    st32(self, 0x194, ld32(S, 0x1C));
    st32(self, 0x198, ld32(S, 0x20));
    st32(self, 0x19C, ld32(S, 0x24));
    st32(self, 0x1A0, ld32(S, 0x28));
    st32(self, 0x1A4, ld32(S, 0x2C));
    st8(self, 0x1A8, ld8(S, 0x30));
    st32(self, 0x1AC, ld32(S, 0x34));
    st8(self, 0x1B0, ld8(S, 0x38));
    st8(self, 0x1B1, 0);
    st32(self, 0x1B4, ld32(S, 0x3C));
    st8(self, 0x1B8, 0);
    st8(self, 0x1F5, 0);
    st32(self, 0x1F8, 0);
    st8(self, 0x239, 0);
    st32(self, 0x23C, 0);

    st32(self, 0x244, A(self));
    st32(self, 0x174, A(lbl_1_data_1C8C));
    st32(self, 0x248, A(lbl_1_data_1C04));
    st32(self, 0x248, A(lbl_1_data_1BB0));
    st32(self, 0x24C, 0);
    st32(self, 0x258, A(self));
    st32(self, 0x248, A(lbl_1_data_1C54));
    st32(self, 0x25C, A(lbl_1_data_1C04));
    st32(self, 0x25C, A(lbl_1_data_1B78));
    st8(self, 0x260, ld8(F, 0xC));
    st32(self, 0x264, A(self));
    st32(self, 0x25C, A(lbl_1_data_1C38));

    st32(self, 0x268,
         A(fn_1_138698(arg1, 0x14, 0x10, (s32)ld32(S, 0x3C),
                       lbl_1_data_1B78, lbl_1_data_1C04,
                       lbl_1_data_1C38, lbl_1_data_1C54)));
    return self;
}
