// REL unit .text 0x86C20..0x86FA0: object constructor/destructor family.
// fn_1_86C20 asks the virtual at +0x1c for a 0x2918-byte object and hands it to
// fn_1_86CC8; fn_1_86CC8 sets up an array of 0x1d records of 0x168 bytes.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef signed short s16;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void (*FnSet)(void*, void*);
typedef void* (*FnGet)(void*, s32);
typedef void (*FnVoid)(void*);

extern "C" char lbl_1_data_F5F0[];
extern "C" char lbl_1_data_F270[];
extern "C" char lbl_1_data_F274[];

extern "C" void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_1_83F9C(void* obj, s32 n);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_86EC8(void* p);
extern "C" void* fn_1_86EE0(void* obj, s32 flags);
extern "C" void* fn_1_86CC8(void* self, void* owner);
extern "C" void* fn_1_86E4C(void* self);

extern "C" void* fn_1_86C20(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x2918);
    if (p == 0) return 0;
    return fn_1_86CC8(p, self);
}

extern "C" void fn_1_86C74(void* self) {
    void* owner = *(void**)self;
    fn_1_86EE0(self, -1);
    VCALL(FnSet, owner, 0x2c)(owner, self);
}

extern "C" void* fn_1_86CC8(void* self, void* owner) {
    char* o = (char*)self;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F5F0;
    o[8] = 0;
    o[9] = 0;
    *(u32*)(o + 0xc) = 0;
    *(u32*)(o + 0x10) = 0;
    *(u32*)(o + 0x14) = 0;
    o[0x1c] = 0;
    *(u32*)(o + 0x48) = 0;
    fn_80007024(o + 0x4c, (void*)fn_1_86E4C, 0, 0x168, 0x1d);
    *(u32*)(o + 0x2914) = 0;

    char* F270 = lbl_1_data_F270;
    char* F274 = lbl_1_data_F274;
    s32 r25 = 0x2d0;
    s32 K = 0x923d8;  // constant stored into several slots
    for (s32 r28 = 2; r28 < 0x1c; r28++, r25 += 0x168) {
        for (s32 j = 0; j < 5; j++) {
            char* b = o + r25 + j * 0x18;
            *(u32*)(b + 0x13c) = 0;
            fn_1_13A2DC((u8*)(b + 0x140), 0x10, F270, F274);
            *(s32*)(b + 0x150) = K;
            *(u32*)(b + 0xc4) = 0;
            fn_1_13A2DC((u8*)(b + 0xc8), 0x10, F270, F274);
            *(s32*)(b + 0xd8) = K;
            *(u32*)(b + 0x4c) = 0;
            fn_1_13A2DC((u8*)(b + 0x50), 0x10, F270, F274);
            *(s32*)(b + 0x60) = K;
        }
    }
    return self;
}

extern "C" void fn_1_86EC8(void* p) {
    char* o = (char*)p;
    *(u32*)o = 0;
    o[4] = 0;
    *(s32*)(o + 0x14) = -1;
}

extern "C" void* fn_1_86E4C(void* self) {
    char* o = (char*)self;
    fn_80007024(o, (void*)fn_1_86EC8, 0, 0x18, 5);
    fn_80007024(o + 0x78, (void*)fn_1_86EC8, 0, 0x18, 5);
    fn_80007024(o + 0xf0, (void*)fn_1_86EC8, 0, 0x18, 5);
    return self;
}

extern "C" void* fn_1_86EE0(void* obj, s32 flags) {
    char* o = (char*)obj;
    if (o == 0) return 0;
    *(char**)(o + 4) = lbl_1_data_F5F0;
    if (*(void**)(o + 0x14) != 0) {
        void* inner = *(void**)o;
        VCALL(FnSet, inner, 0x2c)(inner, *(void**)(o + 0x14));
    }
    void* p = *(void**)(o + 0x10);
    if (p != 0) {
        void* vt2 = *(void**)((char*)p + 4);
        (*(FnVoid*)((char*)vt2 + 8))(p);
    }
    if (*(void**)(o + 0xc) != 0) {
        fn_1_83F9C(*(void**)(o + 0xc), -1);
        void* inner = *(void**)o;
        VCALL(FnSet, inner, 0x2c)(inner, *(void**)(o + 0xc));
    }
    if ((s16)flags > 0) fn_80006E00(o);
    return obj;
}
