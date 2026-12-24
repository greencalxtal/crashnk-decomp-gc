// main_rel unit .text 0x14AC8C-0x14BC30
// Five node-group builders (fn_1_14AC8C, 14B00C, 14B368, 14B73C, 14B9C4).
// self: f0 = allocator (vtable at +0, alloc at +0x1C), f8 = mid object.
// mid: f8 = reader P (vtable at +4), f10 = newest node installed here.
// P: f16 flag byte, f1C = inner Q (vtable at +4), f20 index, f24 value,
// f28 remaining count, f38 flag byte, f44 buffer, f48 buffer size.
// Nodes: 0x10 or 0x18 bytes, owner f0 = allocator, f4 = final vtable (the
// constructor chain's intermediate vtable stores are dead and not kept),
// f8 = mid, fC = 0; 0x18 nodes hold two child nodes at f10/f14.
#include "rel/twins.h"

#define FLD(T, o, off) (*(T*)((char*)(o) + (off)))
#define VFN(o, off) ((*(void***)(o))[(off) / 4])
#define VFN4(o, off) ((*(void***)((char*)(o) + 4))[(off) / 4])

typedef void* (*FnAlloc)(void* self, u32 size);
typedef u8 (*FnU8U32)(void* self, u32 a);
typedef u32 (*FnU32U32)(void* self, u32 a);
typedef u32 (*FnU32)(void* self);
typedef void (*FnVoid)(void* self);
typedef u8 (*FnU8U32U32)(void* self, u32 a, u32 b);
typedef u8 (*FnU8Buf)(void* self, void* buf, u32 n);
typedef u8 (*FnP78)(void* self, u32 idx, u32* o1, u32* o2);
typedef void (*FnVoidBuf)(void* self, void* buf, u32 n);
typedef void (*FnVoidIdxBuf)(void* self, u32 idx, void* buf, u32 n);

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1CBF0;
extern char lbl_1_data_1CBC8;
extern char lbl_1_data_1CBDC;
extern char lbl_1_data_1CBB4;
extern char lbl_1_data_1CC04;
extern char lbl_1_data_1C900;
extern char lbl_1_data_1C914;
extern char lbl_1_data_1C93C;
extern void fn_1_14582C(void* self, u32 arg);
extern void fn_1_1458E8(void* self, u32 arg);
extern void* memset(void* dst, int val, u32 n);
}

// One node from the allocator at self->f0, owner/vtable/mid/zero filled.
static void* node_new(void* self, u32 size, void* vt) {
    void* m = FLD(void*, self, 0x08);
    void* a = FLD(void*, self, 0x00);
    void* n = ((FnAlloc)VFN(a, 0x1c))(a, size);
    if (n != 0) {
        FLD(void*, n, 0x00) = a;
        FLD(void*, n, 0x04) = &lbl_1_data_1C858;   // base ctor vtable, overwritten below
        FLD(void*, n, 0x04) = &lbl_1_data_1C844;   // middle ctor vtable, overwritten below
        FLD(void*, n, 0x04) = vt;
        FLD(void*, n, 0x08) = m;
        FLD(u32, n, 0x0c) = 0;
    }
    return n;
}

// One 0x10 node installed at mid->f10.
static void single(void* self, void* vt) {
    void* n = node_new(self, 0x10, vt);
    FLD(void*, FLD(void*, self, 0x08), 0x10) = n;
}

// Two 0x10 nodes and a 0x18 node holding them, installed at mid->f10.
static void group3(void* self, void* v1, void* v2, void* v3) {
    void* n1 = node_new(self, 0x10, v1);
    void* n2 = node_new(self, 0x10, v2);
    void* n3 = node_new(self, 0x18, v3);
    if (n3 != 0) {
        FLD(void*, n3, 0x10) = n1;
        FLD(void*, n3, 0x14) = n2;
    }
    FLD(void*, FLD(void*, self, 0x08), 0x10) = n3;
}

extern "C" u32 fn_1_14AC8C(void* self) {
    void* p = FLD(void*, FLD(void*, self, 0x08), 0x08);
    u32 o1, o2;
    if (((FnP78)VFN4(p, 0x78))(p, FLD(u32, p, 0x20), &o1, &o2)) {
        void* q = FLD(void*, p, 0x1c);
        if (!((FnU8U32U32)VFN4(q, 0x44))(q, o1, o2)) {
            fn_1_1458E8(self, 0);
        }
        group3(self, &lbl_1_data_1CBF0, &lbl_1_data_1C900, &lbl_1_data_1C93C);
        return 1;
    }
    if (FLD(u8, p, 0x16) && ((FnU8U32)VFN4(p, 0x5c))(p, FLD(u32, p, 0x20))) {
        void* q = FLD(void*, p, 0x1c);
        FLD(u32, p, 0x24) = ((FnU32)VFN4(q, 0x64))(q);
        if (!((FnU8Buf)VFN4(q, 0x44))(q, &FLD(u32, p, 0x24), 4)) {
            fn_1_14582C(self, 0);
            return 1;
        }
    }
    FLD(u32, p, 0x20) = FLD(u32, p, 0x20) + 1;
    group3(self, &lbl_1_data_1CBC8, &lbl_1_data_1C900, &lbl_1_data_1C93C);
    return 1;
}

extern "C" u32 fn_1_14B00C(void* self) {
    void* p = FLD(void*, FLD(void*, self, 0x08), 0x08);
    u32 c = FLD(u32, p, 0x28);
    if (c != 0) {
        u32 n = c;
        u32 d = FLD(u32, p, 0x48);
        if (c >= d) {
            n = d;
        }
        void* q = FLD(void*, p, 0x1c);
        if (!((FnU8Buf)VFN4(q, 0x44))(q, FLD(void*, p, 0x44), n)) {
            fn_1_14582C(self, 0);
            return 1;
        }
        FLD(u32, p, 0x28) = c - n;
        group3(self, &lbl_1_data_1CBDC, &lbl_1_data_1C900, &lbl_1_data_1C93C);
        return 1;
    }
    if (FLD(u8, p, 0x16) && ((FnU8U32)VFN4(p, 0x5c))(p, FLD(u32, p, 0x20))) {
        void* q = FLD(void*, p, 0x1c);
        if (!((FnU8Buf)VFN4(q, 0x44))(q, &FLD(u32, p, 0x24), 4)) {
            fn_1_14582C(self, 0);
            return 1;
        }
    }
    FLD(u32, p, 0x20) = FLD(u32, p, 0x20) + 1;
    group3(self, &lbl_1_data_1CBC8, &lbl_1_data_1C900, &lbl_1_data_1C93C);
    return 1;
}

extern "C" u32 fn_1_14B368(void* self) {
    void* p = FLD(void*, FLD(void*, self, 0x08), 0x08);
    u32 idx = FLD(u32, p, 0x20);
    if (idx >= ((FnU32)VFN4(p, 0x54))(p)) {
        single(self, &lbl_1_data_1CC04);
        return 1;
    }
    if (((FnU8U32)VFN4(p, 0x70))(p, idx)) {
        void* q = FLD(void*, p, 0x1c);
        ((FnVoid)VFN4(q, 0x68))(q);
        single(self, &lbl_1_data_1CBF0);
        return 1;
    }
    if (FLD(u8, p, 0x38)) {
        void* q = FLD(void*, p, 0x1c);
        ((FnVoid)VFN4(q, 0x68))(q);
        memset(FLD(void*, p, 0x44), 0, FLD(u32, p, 0x48));
        FLD(u32, p, 0x28) = ((FnU32U32)VFN4(p, 0x58))(p, idx);
        single(self, &lbl_1_data_1CBDC);
        return 1;
    }
    u32 v = ((FnU32U32)VFN4(p, 0x58))(p, idx);
    if (((FnU8U32)VFN4(p, 0x5c))(p, idx)) {
        v += 4;
    }
    void* q = FLD(void*, p, 0x1c);
    if (!((FnU8U32U32)VFN4(q, 0x48))(q, 2, v)) {
        fn_1_1458E8(self, 0);
        return 1;
    }
    FLD(u32, p, 0x20) = idx + 1;
    group3(self, &lbl_1_data_1CBC8, &lbl_1_data_1C900, &lbl_1_data_1C93C);
    return 1;
}

extern "C" u32 fn_1_14B73C(void* self) {
    void* p = FLD(void*, FLD(void*, self, 0x08), 0x08);
    u32 cnt = ((FnU32)VFN4(p, 0x54))(p);
    u8* buf = (u8*)FLD(void*, p, 0x44);
    u32 size = (cnt - 1) * 0x28 + 0x30;
    memset(buf, 0, size);
    FLD(u32, buf, 0x00) = 0xFACEBEAD;
    FLD(u32, buf, 0x04) = ((FnU32)VFN4(p, 0x54))(p);
    u32 cursor = size;
    u32 i = 0;
    u32 off = 0;
    while (i < FLD(u32, buf, 0x04)) {
        u8* e = buf + off;
        ((FnVoidIdxBuf)VFN4(p, 0x68))(p, i, e + 8, 0x21);
        FLD(u32, e, 0x2c) = cursor;
        cursor += ((FnU32U32)VFN4(p, 0x58))(p, i);
        if (((FnU8U32)VFN4(p, 0x5c))(p, i)) {
            cursor += 4;
        }
        i++;
        off += 0x28;
    }
    void* q = FLD(void*, p, 0x1c);
    if (!((FnU8Buf)VFN4(q, 0x44))(q, buf, size)) {
        fn_1_1458E8(self, 0);
        return 1;
    }
    FLD(u32, p, 0x20) = 0;
    group3(self, &lbl_1_data_1CBC8, &lbl_1_data_1C900, &lbl_1_data_1C93C);
    return 1;
}

extern "C" u32 fn_1_14B9C4(void* self) {
    void* p = FLD(void*, FLD(void*, self, 0x08), 0x08);
    void* q = FLD(void*, p, 0x1c);
    if (((FnU32)VFN4(q, 0x80))(q) != 5) {
        fn_1_14582C(self, 0);
        return 1;
    }
    u32 cnt = ((FnU32)VFN4(p, 0x54))(p);
    u32 size = (cnt - 1) * 0x28 + 0x30;
    u32 i = 0;
    while (i < ((FnU32)VFN4(p, 0x54))(p)) {
        size += ((FnU32U32)VFN4(p, 0x58))(p, i);
        if (((FnU8U32)VFN4(p, 0x5c))(p, i)) {
            size += 4;
        }
        i++;
    }
    char name[0x21];
    ((FnVoidBuf)VFN4(p, 0x6c))(p, name, 0x21);
    q = FLD(void*, p, 0x1c);
    if (!((FnU8Buf)VFN4(q, 0x38))(q, name, size)) {
        fn_1_14582C(self, 0);
        return 1;
    }
    FLD(u8, p, 0x38) = 1;
    group3(self, &lbl_1_data_1CBB4, &lbl_1_data_1C914, &lbl_1_data_1C93C);
    return 1;
}
