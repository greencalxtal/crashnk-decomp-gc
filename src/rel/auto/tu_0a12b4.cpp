// REL unit .text 0xA12B4-0xA16D8: fn_1_A12B4, fn_1_A13C0, fn_1_A14C8, fn_1_A1538.
//
// Object layout (self): +0 owner, +4 / +0xc string/vtable pointers into
// lbl_1_data_100FC, +0x10 counter, +0x14 / +0x18 child objects, +0x20 flag byte.
// Virtual calls go through the vtable of the object, slots 0x1c and 0x2c.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void* (*VFnA)(void*, void*);
typedef void (*VFnV)(void*, void*);

extern "C" {
extern void* lbl_1_bss_237EC;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_84C0;
extern char lbl_1_data_100FC[];
extern char lbl_1_data_10058[];

void fn_1_AE7C0(void* p);
void fn_1_AE80C(void* p, int flag);
s32 fn_1_AE5EC(s32 a);
void fn_80006E00(void* p);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void* fn_1_6EE4(void* g, char* name);
void fn_1_179630(void* reader, s32 flags);
void* fn_1_A1854(void* r, void* obj);
void* fn_1_A186C(void* self, s32 flag);
void* fn_1_A20E4(void* a, void* obj);
void* fn_1_A3E2C(void* a, void* obj);
void fn_1_A3E40(void* self, short flags);
void* fn_1_A20F8(void* self, s32 flag);
void fn_1_A4064(void* self);
void fn_1_A2534(void* self);
void fn_1_A16E4(void* self);
void* fn_1_258D0(void* holder);
void fn_1_A18F8(void* self, void* src);
void fn_1_A2194(void* self, void* src);
void fn_1_A22D8(void* self, void* src);
void fn_1_A3EDC(void* self, char* name);
}

extern "C" void* fn_1_A12B4(void* self, void* obj) {
    FIELD(void*, self, 0) = obj;
    fn_1_AE7C0((char*)self + 4);
    FIELD(void*, self, 0xc) = lbl_1_data_100FC;
    FIELD(void*, self, 4) = lbl_1_data_100FC + 8;
    FIELD(u32, self, 0x10) = 0;
    if (lbl_1_bss_237EC == 0) {
        void* t = VCALL(VFnA, obj, 0x1c)(obj, (void*)0x14);
        if (t != 0) {
            t = fn_1_A1854(t, obj);
        }
        lbl_1_bss_237EC = t;
    }
    void* a = VCALL(VFnA, obj, 0x1c)(obj, (void*)0xc);
    if (a != 0) {
        a = fn_1_A20E4(a, obj);
    }
    FIELD(void*, self, 0x14) = a;
    void* b = VCALL(VFnA, obj, 0x1c)(obj, (void*)0xc);
    if (b != 0) {
        b = fn_1_A3E2C(b, obj);
    }
    FIELD(void*, self, 0x18) = b;
    return self;
}

extern "C" void* fn_1_A13C0(void* self, s32 flags) {
    if (self == 0) {
        return 0;
    }
    FIELD(void*, self, 0xc) = lbl_1_data_100FC;
    FIELD(void*, self, 4) = lbl_1_data_100FC + 8;
    void* x = FIELD(void*, self, 0x18);
    fn_1_A3E40(x, -1);
    VCALL(VFnV, *(void**)x, 0x2c)(*(void**)x, x);
    void* y = FIELD(void*, self, 0x14);
    fn_1_A20F8(y, -1);
    VCALL(VFnV, *(void**)y, 0x2c)(*(void**)y, y);
    void* L = lbl_1_bss_237EC;
    if (L != 0) {
        void* o = *(void**)L;
        fn_1_A186C(L, -1);
        VCALL(VFnV, o, 0x2c)(o, L);
        lbl_1_bss_237EC = 0;
    }
    fn_1_AE80C((char*)self + 4, 0);
    if ((s16)flags > 0) {
        fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_A14C8(void* self) {
    if (FIELD(u8, self, 0x20) != 0) {
        void* h = fn_1_258D0(lbl_1_bss_84C0);
        if (FIELD(u8, h, 0x78) != 0) {
            FIELD(u8, self, 0x20) = 0;
            fn_1_A16E4(self);
        }
    }
    fn_1_A4064(FIELD(void*, self, 0x18));
    fn_1_A2534(FIELD(void*, self, 0x14));
}

extern "C" void fn_1_A1538(void* self) {
    char s208[0x100];
    char s108[0x100];
    char s8[0x100];
    fn_1_13A2DC((u8*)s208, 0x100, lbl_1_data_10058,
                fn_1_AE5EC(FIELD(s32, lbl_1_bss_27C0, 0x50)));
    fn_1_13A2DC((u8*)s108, 0x100, lbl_1_data_10058 + 0x1c,
                fn_1_AE5EC(FIELD(s32, lbl_1_bss_27C0, 0x50)));
    fn_1_13A2DC((u8*)s8, 0x100, lbl_1_data_10058 + 0x38,
                fn_1_AE5EC(FIELD(s32, lbl_1_bss_27C0, 0x50)));
    void* a = fn_1_6EE4(lbl_1_bss_E78, s208);
    void* b = fn_1_6EE4(lbl_1_bss_E78, s108);
    fn_1_A18F8(lbl_1_bss_237EC, b);
    if (a != 0) {
        fn_1_A2194(FIELD(void*, self, 0x14), a);
    }
    if (b != 0) {
        fn_1_A22D8(FIELD(void*, self, 0x14), b);
    }
    fn_1_A3EDC(FIELD(void*, self, 0x18), s8);
    if (a != 0) {
        fn_1_179630(a, -1);
        VCALL(VFnV, *(void**)a, 0x2c)(*(void**)a, a);
    }
    if (b != 0) {
        fn_1_179630(b, -1);
        VCALL(VFnV, *(void**)b, 0x2c)(*(void**)b, b);
    }
    (*(VFnV*)((char*)FIELD(void*, self, 0xc) + 0x18))(self, (void*)0);
}
