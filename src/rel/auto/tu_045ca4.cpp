// main_rel unit .text 0x45CA4-0x46938 (auto/tu_045ca4): front-end menu/save state.
// Offsets, calls and data references
// were read from the retail disassembly.
// EQUIVALENT, not matching: same calls, offsets, vtable slots and data
// references; register allocation and the jump-table lowering differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define F(p, o) (*(float*)((u8*)(p) + (o)))
// object vtable at +4 (lwz r12,4(obj)); VT0 is the vtable at +0
#define VT(o, off) (*(void**)(*(u8**)((u8*)(o) + 4) + (off)))
#define VT0(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
    extern u8 lbl_1_bss_EA10[];
    extern void* lbl_1_bss_730;
    extern void* lbl_1_bss_4FD8C;
    extern void* lbl_1_bss_84C0;
    extern void* lbl_1_bss_F0A8;
    extern u32 lbl_1_bss_F098;
    extern u8 lbl_1_data_6138[];
    extern u8 lbl_1_data_8F4C[];
    extern u8 lbl_1_data_8F50[];
    extern u8 lbl_1_data_8F60[];
    extern u8 lbl_1_data_2034[];
    extern u8 lbl_1_data_9170[];
    extern const float lbl_1_rodata_143B0;
    extern const float lbl_1_rodata_143B4;

    void* fn_1_136A10(void* a, s32 b);
    void* fn_1_144BDC(void* a, void* b);
    void* fn_1_1A2B38(char* name);
    void fn_1_4B730(void* msg, void* str);
    void fn_1_4B8D4(void* msg, s32 a);
    void* fn_1_4C084(void* msg);
    void fn_1_13A368(char* dst, const char* src, int size);
    void fn_1_13A2DC(u8* buf, s32 n, u8* fmt, ...);
    void fn_1_1677E0(void* a, void* b, u32 c);
    s32 fn_1_1455DC(void* a);
    u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
    void fn_1_49ED0(void* a0, void* a1, void* a2, void* a3, void* a4, s32 a5);
    void fn_1_14CEA4(void* self, void* name);
    void fn_1_14CEDC(void* self, s32 a, s32 b, void* c);
    void fn_1_14CF20(void* self, s32 a, void* b, s32 c, s32 d);
    void fn_1_14CECC(void* self, void* a, void* b);
    unsigned long strlen(const char*);
    char* strstr(const char*, const char*);

    s32 fn_1_45FB0(void* a, s32 b, s32 flag);
    s32 fn_1_46014(void* a, s32 b, s32 flag);
    void fn_1_46078(void* self, u32 sel, void* cb, s32 ctx);
    void fn_1_46570(s32 flag);
    void fn_1_466A8(void);
}

// fn_1_45FB0 and fn_1_46014 are the same two-entry name setter.
static s32 set_name2(s32 flag)
{
    u8* d = lbl_1_data_6138;
    if (flag == 0) {
        fn_1_4B730(d + 0x2E18, fn_1_1A2B38((char*)(d + 0x2E20)));
    } else {
        fn_1_4B730(d + 0x2E18, fn_1_1A2B38((char*)(d + 0x2E28)));
    }
    return 1;
}

extern "C" s32 fn_1_45CA4(void)
{
    u8* r31 = lbl_1_bss_EA10;
    if (P(r31, 0x67C) == 0) {
        return 0;
    }
    // drain the object: slot 0x38 with arg 5 until it returns 0
    while (((s32 (*)(void*, s32))VT(P(r31, 0x67C), 0x38))(P(r31, 0x67C), 5) != 0) {
    }
    if (W(P(r31, 0x67C), 0x4C) != 0) {
        void* name = fn_1_1A2B38((char*)lbl_1_data_8F60);
        fn_1_4B730(lbl_1_data_8F50, name);
    }
    ((void (*)(void*))VT(P(r31, 0x67C), 8))(P(r31, 0x67C));
    void* a = P(lbl_1_bss_730, 0x58);
    P(r31, 0x67C) = 0;
    void* arg = P(r31, 0x6A4);
    ((void (*)(void*, void*))VT0(a, 0xE4))(a, arg);
    P(r31, 0x6A4) = 0;
    B(r31, 0x6A0) = 0;
    return 0;
}

// Shared body of fn_1_45D80 and fn_1_45E98: builds the object and
// registers it with fn_1_46078 (sel and cb differ per caller).
static void menu_setup(u32 sel, void* cb)
{
    void* r30 = fn_1_144BDC(fn_1_136A10(P(lbl_1_bss_730, 0x54), 0), lbl_1_data_8F4C);
    ((void (*)(void*, s32))VT(r30, 0x20))(r30, 0);
    ((void (*)(void*, s32))VT(r30, 0x28))(r30, 1);
    void* pp = fn_1_136A10(P(lbl_1_bss_730, 0x54), 0);
    void* obj = ((void* (*)(void*, s32))VT0(pp, 0x1C))(pp, 0x20);
    if (obj != 0) {
        *(void**)obj = pp;
        *(void**)((u8*)obj + 4) = lbl_1_data_2034;
        B(obj, 8) = 0;
        W(obj, 0xC) = 1;
        W(obj, 0x10) = 0;
        *(void**)((u8*)obj + 4) = lbl_1_data_9170;
    }
    ((void (*)(void*, void*))VT(r30, 0x80))(r30, obj);
    fn_1_46078(r30, sel, cb, 0);
}

extern "C" s32 fn_1_45D80(void)
{
    menu_setup(0xB, (void*)fn_1_45FB0);
    return 0;
}

extern "C" s32 fn_1_45E98(void)
{
    menu_setup(0xC, (void*)fn_1_46014);
    return 0;
}

extern "C" s32 fn_1_45FB0(void* a, s32 b, s32 flag)
{
    return set_name2(flag);
}

extern "C" s32 fn_1_46014(void* a, s32 b, s32 flag)
{
    return set_name2(flag);
}

extern "C" void fn_1_46078(void* self, u32 sel, void* cb, s32 ctx)
{
    void* obj3 = P(lbl_1_bss_730, 0x58);
    void* alloc = ((void* (*)(void*, u32, u32))VT0(obj3, 0xB8))(obj3, 0xC000, 0x20);
    u8* r30 = lbl_1_bss_EA10;
    P(r30, 0x6A4) = alloc;
    fn_1_1677E0(P(self, 0x1C), alloc, 0xC000);
    u8 ok = 0;
    switch (sel) {
    case 1:
        P(r30, 0x694) = lbl_1_data_6138 + 0xDB4;
        ok = ((u8 (*)(void*, void*))VT(self, 0x3C))(self, r30 + 0x6A8);
        break;
    case 2:
    case 6:
    case 9:
    case 12:
        P(r30, 0x694) = lbl_1_data_6138 + 0x288;
        W(r30, 0x698) = 0;
        ok = ((u8 (*)(void*))VT(self, 0x48))(self);
        break;
    case 3:
    case 7:
    case 10:
    case 11:
        P(r30, 0x694) = lbl_1_data_6138 + 0x7F8;
        W(r30, 0x698) = 0;
        ok = ((u8 (*)(void*))VT(self, 0x44))(self);
        break;
    case 4:
    case 8: {
        void* a = P(lbl_1_data_6138, 0x16D4);
        W(r30, 0x698) = 0;
        P(r30, 0x694) = a;
        ok = ((u8 (*)(void*, void*))VT(self, 0x48))(self, a);
        break;
    }
    case 5: {
        void* a = P(lbl_1_data_6138, 0x16D8);
        W(r30, 0x698) = 0;
        P(r30, 0x694) = a;
        ok = ((u8 (*)(void*, void*))VT(self, 0x48))(self, a);
        break;
    }
    case 13:
    case 14:
        P(r30, 0x694) = lbl_1_data_6138 + 0x16DC;
        W(r30, 0x698) = 0;
        ok = ((u8 (*)(void*))VT(self, 0x40))(self);
        break;
    default:
        P(r30, 0x694) = 0;
        W(r30, 0x698) = 0;
        return;
    }
    if (ok == 0) {
        fn_1_46570(1);
        return;
    }
    W(r30, 0x678) = sel;
    P(r30, 0x67C) = self;
    W(r30, 0x680) = 0;
    W(r30, 0x684) = 0;
    W(r30, 0x688) = 0;
    P(r30, 0x68C) = cb;
    W(r30, 0x690) = (u32)ctx;
    F(r30, 0x69C) = lbl_1_rodata_143B0;
    u8* d = lbl_1_data_6138;
    fn_1_4B730(d + 0x2E30, fn_1_1A2B38((char*)(d + 0x2E3C)));
    fn_1_4B730(d + 0x2E40, fn_1_1A2B38((char*)(d + 0x2E3C)));
    fn_1_4B730(d + 0x2E48, fn_1_1A2B38((char*)(d + 0x2E3C)));
    fn_1_4B730(d + 0x2E54, fn_1_1A2B38((char*)(d + 0x2E3C)));
    fn_1_4B730(d + 0x2E60, fn_1_1A2B38((char*)(d + 0x2E3C)));
    fn_1_466A8();
}

extern "C" s32 fn_1_462CC(void)
{
    u8* r31 = lbl_1_bss_EA10;
    void* obj = P(r31, 0x67C);
    if (obj == 0) {
        return 0;
    }
    if (W(lbl_1_bss_4FD8C, 4) != 0) {
        return 0;
    }
    if (S(r31, 0x684) == S(r31, 0x680)) {
        s32 v = ((s32 (*)(void*, s32))VT(obj, 0x38))(obj, S(r31, 0x688));
        S(r31, 0x684) = v;
        S(r31, 0x688) = 0;
        if (v == S(r31, 0x680)) {
            return 1;
        }
    }
    if (F(r31, 0x69C) > lbl_1_rodata_143B0) {
        // the retail int->double magic conversion, then a single-precision
        // fnmsubs: 0x69C = 0x69C - f2 * (float)x
        s32 x = (s32)W(P(lbl_1_bss_84C0, 8), 8);
        float t = (float)x;
        F(r31, 0x69C) = F(r31, 0x69C) - lbl_1_rodata_143B4 * t;
        return 1;
    }
    S(r31, 0x680) = S(r31, 0x684);
    if (S(r31, 0x684) == 0) {
        fn_1_46570(S(P(r31, 0x67C), 0x4C));
        return 1;
    }
    if (S(r31, 0x684) < 0 || S(r31, 0x684) >= 3) {
        u8* table = (u8*)P(r31, 0x694);
        s32 off = 0;
        for (;;) {
            s32 key = *(s32*)(table + off);
            if (key == S(r31, 0x680)) {
                P(r31, 0x698) = table + off;
                u8* e = table + off;
                if (W(e, 4) == 0) {
                    fn_1_466A8();
                    u8* e2 = (u8*)P(r31, 0x698);
                    fn_1_49ED0(0, P(e2, 0xC), P(e2, 0x10), P(e2, 0x14), P(e2, 0x18),
                               (s32)W(e2, 0x28));
                    F(r31, 0x69C) = F(P(r31, 0x698), 8);
                } else {
                    W(r31, 0x688) = W(e, 4);
                }
                return 1;
            }
            if (key == 0) {
                W(r31, 0x698) = 0;
                return 1;
            }
            off += 0x2C;
        }
    }
    return 1;
}

extern "C" s32 fn_1_46490(s32 idx)
{
    if (idx == 0) {
        return 0;
    }
    void* t = lbl_1_bss_F0A8;
    if (t == 0) {
        return 0;
    }
    u32 v = W(t, idx * 4 + 0x18);
    if (v != 0) {
        lbl_1_bss_F098 = v;
    }
    return 1;
}

extern "C" void fn_1_464E0(void* self, s32 flag)
{
    u8* r31 = lbl_1_data_6138;
    if (flag != 0) {
        fn_1_14CEA4(self, fn_1_4C084(r31 + 0x2EA8));
        fn_1_14CEDC(self, 1, 0, r31 + 0x19C8);
        fn_1_14CF20(self, 0, r31 + 0x1BC8, 1, 2);
        fn_1_14CECC(self, r31 + 0x21C8, r31 + 0x1FC8);
    }
}

extern "C" void fn_1_46570(s32 flag)
{
    u8* d = lbl_1_data_6138;
    u8* r30 = lbl_1_bss_EA10;
    if (flag == 0) {
        fn_1_4B730(d + 0x2E18, fn_1_1A2B38((char*)(d + 0x2E20)));
    } else {
        fn_1_4B730(d + 0x2E18, fn_1_1A2B38((char*)(d + 0x2E28)));
    }
    void* obj = P(r30, 0x67C);
    void* f = P(obj, 0x68);
    ((void (*)(void*, s32))VT(obj, 0x80))(obj, 0);
    obj = P(r30, 0x67C);
    ((void (*)(void*))VT(obj, 8))(obj);
    void* o3 = P(lbl_1_bss_730, 0x58);
    P(r30, 0x67C) = 0;
    void* arg = P(r30, 0x6A4);
    ((void (*)(void*, void*))VT0(o3, 0xE4))(o3, arg);
    void* cb = P(r30, 0x68C);
    u8 r29 = 1;
    P(r30, 0x6A4) = 0;
    if (cb != 0) {
        P(r30, 0x68C) = 0;
        r29 = (u8)((s32 (*)(void*, s32, s32))cb)(f, (s32)W(r30, 0x690), flag);
    }
    if (f != 0) {
        ((void (*)(void*))VT(f, 8))(f);
    }
    if (r29 != 0) {
        fn_1_1A2EDC(0, 1, 1);
    }
}

extern "C" void fn_1_466A8(void)
{
    u8* r30 = lbl_1_bss_EA10;
    u8* r31 = lbl_1_data_6138;
    u8* name56c = r30 + 0x56C;
    name56c[1] = 0;
    name56c[0] = (W(P(r30, 0x67C), 0x30) != 0) ? 0x42 : 0x41;
    fn_1_4B730(r31 + 0x2E40, fn_1_1A2B38((char*)name56c));
    if (W(P(r30, 0x67C), 0x68) != 0) {
        fn_1_13A368((char*)(r30 + 0x518), (const char*)fn_1_4C084(r31 + 0x2EA8), 0x40);
        u32 len = (u32)strlen((const char*)(r30 + 0x518));
        (r30 + 0x518)[len] = 0x20;
        void* obj = P(r30, 0x67C);
        ((void (*)(void*, u8*, s32))VT(obj, 0x64))(obj, r30 + 0x518 + len + 1,
                                                  (s32)(0x40 - (len + 1)));
        char* q = strstr((const char*)(r30 + 0x518), (const char*)(r31 + 0x2F2C));
        while (q != 0) {
            q[0] = (q[1] != 0) ? 0x20 : 0;
            q = strstr((const char*)(r30 + 0x518), (const char*)(r31 + 0x2F2C));
        }
        fn_1_4B730(r31 + 0x2E30, fn_1_1A2B38((char*)(r30 + 0x518)));
        s32 r23;
        void* r6;
        if (S(r30, 0x678) == 1) {
            r23 = W(P(r30, 0x67C), 0x60);
            r6 = (void*)(u32)fn_1_1455DC(P(r30, 0x67C));
        } else {
            r23 = 1;
            void* obj2 = P(r30, 0x67C);
            r6 = (void*)(u32)((s32 (*)(void*))VT(obj2, 0x34))(obj2);
        }
        fn_1_13A2DC(r30 + 0x558, 0x14, r31 + 0x2F30, r6);
        fn_1_4B730(r31 + 0x2E48, fn_1_1A2B38((char*)(r30 + 0x558)));
        fn_1_13A2DC(r30 + 0x574, 3, r31 + 0x2F30, (void*)(u32)r23);
        fn_1_4B730(r31 + 0x2E54, fn_1_1A2B38((char*)(r30 + 0x574)));
    }
    if (S(r30, 0x678) == 1 && S(r30, 0x680) == 0x16) {
        s32 r23 = 0;
        u8* r25 = r31 + 0x2F1C;
        r30[0x578] = 0;
        u8* r28 = r30 + 0x6A8;
        s32 r22 = 0;
        s32 r29 = 0;
        while (P(r28, r29) != 0 && r22 < 4) {
            void* obj = P(r30, 0x67C);
            ((void (*)(void*, void*))VT(obj, 0x80))(obj, P(r28, r29));
            u32 r24 = (u32)strlen((const char*)(r30 + 0x578));
            void* name = P(r25, r23);
            void* r26 = fn_1_4C084(name);
            void* obj2 = P(r30, 0x67C);
            s32 r27 = ((s32 (*)(void*))VT(obj2, 0x34))(obj2);
            void* r6n = fn_1_4C084(r31 + 0x2F40);
            fn_1_13A2DC(r30 + 0x578 + r24, (s32)(0x100 - r24), r31 + 0x2F34, r6n,
                        (void*)(u32)r27, r26);
            r22++;
            r29 += 0x10;
            r23 += 4;
        }
        fn_1_4B730(r31 + 0x2F54, fn_1_1A2B38((char*)(r30 + 0x578)));
    } else {
        fn_1_4B730(r31 + 0x2F54, r31 + 0x2F60);
    }
}
