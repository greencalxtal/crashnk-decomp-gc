// main_rel unit .text 0x135698-0x135BCC
//
// fn_1_135698: looks up a named entry (fn_1_6EE4), and on a tag-5 match fills
// up to 100 slots of the object at +0 from the name; otherwise calls method
// 0x2C. fn_1_135970: formats two names with sprintf and registers the entry
// through fn_1_6DD8. fn_1_135B20: finds the slot whose entry matches a key.
// __register_global_object: pushes a destructor node on the global chain.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract off

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" void* lbl_1_bss_E78[];
extern "C" char lbl_1_data_18848[];
extern "C" char lbl_1_data_18850[];
extern "C" f32 lbl_1_rodata_162C8;
extern "C" f32 lbl_1_rodata_162CC;
extern "C" f32 lbl_1_rodata_162D0;
extern "C" void* __global_destructor_chain;

extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" s32 fn_1_1796E8(void* a);
extern "C" u32 fn_1_179734(void* a);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" void fn_1_179B38(void* src, s32 line, s32 column, void* out, s32 size);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, void* f, void* g, s32 h, s32 i);
extern "C" void fn_1_13566C(void);
extern "C" void* fn_8009768C(void* self, s32 index);
extern "C" void fn_80097578(void* self, void* value, s32 index);
extern "C" void* fn_800CC6E4(void* pool);
extern "C" void* fn_80097A64(void* pool);
extern "C" void fn_800590E4(void* p);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" int sprintf(char*, const char*, ...);

typedef void* (*VMethod)(void* self, void* arg);
typedef u8 (*VMethodU8)(void* self, void* arg);

// Calls the virtual method at byte offset `off` of obj's vtable.
static void* vcall(void* obj, u32 off, void* arg) {
    char* vt = *(char**)obj;
    return (*(VMethod*)(vt + off))(obj, arg);
}

static u8 vcall_u8(void* obj, u32 off, void* arg) {
    char* vt = *(char**)obj;
    return (*(VMethodU8*)(vt + off))(obj, arg);
}

// Drops one reference (count in the low 23 bits of +4); frees at zero.
static void release_ref(void* p) {
    if (p != 0) {
        FLD(s32, p, 4) -= 1;
        if ((FLD(s32, p, 4) & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void fn_1_135698(void* self, char* name) {
    void* r29 = fn_1_6EE4(lbl_1_bss_E78[0], name);
    if (r29 == 0)
        return;
    if ((u32)fn_1_1796E8(r29) < 1 || fn_1_179734(r29) != 5) {
        fn_1_179630(r29, -1);
        vcall(*(void**)r29, 0x2C, r29);
        return;
    }
    s8 tag = name[0];
    for (s32 i = 1; i < fn_1_1796E8(r29) && FLD(s32, self, 0x1A0) < 0x64; i++) {
        void* r27 = vcall(*(void**)self, 0x1C, (void*)0x2C);
        fn_1_179B38(r29, i, 0, r27, 0x19);
        if (tag == 0 || tag == 0x23) {
            vcall(*(void**)self, 0x2C, r27);
        } else {
            for (s32 k = 1; k <= 4; k++)
                FLD(f32, r27, 0x18 + 4 * k) = fn_1_1798B0(r29, i, k);
            s32 cnt = FLD(s32, self, 0x1A0);
            FLD(void*, self, 0x10 + 4 * cnt) = r27;
            FLD(s32, self, 0x1A0) = cnt + 1;
        }
    }
    fn_1_179630(r29, -1);
    vcall(*(void**)r29, 0x2C, r29);

    f32 f31 = lbl_1_rodata_162C8;
    f32 f30 = f31;
    if (fn_8009768C(FLD(void*, self, 0xC), 0) != 0) {
        f31 = (f32)FLD(s32, fn_8009768C(FLD(void*, self, 0xC), 0), 8);
        f30 = (f32)FLD(s32, fn_8009768C(FLD(void*, self, 0xC), 0), 0xC);
    }
    f32 one = lbl_1_rodata_162D0;
    f32 k3 = lbl_1_rodata_162CC;
    for (s32 i = 0; i < FLD(s32, self, 0x1A0); i++) {
        char* it = (char*)FLD(void*, self, 0x10 + 4 * i);
        FLD(f32, it, 0x1C) = (k3 + FLD(f32, it, 0x1C)) / f31;
        FLD(f32, it, 0x24) = (k3 + FLD(f32, it, 0x24)) / f31;
        f32 f4 = FLD(f32, it, 0x28);
        f32 f2 = FLD(f32, it, 0x20);
        f32 f0 = f4 / f30;
        f2 = f4 - f2;
        f0 = one - f0;
        f2 = f2 / f30;
        FLD(f32, it, 0x20) = f0;
        FLD(f32, it, 0x28) = FLD(f32, it, 0x20) + f2;
    }
}

extern "C" void fn_1_135970(void* self, s32 id, void* pool) {
    char buf1[0x40];
    char buf2[0x40];
    sprintf(buf1, lbl_1_data_18848, id);
    release_ref(FLD(void*, self, 8));
    FLD(void*, self, 8) = fn_800CC6E4(pool);
    if (vcall_u8(FLD(void*, self, 8), 0x78, buf1) != 0) {
        release_ref(FLD(void*, self, 0xC));
        FLD(void*, self, 0xC) = fn_80097A64(pool);
        vcall(FLD(void*, self, 0xC), 0x74, 0);
        vcall(FLD(void*, self, 0xC), 0x78, (void*)2);
        vcall(FLD(void*, self, 0xC), 0x7C, 0);
        vcall(FLD(void*, self, 0xC), 0x80, 0);
        FLD(s32, FLD(void*, self, 0xC), 0x2C) = 0;
        FLD(s32, FLD(void*, self, 0xC), 0x3C) = 1;
        fn_80097578(FLD(void*, self, 0xC), FLD(void*, self, 8), 0);
        sprintf(buf2, lbl_1_data_18850, id);
        fn_1_6DD8(*(void**)lbl_1_bss_E78, buf2, *(void**)self, 0, 0,
                  (void*)&fn_1_13566C, self, 0, 0);
    }
}

extern "C" void* fn_1_135B20(void* self, void* key) {
    void* r3 = 0;
    for (s32 i = 0; i < FLD(s32, self, 0x1A0); i++) {
        if (fn_8003D81C(key, FLD(void*, self, 0x10 + 4 * i)) != 0) {
            r3 = FLD(void*, self, 0x10 + 4 * i);
            break;
        }
    }
    if (r3 == 0)
        return 0;
    return (char*)r3 + 0x1C;
}

extern "C" void __register_global_object(void* obj, void* dtor, void* node) {
    FLD(void*, node, 0) = __global_destructor_chain;
    FLD(void*, node, 4) = dtor;
    FLD(void*, node, 8) = obj;
    __global_destructor_chain = node;
}
