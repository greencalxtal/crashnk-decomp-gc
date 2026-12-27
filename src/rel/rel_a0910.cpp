// REL unit .text 0xA0910-0xA0DBC: fn_1_A0910 (one entry of a stage table,
// rotation through cos/sin), fn_1_A0A5C (nearest-record search over the
// stage table with the object list walk, then the same output as A0910),
// fn_1_A0D84 (fn_1_A0214 plus the lbl_1_bss_4A29C copy).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md). Retail stores FP registers
// and a stack slot that these paths never set (the w components); they are
// written as 0 here.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_967C;
extern "C" u32 lbl_1_bss_4A29C;
extern "C" f32 lbl_1_rodata_14D28;
extern "C" f32 lbl_1_rodata_14D2C;
extern "C" f32 lbl_1_rodata_14D30;

extern "C" f64 cos(f64 x);
extern "C" f64 sin(f64 x);
extern "C" void fn_1_A0214(void* self, s32 a);
extern "C" void fn_1_A0320(void* self, s32 idx, void* a3, void* outPos, void* outRot);
extern "C" void fn_1_A04E8(void* self, void* owner, void* out1, void* out2);

// Iterator returned by value through the hidden pointer (16 bytes).
struct ItRet {
    void* list;   // +0
    void* cur;    // +4
    u32 mask;     // +8
    u8 type;      // +0xC
};

struct NodeRef {
    void* node;
    NodeRef() {}
};

extern "C" void fn_1_2D79C(ItRet* out, void* manager, s32 a, u32 b);
extern "C" NodeRef fn_1_2B4A0(void* list);

static void* list_end(void* list) { return fn_1_2B4A0(list).node; }
static void* node_next(void* node) { return PTR(node, 0); }
static void* node_obj(void* node) { return PTR(node, 8); }

extern "C" void fn_1_A0910(void* self, s32 idx, s32 variant, void* out1, void* out2) {
    void* tbl = PTR(self, 0x14);
    if (tbl == 0) {
        fn_1_A0320(self, idx, (void*)(long)variant, out1, out2);
        return;
    }
    if (variant == 0) {
        variant = 5;
    }
    void* S = PTR((u8*)tbl + variant * 4, 8);
    u8* e = (u8*)PTR(S, 0x10) + idx * 28;

    F32(out1, 0x0) = F32(e, 0x0);
    F32(out1, 0x4) = F32(e, 0x4);
    F32(out1, 0x8) = F32(e, 0x8);
    F32(out1, 0xC) = 0.0f;

    f32 angle = lbl_1_rodata_14D28 * F32(e, 0x18);
    f32 cs = (f32)cos((f64)angle);
    f32 sn = (f32)sin((f64)angle);
    F32(out2, 0x0) = cs;
    F32(out2, 0x10) = F32(e, 0xC) * sn;
    F32(out2, 0x14) = F32(e, 0x10) * sn;
    F32(out2, 0x18) = F32(e, 0x14) * sn;
    F32(out2, 0x1C) = 0.0f;
}

extern "C" void fn_1_A0A5C(void* self, void* owner, void* out1, void* out2) {
    void* tbl = PTR(self, 0x14);
    if (tbl == 0) {
        fn_1_A04E8(self, owner, out1, out2);
        return;
    }
    s32 idx = S32(owner, 0xDC);
    if (idx == 0) {
        idx = 5;
    }
    s32 off = idx * 4;

    f32 best = lbl_1_rodata_14D2C;
    s32 bestI = 0;
    for (s32 i = 0;; i++) {
        void* S = PTR((u8*)tbl + off, 8);
        if (i >= S32(S, 8)) {
            break;
        }
        u8* recs = (u8*)PTR(S, 0x10) + i * 0x1C;
        f32 d = lbl_1_rodata_14D30;

        ItRet it;
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
        void* list = it.list;
        void* cur = it.cur;
        u32 mask = it.mask;
        u8 type = it.type;
        while (cur != list_end(list)) {
            void* obj = node_obj(cur);
            if (obj != owner) {
                f32 dx = F32(recs, 0x0) - F32(obj, 0x10);
                f32 dy = F32(recs, 0x4) - F32(obj, 0x14);
                f32 dz = F32(recs, 0x8) - F32(obj, 0x18);
                f32 d2 = dz * dz + (dx * dx + dy * dy);
                d = (d >= d2) ? d2 : d;
            }
            cur = node_next(cur);
            while (cur != list_end(list)) {
                void* o = node_obj(cur);
                if (mask == 0xFFFFFFFFu || (mask & U32(o, 0x38)) || type == U8(o, 8)) {
                    break;
                }
                cur = node_next(cur);
            }
        }
        if (d > best) {
            best = d;
            bestI = i;
        }
    }

    void* S = PTR((u8*)tbl + off, 8);
    u8* rec = (u8*)PTR(S, 0x10) + bestI * 0x1C;
    F32(out1, 0x0) = F32(rec, 0x0);
    F32(out1, 0x4) = F32(rec, 0x4);
    F32(out1, 0x8) = F32(rec, 0x8);
    F32(out1, 0xC) = 0.0f;

    f32 angle = lbl_1_rodata_14D28 * F32(rec, 0x18);
    f32 cs = (f32)cos((f64)angle);
    f32 sn = (f32)sin((f64)angle);
    F32(out2, 0x0) = cs;
    F32(out2, 0x10) = F32(rec, 0xC) * sn;
    F32(out2, 0x14) = F32(rec, 0x10) * sn;
    F32(out2, 0x18) = F32(rec, 0x14) * sn;
    F32(out2, 0x1C) = 0.0f;
}

extern "C" void fn_1_A0D84(void* self, s32 a) {
    fn_1_A0214(self, a);
    U32(self, 0x14) = lbl_1_bss_4A29C;
}
