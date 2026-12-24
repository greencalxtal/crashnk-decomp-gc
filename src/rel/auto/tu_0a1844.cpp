// REL unit .text 0xA1844-0xA1E2C: fn_1_A1844, fn_1_A184C (tail-call thunks, this - 4),
// fn_1_A1854 (init a 0x14-byte entry), fn_1_A186C (release an entry), fn_1_A18F8 (fill
// an entry table from a source), fn_1_A1B60 (find an entry by name), fn_1_A1BD8 and
// fn_1_A1D34 (update the timing floats of an entry).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))
#define ENT(base, i) ((char*)FIELD(void*, base, 8) + (i) * 0x1c)
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void* (*VFnA)(void*, void*);
typedef void (*VFnV)(void*, void*);

extern "C" {
extern void* lbl_1_bss_237EC;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_10120[];
extern char lbl_1_data_10124[];
extern char lbl_1_data_10134[];
extern float lbl_1_rodata_14D4C;
extern float lbl_1_rodata_14D50;
extern float lbl_1_rodata_14D54;
extern float lbl_1_rodata_14D48;

void fn_1_A17C0(char* self, void* a2);
void fn_1_A16D8(char* self);
void fn_80006E00(void* p);
u32 fn_1_1796E8(void* src);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
u8 fn_1_179E94(void* src, u32 index, s32 arg);
void fn_1_179780(void* reader, s32 row, s32 col);
s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, float f1, float f2);
void fn_1_103308(void* mgr, s32 id);
void* fn_1_22AE20(char* s);
u8 fn_1_FF3C(void* a, void* b);
int strcmp(const char* a, const char* b);
char* strcpy(char* d, const char* s);
unsigned long strlen(const char* s);
}

// Thunks: the same body as fn_1_7CF80 (src/rel/rel_7cf80.cpp), other targets.
extern "C" void fn_1_A1844(char* self, void* a2) {
    fn_1_A17C0(self - 4, a2);
}

extern "C" void fn_1_A184C(char* self) {
    return fn_1_A16D8(self - 4);
}

extern "C" void* fn_1_A1854(void* r, void* obj) {
    FIELD(void*, r, 0) = obj;
    FIELD(u32, r, 4) = 0;
    FIELD(u32, r, 8) = 0;
    FIELD(u32, r, 0x10) = 0;
    return r;
}

extern "C" void* fn_1_A186C(void* self, s32 flag) {
    if (self != 0) {
        if (FIELD(void*, self, 8) != 0) {
            VCALL(VFnV, *(void**)self, 0x2c)(*(void**)self, FIELD(void*, self, 8));
        }
        if (FIELD(void*, self, 4) != 0) {
            VCALL(VFnV, *(void**)self, 0x2c)(*(void**)self, FIELD(void*, self, 4));
        }
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A18F8(void* self, void* src) {
    char b8[0x100];
    char b108[0x100];
    if (src == 0) {
        return;
    }
    u32 total = 0;
    s32 count = 0;
    for (u32 i = 0; i < fn_1_1796E8(src); i++) {
        fn_1_179B38(src, i, 1, b108, 0x100);
        if (strcmp(b108, lbl_1_data_10120) == 0) {
            fn_1_179B38(src, i, 2, b8, 0x100);
            total += strlen(b8) + 1;
            count++;
        }
    }
    if (count == 0) {
        return;
    }
    FIELD(void*, self, 4) = VCALL(VFnA, *(void**)self, 0x1c)(*(void**)self, (void*)total);
    FIELD(void*, self, 8) = VCALL(VFnA, *(void**)self, 0x1c)(*(void**)self, (void*)(count * 0x1c));
    char* p = (char*)FIELD(void*, self, 4);
    for (u32 j = 0; j < fn_1_1796E8(src); j++) {
        fn_1_179B38(src, j, 1, b108, 0x100);
        if (strcmp(b108, lbl_1_data_10120) == 0) {
            s32 n = FIELD(s32, self, 0x10);
            char* e = ENT(self, n);
            FIELD(char*, e, 0) = p;
            fn_1_179B38(src, j, 3, b8, 0x100);
            strcpy(p, b8);
            p += strlen(b8) + 1;
            void* ret = fn_1_22AE20(b8);
            FIELD(void*, e, 4) = ret;
            FIELD(u32, e, 8) = 0;
            FIELD(s32, e, 0xc) = -1;
            FIELD(float, e, 0x10) = lbl_1_rodata_14D48;
            FIELD(float, e, 0x14) = lbl_1_rodata_14D48;
            FIELD(float, e, 0x18) = lbl_1_rodata_14D48;
            if (FIELD(void*, e, 4) != 0) {
                if (fn_1_FF3C(FIELD(void*, e, 4), e + 0x10) == 0) {
                    FIELD(float, e, 0x10) = lbl_1_rodata_14D48;
                    FIELD(float, e, 0x14) = lbl_1_rodata_14D48;
                    FIELD(float, e, 0x18) = lbl_1_rodata_14D48;
                }
            }
            FIELD(s32, self, 0x10) = n + 1;
        }
    }
}

extern "C" s32 fn_1_A1B60(void* self, const char* name) {
    u32 off = 0;
    for (s32 i = 0; i < FIELD(s32, self, 0x10); i++, off += 0x1c) {
        char* en = *(char**)((char*)FIELD(void*, self, 8) + off);
        if (strcmp(name, en) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" void fn_1_A1BD8(void* self, s32 idx) {
    void* tbl = lbl_1_bss_237EC;
    void* obj = 0;
    if (idx >= 0 && idx < FIELD(s32, tbl, 0x10)) {
        obj = FIELD(void*, ENT(tbl, idx), 4);
    }
    if (obj == 0) {
        return;
    }
    void* P = lbl_1_bss_84C0;
    void* Q = FIELD(void*, P, 4);
    FIELD(u32, ENT(self, idx), 8) = FIELD(u32, Q, 0xc);
    u32 x = FIELD(u32, ENT(self, idx), 8);
    // (double)x - 2^52 is exact; the single-precision division is the same.
    FIELD(float, obj, 0x48) = (float)x / lbl_1_rodata_14D4C;
    FIELD(float, obj, 0x44) = lbl_1_rodata_14D50;
    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_10124, ENT(self, idx) + 0x10, 0, 0,
                lbl_1_rodata_14D54, lbl_1_rodata_14D54);
    FIELD(s32, ENT(self, idx), 0xc) = fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_10134,
                                                  ENT(self, idx) + 0x10, 0, 1,
                                                  lbl_1_rodata_14D54, lbl_1_rodata_14D54);
}

extern "C" void fn_1_A1D34(void* self, s32 idx) {
    void* tbl = lbl_1_bss_237EC;
    void* obj = 0;
    if (idx >= 0 && idx < FIELD(s32, tbl, 0x10)) {
        obj = FIELD(void*, ENT(tbl, idx), 4);
    }
    if (obj == 0) {
        return;
    }
    void* P = lbl_1_bss_84C0;
    u32 x = FIELD(u32, ENT(self, idx), 8);
    u32 y = FIELD(u32, FIELD(void*, P, 4), 0xc);
    FIELD(float, obj, 0x44) = (float)(u32)(y - x) / lbl_1_rodata_14D4C;
    s32 id = FIELD(s32, ENT(self, idx), 0xc);
    if (id != -1) {
        fn_1_103308(lbl_1_bss_43CDC, id);
        FIELD(s32, ENT(self, idx), 0xc) = -1;
    }
}
