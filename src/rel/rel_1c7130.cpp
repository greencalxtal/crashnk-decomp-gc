// REL unit .text 0x1C7130..0x1C76A4 (from tu_1c7130).
//
// fn_1_1C7130(arg0, arg1 s16): if arg0: if *(arg0+8): obj28 =
//   *(arg0+0x28); release *(obj28+0xC) if set; *(obj28+0xC) = 0;
//   node = *(*(*lbl_1_bss_4604+8)); sp8 = intern("scene"@26348);
//   spC = intern("overlays1"@26350) where intern(s) is: if s (the
//   addic. address test in retail): if lbl_802333A8==0:
//   t = fn_80046988(0x10); if t: t = fn_8004679C(); lbl = t;
//   return fn_800468DC(lbl, s, &lbl) (three arguments). Then
//   fn_80166B74(node, *(arg0+0x28)); fn_80166BF0(node, sp8,
//   *(arg0+0x28)); fn_80166BF0(node, *(arg0+0x28), spC); string-
//   header release of spC then sp8: if p: hdr=p-8; cnt =
//   *(hdr+4)-1; *(hdr+4)=cnt; if cnt==0:
//   fn_8006BD54(*(hdr), hdr) (two arguments: block and header).
//   Then the 2x3 entry loops at +0x34/+0x60/+0x78 (fn_1_69010(
//   *lbl_1_bss_16CB0) + clear word, slot8(-1) + slot2C via
//   *(arg0+0) for f60/f78, clear), the 3-iteration loop at
//   +0x4C/+0x58/+0x5B, releases+clears of +0x28/+0x08/+0x0C/
//   +0x10/+0x14, the +0x1C/+0x18 release-clear loop (2 iterations,
//   do-while with r25=1), embedded-member guarded releases of
//   +0x28/+0x20 (addic. self+off guards), fn_80006FAC(arg0+0x18,
//   &fn_1_19BE98, 4, 2), embedded releases of +0x14/+0x10/+0x0C/
//   +0x08, and if ((s16)arg1 > 0) fn_80006E00(arg0). Return arg0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef short s16;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    void* f0;        // 0x00
    char pad4[4];
    RefObj* f8;      // 0x08
    RefObj* fC;      // 0x0C
    RefObj* f10;     // 0x10
    RefObj* f14;     // 0x14
    char pad18[8];   // array base for 06FAC at +0x18
    RefObj* f20;     // 0x20
    char pad24[4];
    RefObj* f28;     // 0x28
};

extern "C" {
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_16CB0;
extern u32 lbl_802333A8;
extern char lbl_1_data_26348[];
extern char lbl_1_data_26350[];
u32 fn_80046988(s32 a);
u32 fn_8004679C(u32 self);
void* fn_800468DC(u32 a, void* b, void* c);
void fn_8006BD54(void* block, void* header);
void fn_800590E4(void* p);
void fn_1_69010(void* a, void* handle);
void fn_80166B74(void* a, void* b);
void fn_80166BF0(void* a, void* b, void* c);
void fn_80006FAC(void* a, void* b, s32 c, s32 d);
void fn_80006E00(void* a);
void fn_1_19BE98(void);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void releaseString(void* p) {
    if (p != 0) {
        char* hdr = (char*)p - 8;
        s32 cnt = *(s32*)(hdr + 4) - 1;

        *(s32*)(hdr + 4) = cnt;
        if (cnt == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
}

static inline void* intern7130(char* s) {
    void* result = 0;

    if (s != 0) {
        if (lbl_802333A8 == 0) {
            u32 t = fn_80046988(0x10);

            if (t != 0) {
                t = fn_8004679C(t);
            }
            lbl_802333A8 = t;
        }
        result = fn_800468DC(lbl_802333A8, s, &lbl_802333A8);
    }
    return result;
}

extern "C" Self* fn_1_1C7130(Self* arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg0->f8 != 0) {
            RefObj* obj28 = arg0->f28;
            void* node;
            void* sp8;
            void* spC;

            refRelease(*(RefObj**)((char*)obj28 + 0xC));
            *(void**)((char*)obj28 + 0xC) = 0;
            node = *(void**)(*(void**)((char*)lbl_1_bss_4604 + 8));
            sp8 = intern7130(lbl_1_data_26348);
            spC = intern7130(lbl_1_data_26350);
            fn_80166B74(node, arg0->f28);
            fn_80166BF0(node, sp8, arg0->f28);
            fn_80166BF0(node, arg0->f28, spC);
            releaseString(spC);
            releaseString(sp8);
        }
        {
            u32 outer;
            s32 ooff = 0;

            for (outer = 0; outer < 2; outer++) {
                u32 inner;
                s32 ioff = 0;

                for (inner = 0; inner < 3; inner++) {
                    char* entry = (char*)arg0 + ooff + ioff;

                    if (*(u32*)(entry + 0x34) != 0) {
                        fn_1_69010(lbl_1_bss_16CB0, *(void**)(entry + 0x34));
                        *(u32*)(entry + 0x34) = 0;
                    }
                    {
                        void* p60 = *(void**)(entry + 0x60);
                        if (p60 != 0) {
                            void** vt = *(void***)p60;
                            void* owner;

                            ((void (*)(void*, s32))vt[8 / 4])(p60, -1);
                            owner = arg0->f0;
                            vt = *(void***)owner;
                            ((void (*)(void*, void*))vt[0x2C / 4])(
                                owner, *(void**)(entry + 0x60));
                            *(void**)(entry + 0x60) = 0;
                        }
                    }
                    {
                        void* p78 = *(void**)(entry + 0x78);
                        if (p78 != 0) {
                            void** vt = *(void***)p78;
                            void* owner;

                            ((void (*)(void*, s32))vt[8 / 4])(p78, -1);
                            owner = arg0->f0;
                            vt = *(void***)owner;
                            ((void (*)(void*, void*))vt[0x2C / 4])(
                                owner, *(void**)(entry + 0x78));
                            *(void**)(entry + 0x78) = 0;
                        }
                    }
                    ioff += 4;
                }
                ooff += 0xC;
            }
        }
        {
            u32 idx;
            s32 off = 0;

            for (idx = 0; idx < 3; idx++) {
                if (*(u32*)((char*)arg0 + off + 0x4C) != 0) {
                    fn_1_69010(lbl_1_bss_16CB0, *(void**)((char*)arg0 + off + 0x4C));
                    *(u32*)((char*)arg0 + off + 0x4C) = 0;
                    *(u8*)((char*)arg0 + idx + 0x58) = 0;
                    *(u8*)((char*)arg0 + idx + 0x5B) = 0;
                }
                off += 4;
            }
        }
        refRelease(arg0->f28);
        arg0->f28 = 0;
        refRelease(arg0->f8);
        arg0->f8 = 0;
        refRelease(arg0->fC);
        arg0->fC = 0;
        refRelease(arg0->f10);
        arg0->f10 = 0;
        refRelease(arg0->f14);
        arg0->f14 = 0;
        {
            s32 cnt = 1;
            s32 off = 4;

            do {
                s32 o = off + 0x18;
                refRelease(*(RefObj**)((char*)arg0 + o));
                cnt--;
                *(RefObj**)((char*)arg0 + o) = 0;
                off -= 4;
            } while (cnt >= 0);
        }
        if ((char*)arg0 + 0x28 != 0) {
            refRelease(arg0->f28);
        }
        if ((char*)arg0 + 0x20 != 0) {
            refRelease(arg0->f20);
        }
        fn_80006FAC((char*)arg0 + 0x18, (void*)&fn_1_19BE98, 4, 2);
        if ((char*)arg0 + 0x14 != 0) {
            refRelease(arg0->f14);
        }
        if ((char*)arg0 + 0x10 != 0) {
            refRelease(arg0->f10);
        }
        if ((char*)arg0 + 0xC != 0) {
            refRelease(arg0->fC);
        }
        if ((char*)arg0 + 8 != 0) {
            refRelease(arg0->f8);
        }
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
