// main_rel unit .text 0x10A1B0-0x10A4D0 (HUD, loading): ctor/dtor of the
// loading screen. +0x0 owner, +0xC..+0x18 ref-counted resources (count at +4,
// low 23 bits).

typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

#define S32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define PAT(p, off) (*(char**)((char*)(p) + (off)))

extern "C" char* lbl_1_bss_4604;

extern "C" void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern "C" void GXSetDispCopyDst(u16 wd, u16 ht);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_800590E4(void* p);
extern "C" void** fn_800E02FC();
extern "C" void fn_80166B74(void* a, void* b);

// vtable slots at +0xE0, +0xE4 and +0xF0
struct Video {    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0(s32 a);
    virtual void vE4(s32 a);
    virtual void vE8();
    virtual void vEC();
    virtual void vF0(s32 a);
};

static inline void addRef(char* p) {
    if (p != 0) {
        S32AT(p, 4) += 1;
    }
}

static inline void release(char* p) {
    if (p != 0) {
        S32AT(p, 4) -= 1;
        if ((S32AT(p, 4) & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void clearRef(char* self, s32 off) {
    release(PAT(self, off));
    PAT(self, off) = 0;
}

static inline void dropRef(char* self, s32 off) {
    if (self + off != 0) {
        release(PAT(self, off));
    }
}

extern "C" void* fn_1_10A1B0(char* self, void* owner) {
    *(void**)self = owner;
    PAT(self, 0xC) = 0;
    addRef(PAT(self, 0xC));
    PAT(self, 0x10) = 0;
    addRef(PAT(self, 0x10));
    PAT(self, 0x14) = 0;
    addRef(PAT(self, 0x14));
    PAT(self, 0x18) = 0;
    addRef(PAT(self, 0x18));
    S32AT(lbl_1_bss_4604, 4) = -1;
    return self;
}

extern "C" void* fn_1_10A24C(char* self, s32 flag) {
    if (self != 0) {
        char* g = lbl_1_bss_4604;
        GXSetDispCopySrc(0, 0, (u16)S32AT(g, 0x34), (u16)S32AT(g, 0x38));
        GXSetDispCopyDst((u16)S32AT(g, 0x34), (u16)S32AT(g, 0x38));
        fn_80166B74(*(void**)PAT(lbl_1_bss_4604, 8), PAT(PAT(self, 0xC), 8));

        Video* obj = (Video*)fn_800E02FC();
        obj->vF0(0);
        obj->vE4(0);
        obj->vE0(0);

        clearRef(self, 0x18);
        clearRef(self, 0x14);
        clearRef(self, 0x10);
        clearRef(self, 0xC);
        S32AT(lbl_1_bss_4604, 4) = 4;
        dropRef(self, 0x18);
        dropRef(self, 0x14);
        dropRef(self, 0x10);
        dropRef(self, 0xC);
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
