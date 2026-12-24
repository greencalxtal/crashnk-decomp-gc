// main_rel unit .text 0x8196C-0x81EBC (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// the iterator is read through raw offsets like the other equivalent units.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_4A170;
extern void* lbl_801FC674;
extern u8 lbl_1_data_EA78[];
extern f32 lbl_1_rodata_14A88;

extern "C" {
double cos(double x);
double sin(double x);
char* strchr(const char* s, int c);
unsigned long strlen(const char* s);
char* strncpy(char* dst, const char* src, unsigned long n);
void fn_1_13A3B0(char* dst, const char* src, int max, int n);
void fn_1_2D79C(void* out, void* obj, s32 a, s32 b);
void fn_1_2B4A0(void* out, void* in);
void fn_1_53C18(void* obj, s32 a);
void* fn_1_196CF0(void* a, void* b, s32 c);
u8 fn_8005A5AC(void* obj, void* meta);
s32 fn_8003D81C(void* a, void* b);
}

extern "C" void fn_1_8196C(void* self, const char* src) {
    char bufA[8];
    char bufB[8];
    s32 code;
    u8 it[16];
    void* p20;
    void* p24;
    u32 key;
    u32 tag;
    u32 guard;

    strncpy((char*)self + 0x108, src, 0x40);
    strncpy(bufB, src + 0xC, 4);
    bufB[4] = 0;
    strncpy(bufA, src + 0x11, 4);
    bufA[4] = 0;

    if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x348) == 0) {
        code = 0xE;
    } else if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x350) == 0) {
        code = 0xF;
    } else if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x358) == 0) {
        code = 0x10;
    } else if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x360) == 0) {
        code = 0x11;
    } else if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x368) == 0) {
        code = 0x13;
    } else if (fn_8003D81C(bufA, lbl_1_data_EA78 + 0x370) == 0) {
        code = 0x12;
    } else {
        code = -1;
    }

    fn_1_2D79C(it, lbl_1_bss_967C, 4, 0xFF);
    p20 = PTR(it, 0);
    p24 = PTR(it, 4);
    key = (u32)S32(it, 8);
    tag = U8(it, 0xC);
    guard = key + 0x10000;

    for (;;) {
        void* x;
        fn_1_2B4A0(&x, p20);
        if (x == p24) {
            break;
        }
        fn_1_53C18(PTR(p24, 8), 1);
        p24 = PTR(p24, 0);
        for (;;) {
            void* y;
            void* obj;
            fn_1_2B4A0(&y, p20);
            if (y == p24) {
                break;
            }
            obj = PTR(p24, 8);
            if (guard == 0xFFFF) {
                break;
            }
            if (key & (u32)S32(obj, 0x38)) {
                break;
            }
            if (tag == U8(obj, 8)) {
                break;
            }
            p24 = PTR(p24, 0);
        }
    }

    U8(self, 0x181) = 1;
    S32(self, 0xAC) = code;
}

// r3 is unused: the self pointer is never read on this path
extern "C" s32 fn_1_81B74(void* self, void* unused, void* out27, void* out28) {
    f32 f31 = 0.0f;   // retail: f31 is not written on this path (caller's value)
    f32 junk = 0.0f;  // retail: stack slot sp+0x1C is not written here
    void* v;
    void* sel;
    s32 found = 0;
    s32 idx;

    (void)unused;
    if (U8(self, 0x180) != 0) {
        U8(self, 0x180) = 0;
        F32(out27, 0x0) = F32(self, 0x150);
        F32(out27, 0x4) = F32(self, 0x154);
        F32(out27, 0x8) = F32(self, 0x158);
        F32(out27, 0xC) = F32(self, 0x15C);
        F32(out28, 0x0) = F32(self, 0x160);
        F32(out28, 0x10) = F32(self, 0x170);
        F32(out28, 0x14) = F32(self, 0x174);
        F32(out28, 0x18) = F32(self, 0x178);
        F32(out28, 0x1C) = F32(self, 0x17C);
        return 1;
    }

    sel = 0;
    v = PTR(lbl_1_bss_2C318, 4);
    if (v != 0) {
        sel = fn_1_196CF0(v, lbl_1_bss_4A170, 0);
        if (sel != 0 && fn_8005A5AC(sel, lbl_1_bss_4A170) == 0) {
            sel = 0;
        }
    }

    idx = S32(self, 0xA8);
    if (idx != -1) {
        void* base = PTR(PTR(self, 0x34), 8);
        void* key = *(void**)((u8*)base + idx * 0x2C);

        if (sel != 0) {
            void* list = PTR(sel, 8);
            s32 i = 0;
            s32 off = 0;
            while (i < S32(list, 8)) {
                void* elem = *(void**)((u8*)PTR(list, 0x10) + off);
                void* name = PTR(elem, 8);
                if (name == 0) {
                    name = lbl_801FC674;
                }
                if (fn_8003D81C(name, key) == 0) {
                    break;
                }
                i++;
                off += 4;
            }
            if (i < S32(list, 8)) {
                u8* vec = (u8*)PTR(PTR(sel, 0xC), 0x10) + i * 12;
                u8* quat = (u8*)PTR(PTR(sel, 0x10), 0x10) + i * 16;
                f32 angle;
                f32 s;
                f32 q0;
                f32 q1;
                f32 q2;

                F32(out27, 0x0) = F32(vec, 0x0);
                F32(out27, 0x4) = F32(vec, 0x4);
                F32(out27, 0x8) = F32(vec, 0x8);
                F32(out27, 0xC) = f31;

                angle = lbl_1_rodata_14A88 * F32(quat, 0xC);
                q0 = F32(quat, 0x0);
                q1 = F32(quat, 0x4);
                q2 = F32(quat, 0x8);
                f31 = (f32)cos((double)angle);
                F32(out28, 0x0) = f31;
                s = (f32)sin((double)angle);
                found = 1;
                F32(out28, 0x10) = q0 * s;
                F32(out28, 0x14) = q1 * s;
                F32(out28, 0x18) = q2 * s;
                F32(out28, 0x1C) = junk;
            }
        }
    }
    return found;
}

// r3 is unused; the string is in r4 and the output buffer in r5
extern "C" char* fn_1_81E1C(void* unused, const char* s, char* dst, s32 max) {
    char* p;
    (void)unused;

    p = strchr(s, ';');
    if (p != 0) {
        s32 n = (s32)(p - s);
        fn_1_13A3B0(dst, s, max, n);
        if (n < max) {
            dst[n] = 0;
        }
        return p + 1;
    }
    fn_1_13A3B0(dst, s, max, (s32)strlen(s));
    return 0;
}
