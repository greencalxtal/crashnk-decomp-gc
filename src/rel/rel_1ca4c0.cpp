// REL unit .text 0x1CA4C0..0x1CAB88 (from tu_1ca4c0).
//
// fn_1_1CA4C0(self): fn_1_1CCA28(*(self+0x3C)); if *(self+4)==0:
//   fn_1_1CBA88(*(self+0x38)); return. sub = *(*lbl_1_bss_84C0+8);
//   if *(sub+0xC) < *(self+8) (cmplw unsigned): var = *(sub+8);
//   if *(self+4)==2: var = -var; fn_1_1CA8C4(self, var); return.
//   Else: fn_1_1CA958(self); *(self+4)++; if ==2: fn_1_1A6C80(
//   *lbl_1_bss_4C070, *(self+0xC), *(self+0x10), *(u8*)(self+0x14));
//   *(self+0xC)=0; old8=*(self+8); *(self+8) = old8 +
//   *(lbl_1_data_265E4+0x10); fn_1_1CA804(self, &265E4, old8); return.
//   *(self+4)=0; fn_1_1A2D64(); if *(*4C070+0x2C)!=0:
//   sp8 = fn_1_1A2CC4(*4C070) (r3 is the global value at every
//   call site); addref; fn_1_1C35F4(sp8, &fn_1_1CD0A4, 0);
//   release sp8 (reloaded stack slot).
// fn_1_1CA628(self, arg1, arg2, arg3, arg4): if (u8)arg3 != 0
//   (clrlwi. on r6): if *(*4C070+0x2C): spC =
//   fn_1_1A2CC4(*4C070); addref; fn_1_1A317C(*(spC+0x28)); release
//   spC (reloaded); fn_1_1A6C80(*4C070, arg1, arg2, arg4); return.
//   Else: *(self+4)=1; *(self+8) = *(*(*84C0+8)+0xC) +
//   *(265E4+0xC); *(self+0xC)=arg1; *(self+0x10)=arg2;
//   *(u8*)(self+0x14)=arg4; if *(*4C070+0x2C): sp8 =
//   fn_1_1A2CC4(*4C070); addref; fn_1_1A317C(*(sp8+0x28));
//   fn_1_1C35F4(sp8, &fn_1_1CAC08, 0); release sp8.
// fn_1_1CA7AC(self): *(self+4)=2; *(self+8) =
//   *(*(*84C0+8)+0xC); old8 = *(self+8) (intermediate, r5 loaded
//   before the advance store); *(self+8) = old8 + *(265E4+0x10);
//   fn_1_1CA804(self, &265E4, old8).
// fn_1_1CA804(self, a2, a3): a2/a3 are set at both call sites
//   (&265E4 and the pre-advance *(self+8)) but never read in the
//   body. If *(*4C070+0x2C): sp8 = fn_1_1A2CC4(*4C070); addref;
//   fn_1_1C35F4(sp8, &fn_1_1CAC08, 0); fn_1_1C35F4(sp8,
//   &fn_1_1CCD08, 0); release sp8. fn_1_1CA8C4(self,
//   *(265E4+0x10)).
// fn_1_1CA8C4(self, arg1): for i < *(self+0x20):
//   fn_1_1CB4F0(*(self+0x18)[i], arg1); for i < *(self+0x34):
//   fn_1_1CCC54(*(self+0x2C)[i], arg1). (Arrays/counts reloaded
//   each iteration in retail.)
// fn_1_1CA958(self): for i = *(self+0x20)-1 downto 0:
//   fn_1_1CB2FC(*(self+0x18)[i]); *(self+0x20)=0; for i <
//   *(self+0x34): fn_1_1CCC3C(*(self+0x2C)[i]); *(self+0x34)=0.
// fn_1_1CA9EC(self): same two loops/stores as CA958 but counts
//   reloads differ in registers only; then if *(self+4)==1:
//   fn_1_1A6C80(*4C070, *(self+0xC), *(self+0x10),
//   *(u8*)(self+0x14)); *(self+0xC)=0; elif *(self+4)==2: if
//   *(*4C070+0x2C): sp8 = fn_1_1A2CC4(*4C070); addref;
//   fn_1_1C35F4(sp8, &fn_1_1CD0A4, 0); release sp8;
//   fn_1_1A2D64(); finally *(self+4)=0.
// fn_1_1CAB38(arg0, arg1): if arg1 && *(arg1+0x30)==0 &&
//   *(s32*)(*lbl_1_bss_28B0+0x60)==7: fn_1_1CC2B4(*(arg0+0x38)).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    char pad0[4];
    s32 f4;        // 0x04
    u32 f8;        // 0x08
    s32 fC;        // 0x0C
    s32 f10;       // 0x10
    u8 f14;        // 0x14
    char pad15[3];
    void** f18;    // 0x18
    char pad1C[4];
    s32 f20;       // 0x20
    char pad24[8];
    void** f2C;    // 0x2C
    char pad30[4];
    s32 f34;       // 0x34
    void* f38;     // 0x38
    void* f3C;     // 0x3C
};

extern "C" {
extern char lbl_1_data_265E4[];
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_28B0;
void fn_1_1CCA28(void* a);
void fn_1_1CBA88(void* a);
void fn_1_1CB2FC(void* a);
void fn_1_1CCC3C(void* a);
void fn_1_1CB4F0(void* a, s32 b);
void fn_1_1CCC54(void* a, s32 b);
void fn_1_1CC2B4(void* a, void* b);
void fn_1_1A6C80(void* a, s32 b, s32 c, u8 d);
void fn_1_1A2D64(void);
void* fn_1_1A2CC4(void* a);
void fn_1_1A317C(void* a);
void fn_1_1C35F4(void* a, void* b, void* c);
void fn_800590E4(void* p);
void fn_1_1CAC08(void);
void fn_1_1CCD08(void);
void fn_1_1CD0A4(void);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CA8C4(Self* self, s32 arg1);
extern "C" void fn_1_1CA958(Self* self);
extern "C" void fn_1_1CA804(Self* self, void* a2, u32 a3);

extern "C" void fn_1_1CA4C0(Self* self) {
    void* sub;
    u32 limit;

    fn_1_1CCA28(self->f3C);
    if (self->f4 == 0) {
        fn_1_1CBA88(self->f38);
        return;
    }
    sub = *(void**)((char*)lbl_1_bss_84C0 + 8);
    limit = *(u32*)((char*)sub + 0xC);
    if (limit < self->f8) {
        s32 var = *(s32*)((char*)sub + 8);

        if (self->f4 == 2) {
            var = -var;
        }
        fn_1_1CA8C4(self, var);
        return;
    }
    fn_1_1CA958(self);
    self->f4 = self->f4 + 1;
    if (self->f4 == 2) {
        u32 old8;

        fn_1_1A6C80(lbl_1_bss_4C070, self->fC, self->f10, self->f14);
        self->fC = 0;
        old8 = self->f8;
        self->f8 = old8 + *(u32*)(lbl_1_data_265E4 + 0x10);
        fn_1_1CA804(self, lbl_1_data_265E4, old8);
        return;
    }
    self->f4 = 0;
    fn_1_1A2D64();
    if (*(u32*)((char*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* sp8 = fn_1_1A2CC4(lbl_1_bss_4C070);

        refAdd(sp8);
        fn_1_1C35F4(sp8, (void*)&fn_1_1CD0A4, 0);
        refRelease(sp8);
    }
}

extern "C" void fn_1_1CA628(Self* self, s32 arg1, s32 arg2, u8 arg3, u8 arg4) {
    if (arg3 != 0) {
        if (*(u32*)((char*)lbl_1_bss_4C070 + 0x2C) != 0) {
            void* spC = fn_1_1A2CC4(lbl_1_bss_4C070);

            refAdd(spC);
            fn_1_1A317C(*(void**)((char*)spC + 0x28));
            refRelease(spC);
        }
        fn_1_1A6C80(lbl_1_bss_4C070, arg1, arg2, arg4);
        return;
    }
    self->f4 = 1;
    self->f8 = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 0xC);
    self->f8 = self->f8 + *(u32*)(lbl_1_data_265E4 + 0xC);
    self->fC = arg1;
    self->f10 = arg2;
    self->f14 = arg4;
    if (*(u32*)((char*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* sp8 = fn_1_1A2CC4(lbl_1_bss_4C070);

        refAdd(sp8);
        fn_1_1A317C(*(void**)((char*)sp8 + 0x28));
        fn_1_1C35F4(sp8, (void*)&fn_1_1CAC08, 0);
        refRelease(sp8);
    }
}

extern "C" void fn_1_1CA7AC(Self* self) {
    u32 old8;

    self->f4 = 2;
    self->f8 = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 0xC);
    old8 = self->f8;
    self->f8 = old8 + *(u32*)(lbl_1_data_265E4 + 0x10);
    fn_1_1CA804(self, lbl_1_data_265E4, old8);
}

extern "C" void fn_1_1CA804(Self* self, void* a2, u32 a3) {
    (void)a2;
    (void)a3;
    if (*(u32*)((char*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* sp8 = fn_1_1A2CC4(lbl_1_bss_4C070);

        refAdd(sp8);
        fn_1_1C35F4(sp8, (void*)&fn_1_1CAC08, 0);
        fn_1_1C35F4(sp8, (void*)&fn_1_1CCD08, 0);
        refRelease(sp8);
    }
    fn_1_1CA8C4(self, *(s32*)(lbl_1_data_265E4 + 0x10));
}

extern "C" void fn_1_1CA8C4(Self* self, s32 arg1) {
    s32 i;

    for (i = 0; i < self->f20; i++) {
        fn_1_1CB4F0(self->f18[i], arg1);
    }
    for (i = 0; i < self->f34; i++) {
        fn_1_1CCC54(self->f2C[i], arg1);
    }
}

extern "C" void fn_1_1CA958(Self* self) {
    s32 i;

    for (i = self->f20 - 1; i >= 0; i--) {
        fn_1_1CB2FC(self->f18[i]);
    }
    self->f20 = 0;
    for (i = 0; i < self->f34; i++) {
        fn_1_1CCC3C(self->f2C[i]);
    }
    self->f34 = 0;
}

extern "C" void fn_1_1CA9EC(Self* self) {
    s32 i;

    for (i = self->f20 - 1; i >= 0; i--) {
        fn_1_1CB2FC(self->f18[i]);
    }
    self->f20 = 0;
    for (i = 0; i < self->f34; i++) {
        fn_1_1CCC3C(self->f2C[i]);
    }
    self->f34 = 0;
    if (self->f4 == 1) {
        fn_1_1A6C80(lbl_1_bss_4C070, self->fC, self->f10, self->f14);
        self->fC = 0;
    } else if (self->f4 == 2) {
        if (*(u32*)((char*)lbl_1_bss_4C070 + 0x2C) != 0) {
            void* sp8 = fn_1_1A2CC4(lbl_1_bss_4C070);

            refAdd(sp8);
            fn_1_1C35F4(sp8, (void*)&fn_1_1CD0A4, 0);
            refRelease(sp8);
        }
        fn_1_1A2D64();
    }
    self->f4 = 0;
}

extern "C" void fn_1_1CAB38(Self* self, void* arg1) {
    if (arg1 != 0 && *(u32*)((char*)arg1 + 0x30) == 0 &&
        *(s32*)((char*)lbl_1_bss_28B0 + 0x60) == 7) {
        fn_1_1CC2B4(self->f38, arg1);
    }
}
