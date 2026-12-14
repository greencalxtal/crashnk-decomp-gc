// REL unit .text 0x2531E4..0x253FE0: fn_1_2531E4
// slot-12 first-match search; fn_1_253268 name find
// via fn_1_239428; fn_1_2532EC subspace parser
// (fn_1_252930 token reads, fn_1_25585C/255EA8/
// 2559BC/255FD4/255C2C/2557A8 field reads, factory
// singletons at lbl_1_bss_66898, resolver/action/
// collection dispatch loop, fn_1_2AA8A4 finish);
// fn_1_253A20 singleton cleanup; fn_1_253AD0
// deleting dtor; fn_1_253CB4 ctor; fn_1_253D54
// vector assign-from-range (fprintf+abort throw).

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_19810[];
extern char lbl_1_rodata_19818[];
extern char lbl_1_rodata_19824[];
extern char lbl_1_rodata_19834[];
extern char lbl_1_rodata_19854[];
extern char lbl_1_rodata_19870[];
extern char lbl_1_rodata_19880[];
extern char lbl_1_rodata_1988C[];
extern char lbl_1_rodata_198AC[];
extern char lbl_1_rodata_198C0[];
extern char lbl_1_rodata_198EC[];
extern char lbl_1_rodata_198FC[];
extern char lbl_1_rodata_1990C[];
extern char lbl_1_rodata_1992C[];
extern char lbl_1_rodata_1994C[];
extern char lbl_1_rodata_1995C[];
extern char lbl_1_rodata_1997C[];
extern char lbl_1_rodata_19988[];
extern char lbl_1_rodata_199AC[];
extern char lbl_1_rodata_1988C[];
extern char lbl_1_rodata_198C0[];
extern char lbl_1_rodata_198EC[];
extern char lbl_1_rodata_1995C[];
extern char lbl_1_rodata_1997C[];
extern char lbl_1_rodata_19988[];
extern char lbl_1_data_35414[];
extern s32 lbl_1_data_35410;
extern char lbl_1_bss_66898[];
extern void* lbl_1_bss_66474;
extern char __files[];
extern void fn_1_2588C4(void);

typedef u32 (*Slot12Fn)(void* self, s32 arg);
typedef void (*Slot2Fn)(void* self, int one);
typedef void (*Slot10Fn)(void* self, void* arg);
typedef void* (*Slot16Fn)(void* self);
typedef void (*Slot7Fn)(void* self, void* arg, int zero);
typedef void* (*MakeFn)(void* self);

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void fprintf(void* f, const char* fmt, ...);
void abort(void);
}

extern "C" {
u32 fn_1_2531E4(void* arg0, s32 arg1);
void* fn_1_253268(void* arg0, s32 arg1);
void fn_1_2532EC(void* arg0, void* arg1);
void fn_1_253A20(void);
void* fn_1_253AD0(void* arg0, s16 arg1);
void* fn_1_253CB4(void* arg0, s32 arg1);
void fn_1_253D54(void* arg0, void* arg1, void* arg2);
void* fn_1_236CD0(s32 size, int align);
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* ptr);
void* fn_1_236F64(void* ptr, s32 size, int align);
s32 fn_1_239428(const char* a, const char* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_23A71C(void* a, void* b);
u32* fn_1_23FD1C(void* a, void* b, void* c);
void* fn_1_23FDB4(void* self);
void fn_1_2416E0(void* self, const char* a, void* b, const char* c);
void fn_1_2417DC(const char* msg);
void fn_1_2417E0(void* a, void* b);
void fn_1_2419B0(void* self, const char* msg);
void fn_1_241A70(void* self, int zero);
void* fn_1_2419F0(void* self, void* a);
void* fn_1_241B54(void* self);
void fn_1_241DB4(void* self, void* arg1);
void* fn_1_241F74(void* self, void* arg0);
void* fn_1_2440F8(void* self, void* arg1);
void* fn_1_2443A4(void* self, void* arg0);
void* fn_1_246950(void* a, void* b, void* c);
void* fn_1_2469E8(void* a);
void* fn_1_24E1BC(void* a, void* b, void* c);
void* fn_1_24E254(void* a);
u8 fn_1_252604(void* tok, const char* str);
u8 fn_1_2526B8(void* tok, const char* str);
void fn_1_2528AC(void* tok, s32 minus1);
void fn_1_252930(void* tok, const char* str, s32 zero);
void fn_1_253FE0(void* self, int zero);
void fn_1_2557A8(void* arg1, void* out);
void fn_1_25585C(void* arg1, void* tok);
void fn_1_2559BC(void* arg1, void* tok);
void fn_1_255C2C(void* arg1, void* out);
void fn_1_255EA8(void* arg1, f32* out);
void fn_1_255FD4(void* arg1, void* a, void* b);
void* fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void* fn_1_27AF40(void* self, f32 v);
void* fn_1_2A8BA8(void* self, void* arg);
void* fn_1_2AA0C4(void* self, void* arg);
void fn_1_2AA8A4(void* self, int one);
void fn_1_2AA8AC(void* self, void* arg);
void fn_1_2AADA4(void* a, void* b);
void fn_1_383CC(void* vec);
}

extern "C" u32 fn_1_2531E4(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    void** p = *(void***)(arg0 + 0x100);
    u32 result = 0;
    while (p < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
        void* obj = *p;
        result = ((Slot12Fn*)(*(char**)obj))[12](obj, arg1);
        if (result != 0) {
            break;
        }
        p++;
    }
    return result;
}

extern "C" void* fn_1_253268(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    void** p = *(void***)(arg0 + 0x100);
    while (p < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
        void* obj = *p;
        if (fn_1_239428(*(char**)((char*)obj + 0x14),
                        (const char*)arg1) == 0) {
            return obj;
        }
        p++;
    }
    return 0;
}

extern "C" void fn_1_253A20(void) {
    char* bss = lbl_1_bss_66898;
    void* o1 = *(void**)(bss + 0xC);
    if (o1 != 0) {
        if (o1 != 0) {
            ((Slot2Fn*)(*(char**)o1))[2](o1, 1);
        }
        *(void**)(bss + 0xC) = 0;
    }
    void* o2 = *(void**)(bss + 0x10);
    if (o2 != 0) {
        if (o2 != 0) {
            ((Slot2Fn*)(*(char**)o2))[2](o2, 1);
        }
        *(void**)(bss + 0x10) = 0;
    }
    void* o3 = *(void**)(bss + 0x14);
    if (o3 != 0) {
        if (o3 != 0) {
            ((Slot2Fn*)(*(char**)o3))[2](o3, 1);
        }
        *(void**)(bss + 0x14) = 0;
    }
}

extern "C" void* fn_1_253CB4(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35414;
    *(s32*)(arg0 + 0xF8) = 0;
    *(s32*)(arg0 + 0xFC) = 0;
    *(s32*)(arg0 + 0x100) = 0;
    *(s32*)(arg0 + 0x104) = 0;
    *(s32*)(arg0 + 0x108) = 0;
    *(s32*)(arg0 + 0x10C) = 0;
    *(s32*)(arg0 + 0x110) = 0;
    *(s32*)(arg0 + 0x114) = 0;
    *(s32*)(arg0 + 0x118) = 0;
    fn_1_2419F0(arg0_, lbl_1_data_35414);
    *(void**)(arg0 + 0xF0) = (void*)arg1;
    *(s32*)(arg0 + 0x124) = 0;
    *(s32*)(arg0 + 0x11C) = 0;
    *(s32*)(arg0 + 0x120) = 0;
    lbl_1_data_35410 += 1;
    return arg0_;
}

extern "C" void* fn_1_253AD0(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35414;
        void* res = *(void**)(arg0 + 0xF4);
        if (res != 0) {
            if (res != 0) {
                ((Slot2Fn*)(*(char**)res))[2](res, 1);
            }
        }
        void** p = *(void***)(arg0 + 0x100);
        while (p < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
            void* obj = *p;
            if (obj != 0) {
                ((Slot2Fn*)(*(char**)obj))[2](obj, 1);
            }
            p++;
        }
        void** p2 = *(void***)(arg0 + 0x10C);
        while (p2 < *(void***)(arg0 + 0x10C) + *(s32*)(arg0 + 0x108)) {
            void* obj = *p2;
            if (obj != 0) {
                ((Slot2Fn*)(*(char**)obj))[2](obj, 1);
            }
            p2++;
        }
        void* o11c = *(void**)(arg0 + 0x11C);
        if (o11c != 0) {
            ((Slot2Fn*)(*(char**)o11c))[2](o11c, 1);
        }
        void* o120 = *(void**)(arg0 + 0x120);
        if (o120 != 0) {
            ((Slot2Fn*)(*(char**)o120))[2](o120, 1);
        }
        if (arg0 + 0x110 != 0) {
            if (arg0 + 0x110 != 0) {
                if (arg0 + 0x110 != 0) {
                    fn_1_253FE0(arg0 + 0x110, 0);
                }
            }
        }
        if (arg0 + 0x104 != 0) {
            if (arg0 + 0x104 != 0) {
                if (arg0 + 0x104 != 0) {
                    if (arg0 + 0x104 != 0) {
                        if (*(void**)(arg0 + 0x10C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x10C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0xF8 != 0) {
            if (arg0 + 0xF8 != 0) {
                if (arg0 + 0xF8 != 0) {
                    if (arg0 + 0xF8 != 0) {
                        if (*(void**)(arg0 + 0x100) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x100));
                        }
                    }
                }
            }
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void fn_1_253D54(void* arg0_, void* begin_, void* end_) {
    char* arg0 = (char*)arg0_;
    char* begin = (char*)begin_;
    char* end = (char*)end_;
    s32 count = (s32)((end - begin) / 8);
    if ((u32)count <= *(u32*)(arg0 + 0)) {
        s32* countPtr;
        if (*(u32*)(arg0 + 4) < (u32)count) {
            countPtr = (s32*)(arg0 + 4);
        } else {
            countPtr = &count;
        }
        char* dstBase = *(char**)(arg0 + 8);
        char* dstEnd = dstBase + *countPtr * 8;
        char* dst = dstBase;
        s32 copyCount = *countPtr;
        if (dstBase < dstEnd) {
            u32 groups = (u32)copyCount / 8;
            u32 ctr = groups;
            char* s = begin;
            if (groups != 0) {
                do {
                    for (s32 o = 0; o < 0x40; o += 4) {
                        *(s32*)(dst + o) = *(s32*)(s + o);
                    }
                    s += 0x40;
                    dst += 0x40;
                    ctr -= 1;
                } while (ctr != 0);
                copyCount &= 7;
            }
            if (copyCount != 0) {
                u32 ctr2 = (u32)copyCount;
                do {
                    *(s32*)(dst + 0) = *(s32*)(s + 0);
                    *(s32*)(dst + 4) = *(s32*)(s + 4);
                    s += 8;
                    dst += 8;
                    ctr2 -= 1;
                } while (ctr2 != 0);
            }
        }
        if ((u32)count < *(u32*)(arg0 + 4)) {
            char* tailEnd = *(char**)(arg0 + 8) +
                            *(s32*)(arg0 + 4) * 8;
            u32 ctr3 = (u32)((tailEnd + 7 - dst) / 8);
            if (dst < tailEnd) {
                do {
                    ctr3 -= 1;
                } while (ctr3 != 0);
            }
            *(s32*)(arg0 + 4) = count;
            return;
        }
        if (*(u32*)(arg0 + 4) < (u32)count) {
            char* s = begin + (dst - dstBase);
            while (s != end) {
                if (dst != 0) {
                    *(s32*)(dst + 0) = *(s32*)(s + 0);
                    *(s32*)(dst + 4) = *(s32*)(s + 4);
                }
                s += 8;
                dst += 8;
                *(u32*)(arg0 + 4) = *(u32*)(arg0 + 4) + 1;
            }
        }
        return;
    }
    if ((u32)count > 0x1FFFFFFF) {
        fprintf(__files + 0xA0, lbl_1_rodata_199AC, __files);
        abort();
    }
    fn_1_383CC(arg0_);
    if (*(void**)(arg0 + 8) != 0) {
        fn_1_236D24(*(void**)(arg0 + 8));
        *(void**)(arg0 + 8) = 0;
        *(u32*)(arg0 + 0) = 0;
    }
    *(void**)(arg0 + 8) = fn_1_236CD0(count * 8, 0xE);
    *(u32*)(arg0 + 0) = (u32)count;
    {
        char* dst = *(char**)(arg0 + 8);
        char* s = begin;
        while (s != end) {
            if (dst != 0) {
                *(s32*)(dst + 0) = *(s32*)(s + 0);
                *(s32*)(dst + 4) = *(s32*)(s + 4);
            }
            s += 8;
            dst += 8;
            *(u32*)(arg0 + 4) = *(u32*)(arg0 + 4) + 1;
        }
    }
}

extern "C" void fn_1_2532EC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char tok64[12];
    char tok58[12];
    char tok4C[12];
    char tok10byte[4];
    char tok40[12];
    char tok34[12];
    char tok28[12];
    f32 gravFloat;
    f32 shortFreq;
    f32 longFreq;
    char vec70[16];
    fn_1_255FD4(arg1_, arg0 + 0x18, lbl_1_bss_66898);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    fn_1_252930(tok64, lbl_1_rodata_19810, 0);
    fn_1_25585C(arg1_, tok64);
    fn_1_2528AC(tok64, -1);
    fn_1_255C2C(arg1_, vec70);
    fn_1_252930(tok58, lbl_1_rodata_19818, 0);
    fn_1_25585C(arg1_, tok58);
    fn_1_2528AC(tok58, -1);
    fn_1_255EA8(arg1_, &gravFloat);
    if (*(s32*)(arg1 + 8) >= 0x53C) {
        fn_1_252930(tok4C, lbl_1_rodata_19824, 0);
        fn_1_25585C(arg1_, tok4C);
        fn_1_2528AC(tok4C, -1);
        fn_1_2557A8(arg1_, tok10byte);
        if (*(u8*)tok10byte != 0) {
            fn_1_252930(tok40, lbl_1_rodata_19834, 0);
            fn_1_25585C(arg1_, tok40);
            fn_1_2528AC(tok40, -1);
            fn_1_255EA8(arg1_, &shortFreq);
            fn_1_252930(tok34, lbl_1_rodata_19854, 0);
            fn_1_25585C(arg1_, tok34);
            fn_1_2528AC(tok34, -1);
            fn_1_255EA8(arg1_, &longFreq);
        }
    }
    {
        char* f0obj = *(char**)(arg0 + 0xF0);
        void* (*makeFn)(void*) = *(void* (**)(void*))(f0obj + 0x12C);
        void* made;
        if (makeFn != 0) {
            made = makeFn(*(void**)(f0obj + 0x120));
        } else if (*(u8*)(f0obj + 0x128) != 0) {
            void* tmp = fn_1_236D64(0x90, 0xD);
            *(s32*)((char*)tmp + 4) = 0x90;
            if (tmp != 0) {
                tmp = fn_1_2A8BA8(tmp, *(void**)(f0obj + 0x120));
            }
            made = tmp;
        } else {
            void* tmp = fn_1_236D64(0x90, 0xD);
            *(s32*)((char*)tmp + 4) = 0x90;
            if (tmp != 0) {
                tmp = fn_1_2AA0C4(tmp, *(void**)(f0obj + 0x120));
            }
            made = tmp;
        }
        *(void**)(arg0 + 0x124) = made;
    }
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0x124));
    fn_1_2AA8AC(*(void**)(arg0 + 0x124), vec70);
    {
        void* grav = fn_1_236D64(0x18, 0x13);
        *(s32*)((char*)grav + 4) = 0x18;
        if (grav != 0) {
            grav = fn_1_27AF40(grav, gravFloat);
        }
        fn_1_23A71C(lbl_1_bss_66474, grav);
        *(void**)(*(char**)(arg0 + 0x124) + 0x70) = grav;
    }
    if (*(s32*)(arg1 + 8) >= 0x53C) {
        if (*(u8*)tok10byte != 0) {
            char* deact = *(char**)(*(char**)(arg0 + 0x124) + 0x84);
            f32 bss4 = *(f32*)(lbl_1_bss_66898 + 4);
            if (shortFreq != 0.0f) {
                *(f32*)(deact + 0x1C) = 1.0f / shortFreq;
            } else {
                *(f32*)(deact + 0x1C) = bss4;
            }
            if (*(f32*)(deact + 0x1C) == bss4 &&
                *(f32*)(deact + 0x20) == bss4) {
                *(u8*)(deact + 0x34) = 0;
            }
            if (longFreq != 0.0f) {
                *(f32*)(deact + 0x20) = 1.0f / longFreq;
            } else {
                *(f32*)(deact + 0x20) = bss4;
            }
            if (*(f32*)(deact + 0x1C) == bss4 &&
                *(f32*)(deact + 0x20) == bss4) {
                *(u8*)(deact + 0x34) = 0;
            }
        } else {
            *(u8*)(*(char**)(*(char**)(arg0 + 0x124) + 0x84) + 0x34) = 0;
        }
    }
    fn_1_252930(tok28, lbl_1_rodata_19880, 0);
    fn_1_25585C(arg1_, tok28);
    fn_1_2528AC(tok28, -1);
    fn_1_2559BC(arg1_, arg0 + 0xE0);
    if (*(void**)(lbl_1_bss_66898 + 0x14) == 0) {
        void* tmp = fn_1_236D64(0x14, 0x1A);
        *(s32*)((char*)tmp + 4) = 0x14;
        if (tmp != 0) {
            tmp = fn_1_24E254(tmp);
        }
        *(void**)(lbl_1_bss_66898 + 0x14) = tmp;
    }
    *(void**)(arg0 + 0xF4) = fn_1_24E1BC(*(void**)(lbl_1_bss_66898 + 0x14),
                                         arg0 + 0xE0, arg0_);
    {
        void* resolver = *(void**)(arg0 + 0xF4);
        if (resolver == 0) {
            fn_1_2419B0(arg0_, lbl_1_rodata_1988C);
        } else {
            ((Slot10Fn*)(*(char**)resolver))[10](resolver, arg1_);
            fn_1_2AADA4(*(void**)(arg0 + 0x124),
                       *(void**)((char*)resolver + 0xF4));
        }
    }
    for (;;) {
        fn_1_2559BC(arg1_, arg0 + 0xE0);
        if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_19870) == 0) {
            break;
        }
        u8 handled = 0;
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_198AC) != 0) {
            fn_1_2559BC(arg1_, arg0 + 0xE0);
            if (*(void**)(lbl_1_bss_66898 + 0xC) == 0) {
                void* tmp = fn_1_236D64(0x14, 0x1A);
                *(s32*)((char*)tmp + 4) = 0x14;
                if (tmp != 0) {
                    tmp = fn_1_2469E8(tmp);
                }
                *(void**)(lbl_1_bss_66898 + 0xC) = tmp;
            }
            void* coll = fn_1_246950(*(void**)(lbl_1_bss_66898 + 0xC),
                                     arg0 + 0xE0, arg0_);
            if (coll == 0) {
                fn_1_2416E0(arg0_,
                            lbl_1_rodata_198C0,
                            arg1_, lbl_1_rodata_198EC);
            } else {
                ((Slot10Fn*)(*(char**)coll))[10](coll, arg1_);
                void* savedColl = coll;
                fn_1_23A1C8(arg0 + 0xF8,
                            *(char**)(arg0 + 0x100) +
                                *(s32*)(arg0 + 0xFC) * 4,
                            1, &savedColl);
                char* sub = *(char**)(arg0 + 0x124);
                void* subArg = ((Slot16Fn*)(*(char**)coll))[16](coll);
                ((Slot7Fn*)(*(char**)sub))[7](sub, subArg, 0);
            }
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_198FC) != 0) {
            fn_1_255FD4(arg1_, arg0 + 0x18, lbl_1_bss_66898);
            fn_1_255FD4(arg1_, arg0 + 0x18, lbl_1_bss_66898);
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_1990C) != 0) {
            void* tmp = fn_1_236D64(0x100, 0x1A);
            *(s32*)((char*)tmp + 4) = 0x100;
            if (tmp != 0) {
                tmp = fn_1_2443A4(tmp, arg0_);
            }
            *(void**)(arg0 + 0x11C) = tmp;
            fn_1_2440F8(tmp, arg1_);
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_1992C) != 0) {
            void* tmp = fn_1_236D64(0x100, 0x1A);
            *(s32*)((char*)tmp + 4) = 0x100;
            if (tmp != 0) {
                tmp = fn_1_241F74(tmp, arg0_);
            }
            *(void**)(arg0 + 0x120) = tmp;
            fn_1_241DB4(tmp, arg1_);
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_1994C) != 0) {
            fn_1_2559BC(arg1_, arg0 + 0xE0);
            if (*(void**)(lbl_1_bss_66898 + 0x10) == 0) {
                void* tmp = fn_1_236D64(0x14, 0x1A);
                *(s32*)((char*)tmp + 4) = 0x14;
                if (tmp != 0) {
                    tmp = fn_1_23FDB4(tmp);
                }
                *(void**)(lbl_1_bss_66898 + 0x10) = tmp;
            }
            void* act = fn_1_23FD1C(*(void**)(lbl_1_bss_66898 + 0x10),
                                    arg0 + 0xE0, arg0_);
            if (act == 0) {
                fn_1_2416E0(arg0_, lbl_1_rodata_1995C,
                            arg1_, lbl_1_rodata_1997C);
            } else {
                ((Slot10Fn*)(*(char**)act))[10](act, arg1_);
                void* savedAct = act;
                fn_1_23A1C8(arg0 + 0x104,
                            *(char**)(arg0 + 0x10C) +
                                *(s32*)(arg0 + 0x108) * 4,
                            1, &savedAct);
            }
            handled = 1;
        }
        if (handled == 0) {
            fn_1_2417DC(lbl_1_rodata_19988);
        }
    }
    fn_1_2AA8A4(*(void**)(arg0 + 0x124), 1);
}
