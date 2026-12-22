// REL unit .text 0x2A52FC..0x2A5A6C (Havok physics): three functions, 1904 B.
//
//  fn_1_2A52FC (640 B): stores the float argument at self+0x14 when the
//    argument's count (+4) is non-zero. With flag self+0x18 set it walks
//    fn_1_2A145C / fn_1_2A175C / fn_1_2A16D0 on a local iterator; each round
//    fills the index table at self+0x24 (count self+0x20) and calls the
//    virtual at vtable+0x1C with (self, self+0x1C). Otherwise it fills the
//    argument's table (+8, count +4), makes the same virtual call with the
//    argument and then calls fn_1_2A52F8(arg).
//  fn_1_2A557C (644 B): applies a vector v to the two transform sub-objects
//    (self+8 and self+0xC, each holding a pointer at +0x18); a sub-object
//    whose flags at +0x18 have neither bit 5 nor bit 7 set takes the vector
//    (the second one its negation): position(+0x60..+0x68) += scale(+0xA4) *
//    v, and the row-major 3x3 matrix at +0x120 transposed times
//    cross(d, v) is added to (+0x70..+0x78), d = self+0x20 - sub+0x30.
//  fn_1_2A5800 (620 B): vector<0x80-byte element>::reserve(n): n <= cap (+0)
//    returns; n > 0x1FFFFFFF throws length_error; otherwise the live elements
//    (size +4, begin +8) are copy-constructed into a new block of n elements
//    and the old vector is destroyed through fn_1_38238(tmp, -1).
//
// Offsets, calls and arguments from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_2a52fc.s). The card's addresses
// (0x2A53F8..) are the second column of the asm header; the symbol table has
// the functions at 0x2A52FC, 0x2A557C and 0x2A5800.
//
// Local names are placeholders: only offsets, calls and the data labels are
// verified from retail. The first store of each vtable pair in
// fn_1_2A5800 is a dead store on the C side (the retail constructor writes
// both); the element copy keeps it so the byte-level effect is the same.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_35578;
extern char lbl_1_data_35568;
extern char lbl_1_data_35558;
extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14;
extern char lbl_1_rodata_1BE48;
extern char lbl_1_rodata_1BE68;
extern unsigned long strlen(const char*);
extern char* strcpy(char*, const char*);
extern void* fn_80006D70(u32 size);
extern void fn_1_258AA8(char** str, void* buf);
extern void fn_1_2588C4(void*);
extern void fn_800081C4(char* msg, void* guard, void (*dtor)(void*));
extern void* fn_1_236CD0(u32 size, int align);
extern void fn_1_38238(void* vec, s32 flag);
extern void fn_1_2A145C(void* it, char*);
extern u8 fn_1_2A175C(void* it, void* sub);
extern void fn_1_2A16D0(void* it, s32 flag);
extern void fn_1_2A52F8(void* p);
}

#define F32_AT(p, off) (*(f32*)((char*)(p) + (off)))

typedef void (*VirtFn2)(void* self, void* arg);

// Index table: element i (stride 0x80) holds the word i at +0x70; the table
// pointer is owner+ptr_off, reloaded before every store as retail does. The
// retail loop is unrolled by eight (ctr = (count - 1) >> 3 rounds), then a
// tail loop finishes the remaining indices.
static void fill_index_table(char* owner, s32 ptr_off, s32 count) {
    s32 i = 0;
    s32 ctr;
    s32 off;

    if (count > 8) {
        ctr = (count - 8 + 7) >> 3;
        do {
            off = i * 0x80;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x70) = i;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0xF0) = i + 1;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x170) = i + 2;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x1F0) = i + 3;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x270) = i + 4;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x2F0) = i + 5;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x370) = i + 6;
            *(s32*)(*(char**)(owner + ptr_off) + off + 0x3F0) = i + 7;
            i += 8;
        } while (--ctr != 0);
    }
    for (; i < count; i++) {
        *(s32*)(*(char**)(owner + ptr_off) + i * 0x80 + 0x70) = i;
    }
}

// vtable slot at +0x1C (index 7): self->vf1C(self, arg).
static void call_virt_1c(void* self, void* arg) {
    char* vt = *(char**)self;
    VirtFn2 fn = *(VirtFn2*)(vt + 0x1C);
    fn(self, arg);
}

extern "C" void fn_1_2A52FC(char* self, char* arg, f32 f1) {
    s32 count;

    if (*(s32*)(arg + 4) == 0) {
        return;
    }
    F32_AT(self, 0x14) = f1;
    if (*(u8*)(self + 0x18) != 0) {
        u8 it[0x1C];
        fn_1_2A145C(it, arg);
        while (fn_1_2A175C(it, self + 0x1C) != 0) {
            count = *(s32*)(self + 0x20);
            if (count > 0) {
                fill_index_table(self, 0x24, count);
            }
            call_virt_1c(self, self + 0x1C);
        }
        fn_1_2A16D0(it, -1);
    } else {
        count = *(s32*)(arg + 4);
        if (count > 0) {
            fill_index_table(arg, 8, count);
        }
        call_virt_1c(self, arg);
        fn_1_2A52F8(arg);
    }
}

// Applies v (already negated for the second sub-object) to transform q.
static void transform_apply(char* q, char* self, const f32* v) {
    f32 s = F32_AT(q, 0xA4);
    f32 d0, d1, d2, w0, w1, w2;
    f32 m00, m01, m02, m10, m11, m12, m20, m21, m22;

    F32_AT(q, 0x60) += s * v[0];
    F32_AT(q, 0x64) += s * v[1];
    F32_AT(q, 0x68) += s * v[2];

    d0 = F32_AT(self, 0x20) - F32_AT(q, 0x30);
    d1 = F32_AT(self, 0x24) - F32_AT(q, 0x34);
    d2 = F32_AT(self, 0x28) - F32_AT(q, 0x38);

    // w = cross(d, v)
    w0 = d1 * v[2] - d2 * v[1];
    w1 = d2 * v[0] - d0 * v[2];
    w2 = d0 * v[1] - d1 * v[0];

    m00 = F32_AT(q, 0x120);
    m01 = F32_AT(q, 0x124);
    m02 = F32_AT(q, 0x128);
    m10 = F32_AT(q, 0x130);
    m11 = F32_AT(q, 0x134);
    m12 = F32_AT(q, 0x138);
    m20 = F32_AT(q, 0x140);
    m21 = F32_AT(q, 0x144);
    m22 = F32_AT(q, 0x148);

    // out[j] += sum_i M[i][j] * w[i]  (M[i][j] at +0x120 + 0x10*i + 4*j)
    F32_AT(q, 0x70) += m00 * w0 + m10 * w1 + m20 * w2;
    F32_AT(q, 0x74) += m01 * w0 + m11 * w1 + m21 * w2;
    F32_AT(q, 0x78) += m02 * w0 + m12 * w1 + m22 * w2;
}

extern "C" void fn_1_2A557C(f32* v, char* self) {
    char* p5 = *(char**)(self + 0xC);
    char* p6 = *(char**)(self + 0x8);
    char* q9 = *(char**)(p5 + 0x18);
    char* q8 = *(char**)(p6 + 0x18);

    if ((*(u8*)(q8 + 0x18) & 0xA0) == 0) {
        transform_apply(q8, self, v);
    }
    if ((*(u8*)(q9 + 0x18) & 0xA0) == 0) {
        f32 nv[3];
        nv[0] = -v[0];
        nv[1] = -v[1];
        nv[2] = -v[2];
        transform_apply(q9, self, nv);
    }
}

// vector<0x80-byte element>: cap +0, size +4, begin +8.
struct Elem80 {
    void* vt;        // 0x00
    u32 w04;         // 0x04
    u32 w08;         // 0x08
    u32 w0C;         // 0x0C
    f32 f10[16];     // 0x10..0x4C
    u8 b50;          // 0x50
    f32 f54[5];      // 0x54..0x64
    u32 w68;         // 0x68
    u32 w6C;         // 0x6C
    u32 w70;         // 0x70
    u8 pad[0x0C];    // 0x74..0x7F
};

struct Vec80 {
    u32 cap;         // 0x00
    u32 size;        // 0x04
    Elem80* begin;   // 0x08
};

struct LenGuard {
    void* vt;        // 0x00
    char* str;       // 0x04
};

extern "C" void fn_1_2A5800(Vec80* v, u32 n) {
    Vec80 tmp;
    Elem80* src;
    Elem80* end;
    Elem80* dst;

    if (n <= v->cap) {
        return;
    }
    if (n > 0x1FFFFFFF) {
        LenGuard g;
        g.vt = &lbl_1_data_35578;
        g.vt = &lbl_1_data_35568;
        u32 len = (u32)strlen(&lbl_1_rodata_1BE48) + 1;
        char* buf = (char*)fn_80006D70(len);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, &lbl_1_rodata_1BE48);
        g.vt = &lbl_1_data_35558;
        fn_800081C4(&lbl_1_rodata_1BE68, &g, fn_1_2588C4);
    }

    tmp.cap = 0;
    tmp.size = 0;
    tmp.begin = 0;
    tmp.begin = (Elem80*)fn_1_236CD0(n * 0x80, 0xE);
    tmp.cap = n;

    src = v->begin;
    end = v->begin + v->size;
    dst = tmp.begin;
    while (src < end) {
        if (dst != 0) {
            dst->vt = &lbl_1_data_3CF0;
            dst->w04 = src->w04;
            dst->vt = &lbl_1_data_3D14;
            dst->w08 = src->w08;
            dst->w0C = src->w0C;
            dst->f10[0] = src->f10[0];
            dst->f10[1] = src->f10[1];
            dst->f10[2] = src->f10[2];
            dst->f10[3] = src->f10[3];
            dst->f10[4] = src->f10[4];
            dst->f10[5] = src->f10[5];
            dst->f10[6] = src->f10[6];
            dst->f10[7] = src->f10[7];
            dst->f10[8] = src->f10[8];
            dst->f10[9] = src->f10[9];
            dst->f10[10] = src->f10[10];
            dst->f10[11] = src->f10[11];
            dst->f10[12] = src->f10[12];
            dst->f10[13] = src->f10[13];
            dst->f10[14] = src->f10[14];
            dst->f10[15] = src->f10[15];
            dst->b50 = src->b50;
            dst->f54[0] = src->f54[0];
            dst->f54[1] = src->f54[1];
            dst->f54[2] = src->f54[2];
            dst->f54[3] = src->f54[3];
            dst->f54[4] = src->f54[4];
            dst->w68 = src->w68;
            dst->w6C = src->w6C;
            dst->w70 = src->w70;
        }
        dst++;
        src++;
        tmp.size++;
    }

    if ((void*)&tmp != (void*)v) {
        u32 t;
        t = tmp.cap;
        tmp.cap = v->cap;
        v->cap = t;
        t = tmp.size;
        tmp.size = v->size;
        v->size = t;
        {
            Elem80* b = tmp.begin;
            tmp.begin = v->begin;
            v->begin = b;
        }
    }
    fn_1_38238(&tmp, -1);
}
