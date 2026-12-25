// REL unit .text 0x24F604..0x250688 region (9 functions):
// collection serialize (fn_1_24F604: fn_1_23FA88
// RIGIDBODY COLLECTION strings at 19284, slot+0x24 loop
// plus the +0x100 object when non-null, returns
// fn_1_23FA04==0), finders fn_1_24F6D0 (via fn_1_24E5D0),
// fn_1_24F748 (via fn_1_24E658), fn_1_24F7C0 (ctr-loop
// compare of entry+0x100 field), fn_1_24F808 (fn_1_239428
// match or retry with fn_1_239654() string, freeing it),
// fn_1_24F8D4 BEGIN_COLLECTION serialize (slot+0x2C on
// +0x100, REFRESH_RATE constant float 192D0, rigidbody
// loop via fn_1_24E6DC, NO_COLLISION pair list walk via
// fn_1_23A7E4, END_COLLECTION flag 1),
// fn_1_24FADC parse (alloc 0xA8 + fn_1_293D7C(alloc),
// ODE_SOLVER via fn_1_24BBB4 with Euler fallback,
// slot+0x28, REFRESH_RATE, fn_1_293F64, BEGIN_RIGID_BODY
// loop with fn_1_24F4D4(made,arg0)+fn_1_24EC0C+fn_1_288404,
// NO_COLLISION loop via slot+0x30 ids + fn_1_25057C,
// nested pair walk with fn_1_27B1D4), fn_1_24FF34
// teardown (slot+0x08 calls, fn_1_250158 when +0x10C
// nonzero, fn_1_236D24 free of +0xFC, fn_1_24686C,
// fn_1_236F64 when s16 arg positive), fn_1_250074
// constructor (fn_1_2468D4(self), vtable 35264,
// fn_1_250688(self+0x108,&a,&b), fn_1_2419F0, counter
// 35260++). Arguments checked against the retail
// registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern void* lbl_1_bss_667F8;
extern f32 lbl_1_rodata_192D0;
extern s32 lbl_1_data_35260;
extern char lbl_1_data_35264[];
extern char lbl_1_rodata_19284[];
extern char lbl_1_rodata_1929C[];
extern char lbl_1_rodata_192B0[];
extern char lbl_1_rodata_192C0[];
extern char lbl_1_rodata_192D4[];
extern char lbl_1_rodata_192E4[];
extern char lbl_1_rodata_192F4[];
extern char lbl_1_rodata_19300[];
extern char lbl_1_rodata_19308[];
extern char lbl_1_rodata_1931C[];
extern char lbl_1_rodata_19340[];

extern "C" {
s32 fn_1_24F604(void* arg0, void* arg1);
void* fn_1_24F6D0(void* arg0, void* arg1);
void* fn_1_24F748(void* arg0, void* arg1);
void* fn_1_24F7C0(void* arg0, u32 arg1);
void* fn_1_24F808(void* arg0, void* arg1);
void fn_1_24F8D4(void* arg0, void* arg1);
void fn_1_24FADC(void* arg0, void* arg1);
void* fn_1_24FF34(void* arg0, s16 arg1);
void* fn_1_250074(void* arg0);
void fn_1_23FA88(void* a, const char* str, void* id);
void fn_1_2418B4(void* a, void* b);
unsigned char fn_1_23FA04(void* a);
void* fn_1_24E5D0(void* a, void* b);
void* fn_1_24E658(void* a, void* b);
s32 fn_1_239428(void* a, void* b);
void* fn_1_23960C(void* str);
void* fn_1_239654(void* str);
void fn_1_236D24(void* p);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_24E6DC(void* a, void* b);
void fn_1_23A7E4(void* iter);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
unsigned char fn_1_2526B8(void* a, void* b);
unsigned char fn_1_252604(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void fn_1_2417DC(const char* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_293D7C(void* self);
void fn_1_23A71C(void* list, void* obj);
void* fn_1_24BC4C(void* self);
void* fn_1_24BBB4(void* a, void* b, void* c);
void fn_1_293F64(void* a, void* b);
void* fn_1_24F4D4(void* self, void* arg);
void fn_1_24EC0C(void* a, void* b);
void fn_1_288404(void* a, void* b);
void fn_1_25057C(void* out, void* list, void* pair);
void fn_1_27B1D4(void* a, void* b, void* c);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_250158(void* list, void* node);
void fn_1_24686C(void* self, int zero);
void fn_1_236F64(void* self, void* a, int flag);
void fn_1_2468D4(void* self);
void fn_1_250688(void* list, void* a, void* b);
void fn_1_2419F0(void* self);
}

typedef void (*SlotVoid2)(void* self, void* arg);
typedef u32 (*SlotId2)(void* self, void* arg);
typedef u32 (*SlotId1)(void* self);
typedef void (*SlotOne)(void* self, int one);

extern "C" s32 fn_1_24F604(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_19284, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        ((SlotVoid2*)(*(char**)obj))[9](obj, arg1);
        ptr += 1;
    }
    if (*(void**)(arg0 + 0x100) != 0) {
        char* obj = *(char**)(arg0 + 0x100);
        ((SlotVoid2*)(*(char**)obj))[9](obj, arg1);
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void* fn_1_24F6D0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        void* res = fn_1_24E5D0(*ptr, arg1);
        if (res != 0) {
            return res;
        }
        ptr += 1;
    }
    return 0;
}

extern "C" void* fn_1_24F748(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        void* res = fn_1_24E658(*ptr, arg1);
        if (res != 0) {
            return res;
        }
        ptr += 1;
    }
    return 0;
}

extern "C" void* fn_1_24F7C0(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    char* end = *(char**)(arg0 + 0xFC) + (u32)*(s32*)(arg0 + 0xF8) * 4;
    while (ptr < (char**)end) {
        if (arg1 == *(u32*)(*ptr + 0x100)) {
            return *ptr;
        }
        ptr += 1;
    }
    return 0;
}

extern "C" void* fn_1_24F808(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        if (fn_1_239428(*(void**)(*ptr + 0x14), arg1) == 0) {
            return *ptr;
        }
        void* tmp = fn_1_239654(fn_1_23960C(arg1));
        if (fn_1_239428(*(void**)(*ptr + 0x14), tmp) == 0) {
            fn_1_236D24(tmp);
            return *ptr;
        }
        fn_1_236D24(tmp);
        ptr += 1;
    }
    return 0;
}

extern "C" void fn_1_24F8D4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf3C[3];
    u32 buf30[3];
    fn_1_252930(buf3C, lbl_1_rodata_1929C, 0);
    fn_1_252930(buf30, lbl_1_rodata_192B0, 0);
    void* p = fn_1_2561E8(arg1, buf3C);
    p = fn_1_2561E8(p, buf30);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf30, -1);
    fn_1_2528AC(buf3C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    char* obj100 = *(char**)(arg0 + 0x100);
    ((SlotVoid2*)(*(char**)obj100))[11](obj100, arg1);
    u32 buf24[3];
    fn_1_252930(buf24, lbl_1_rodata_192C0, 0);
    p = fn_1_2561E8(arg1, buf24);
    fn_1_256BC8(p, lbl_1_rodata_192D0);
    fn_1_2528AC(buf24, -1);
    fn_1_256A7C(arg1, 0);
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        fn_1_24E6DC(*ptr, arg1);
        ptr += 1;
    }
    char* iter = *(char**)(arg0 + 0x110);
    while (iter != arg0 + 0x10C) {
        u32 buf18[3];
        fn_1_252930(buf18, lbl_1_rodata_192D4, 0);
        p = fn_1_2561E8(arg1, buf18);
        fn_1_256DA8(p, *(void**)(*(char**)(iter + 0xC) + 0x14));
        fn_1_256DA8(p, *(void**)(*(char**)(iter + 0x10) + 0x14));
        fn_1_2528AC(buf18, -1);
        fn_1_256A7C(arg1, 0);
        fn_1_23A7E4(&iter);
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 bufC[3];
    fn_1_252930(bufC, lbl_1_rodata_192E4, 1);
    p = fn_1_2561E8(arg1, bufC);
    fn_1_2528AC(bufC, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24FADC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* made104 = (char*)fn_1_236D64(0xA8, 8);
    *(s32*)(made104 + 4) = 0xA8;
    void* res104 = made104;
    if (made104 != 0) {
        res104 = fn_1_293D7C(made104);
    }
    *(void**)(arg0 + 0x104) = res104;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0x104));
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_192F4, 0);
    fn_1_25585C(arg1, buf48);
    fn_1_2528AC(buf48, -1);
    fn_1_2559BC(arg1, arg0 + 0xE0);
    if (lbl_1_bss_667F8 == 0) {
        char* made = (char*)fn_1_236D64(0x14, 0x1A);
        *(s32*)(made + 4) = 0x14;
        void* res = made;
        if (made != 0) {
            res = fn_1_24BC4C(made);
        }
        lbl_1_bss_667F8 = res;
    }
    *(void**)(arg0 + 0x100) =
        fn_1_24BBB4(lbl_1_bss_667F8, arg0 + 0xE0, arg0_);
    if (*(void**)(arg0 + 0x100) == 0) {
        u32 buf54[3];
        fn_1_252930(buf54, lbl_1_rodata_19300, 0);
        if (lbl_1_bss_667F8 == 0) {
            char* made = (char*)fn_1_236D64(0x14, 0x1A);
            *(s32*)(made + 4) = 0x14;
            void* res = made;
            if (made != 0) {
                res = fn_1_24BC4C(made);
            }
            lbl_1_bss_667F8 = res;
        }
        *(void**)(arg0 + 0x100) =
            fn_1_24BBB4(lbl_1_bss_667F8, buf54, arg0_);
        fn_1_2528AC(buf54, -1);
    }
    char* obj100 = *(char**)(arg0 + 0x100);
    ((SlotVoid2*)(*(char**)obj100))[10](obj100, arg1);
    u32 buf3C[3];
    fn_1_252930(buf3C, lbl_1_rodata_192C0, 0);
    fn_1_25585C(arg1, buf3C);
    fn_1_2528AC(buf3C, -1);
    f32 refreshRate;
    fn_1_255EA8(arg1, &refreshRate);
    (void)refreshRate;
    fn_1_293F64(*(void**)(arg0 + 0x104),
                *(void**)(*(char**)(arg0 + 0x100) + 0xF4));
    while (1) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19308) == 0) {
            break;
        }
        char* made = (char*)fn_1_236D64(0x10C, 0x1A);
        *(s32*)(made + 4) = 0x10C;
        void* res = made;
        if (made != 0) {
            res = fn_1_24F4D4(made, arg0_);
        }
        void* item = res;
        fn_1_23A1C8(arg0 + 0xF4,
                    *(char**)(arg0 + 0xFC) +
                        (u32)*(s32*)(arg0 + 0xF8) * 4,
                    1, &item);
        fn_1_24EC0C(res, arg1);
        fn_1_288404(*(void**)(arg0 + 0x104),
                    *(void**)((char*)item + 0x100));
    }
    while (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_192D4) != 0) {
        fn_1_255FD4(arg1, arg0 + 0x18);
        u32 id1 = ((SlotId2*)(*(char**)arg0))[12](arg0_, arg0 + 0x18);
        if (id1 == 0) {
            fn_1_2417DC(lbl_1_rodata_1931C);
        }
        fn_1_255FD4(arg1, arg0 + 0x18);
        u32 id2 = ((SlotId2*)(*(char**)arg0))[12](arg0_, arg0 + 0x18);
        if (id2 == 0) {
            fn_1_2417DC(lbl_1_rodata_1931C);
        }
        fn_1_2559BC(arg1, arg0 + 0xE0);
        u32 larger, smaller;
        if (id1 >= id2) {
            larger = id1;
            smaller = id2;
        } else {
            larger = id2;
            smaller = id1;
        }
        u32 pair[2];
        pair[0] = larger;
        pair[1] = smaller;
        struct NoCollisionOut {
            void* p0;
            u8 b8;
        };
        struct NoCollisionOut out1;
        struct NoCollisionOut out2;
        fn_1_25057C(&out1, arg0 + 0x108, pair);
        out2.p0 = out1.p0;
        out2.b8 = out1.b8;
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_192E4) != 0) {
        fn_1_2417DC(lbl_1_rodata_19340);
    }
    void* slot70 =
        *(void**)(*(char**)(*(char**)(arg0 + 0xF0) + 0x124) + 0x70);
    char* iter = *(char**)(arg0 + 0x110);
    while (iter != arg0 + 0x10C) {
        char* collA = *(char**)(iter + 0xC);
        char* collB = *(char**)(iter + 0x10);
        s32 i = 0;
        s32 offA = 0;
        while (i < *(s32*)(collA + 0xF8)) {
            s32 j = 0;
            s32 offB = 0;
            while (j < *(s32*)(collB + 0xF8)) {
                char* primA = *(char**)(*(char**)(collA + 0xFC) + offA);
                char* primB = *(char**)(*(char**)(collB + 0xFC) + offB);
                u32 idA = ((SlotId1*)(*(char**)primA))[14](primA);
                u32 idB = ((SlotId1*)(*(char**)primB))[14](primB);
                fn_1_27B1D4(slot70, (void*)idB, (void*)idA);
                j += 1;
                offB += 4;
            }
            i += 1;
            offA += 4;
        }
        fn_1_23A7E4(&iter);
    }
}

extern "C" void* fn_1_24FF34(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ == 0) {
        return 0;
    }
    *(void**)(arg0 + 0) = lbl_1_data_35264;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* prim = *ptr;
        if (prim != 0) {
            ((SlotOne*)(*(char**)prim))[2](prim, 1);
        }
        ptr += 1;
    }
    if (*(void**)(arg0 + 0x100) != 0) {
        char* obj = *(char**)(arg0 + 0x100);
        ((SlotOne*)(*(char**)obj))[2](obj, 1);
    }
    if (*(s32*)(arg0 + 0x10C) != 0) {
        fn_1_250158(arg0 + 0x108, *(void**)(arg0 + 0x10C));
    }
    if (*(void**)(arg0 + 0xFC) != 0) {
        fn_1_236D24(*(void**)(arg0 + 0xFC));
    }
    fn_1_24686C(arg0_, 0);
    if (arg1 > 0) {
        fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
    }
    return arg0_;
}

extern "C" void* fn_1_250074(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2468D4(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35264;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    void* sp8;
    void* spC;
    fn_1_250688(arg0 + 0x108, &sp8, &spC);
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0x104) = 0;
    *(void**)(arg0 + 0x100) = 0;
    lbl_1_data_35260 += 1;
    return arg0_;
}
