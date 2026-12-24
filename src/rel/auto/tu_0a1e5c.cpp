// REL unit .text 0xA1E5C-0xA20B4: fn_1_A1E5C (bind the reader and load a named
// entry), fn_1_A1F6C (release the bound entry), fn_1_A2004 (walk the rows of a
// reader and hand each name to fn_2312F0 / fn_23188C).

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void* (*VFnA)(void*, void*);
typedef void (*VFnV)(void*, void*);

extern "C" {
extern void* lbl_1_bss_237EC;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_B130;
extern void* lbl_1_bss_60E68;
extern char lbl_1_data_10148[];

s32 fn_1_AE5EC(s32 a);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void* fn_1_6EE4(void* g, char* name);
void fn_1_179630(void* reader, s32 flags);
void* fn_1_A1854(void* r, void* obj);
void fn_1_A18F8(void* self, void* src);
void fn_1_A2004(void* self, void* src);
void fn_1_A186C(void* self, s32 flag);
void fn_80006E00(void* p);
u32 fn_1_1796E8(void* src);
void fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
char* fn_1_2312F0(void* self, u32 key, void* name, u8 flag);
void fn_1_23188C(void* a, void* model);
int strcmp(const char* a, const char* b);
}

extern "C" void* fn_1_A1E5C(void* self, void* obj) {
    FIELD(void*, self, 0) = obj;
    if (lbl_1_bss_237EC == 0) {
        void* t = VCALL(VFnA, obj, 0x1c)(obj, (void*)0x14);
        if (t != 0) {
            t = fn_1_A1854(t, obj);
        }
        lbl_1_bss_237EC = t;
    }
    u32 v = fn_1_AE5EC(FIELD(s32, lbl_1_bss_28B0, 0x17c));
    char buf[0x100];
    fn_1_13A2DC((u8*)buf, 0x100, lbl_1_data_10148, v);
    void* r = fn_1_6EE4(lbl_1_bss_E78, buf);
    if (r != 0) {
        fn_1_A18F8(lbl_1_bss_237EC, r);
        fn_1_A2004(self, r);
        fn_1_179630(r, -1);
        VCALL(VFnV, *(void**)r, 0x2c)(*(void**)r, r);
    }
    return self;
}

extern "C" void* fn_1_A1F6C(void* self, s32 flag) {
    if (self != 0) {
        void* L = lbl_1_bss_237EC;
        if (L != 0) {
            void* o = *(void**)L;
            fn_1_A186C(L, -1);
            VCALL(VFnV, o, 0x2c)(o, L);
            lbl_1_bss_237EC = 0;
        }
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A2004(void* self, void* src) {
    char buf8[0x100];
    fn_1_179780(src, 0, 0);
    void* ctx = lbl_1_bss_60E68;
    u32 key = FIELD(u32, lbl_1_bss_B130, 8);
    for (u32 k = 2; k < fn_1_1796E8(src); k++) {
        fn_1_179B38(src, k, 2, buf8, 0x100);
        char* res = fn_1_2312F0(ctx, key, buf8, 1);
        if (res != 0) {
            fn_1_23188C(ctx, res);
        }
    }
    (void)self;
}
