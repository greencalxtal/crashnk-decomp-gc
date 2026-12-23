// REL unit .text 0xA0214-0xA083C: fn_1_A0214 (three lookups into the global
// tables at lbl_1_bss_4A07C/4A034/4A164), fn_1_A0320 (transform of one
// stage entry: position from the stage table, rotation from the entry via
// cos/sin), fn_1_A04E8 (nearest-object search over the lbl_1_bss_967C list
// with the cursor advance and the fn_1_9F264 update).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md). Retail reads a few stack
// slots and FP registers that the path never stores (the w components and
// one slot of the entry copy); they are written as 0 here.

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

extern "C" void* lbl_1_bss_22108;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_4A07C;
extern "C" void* lbl_1_bss_4A034;
extern "C" void* lbl_1_bss_4A164;
extern "C" f32 lbl_1_rodata_14D08;
extern "C" f32 lbl_1_rodata_14D0C;
extern "C" f32 lbl_1_rodata_14D10;
extern "C" f64 lbl_1_rodata_14D18;
extern "C" f32 lbl_1_rodata_14D20;

extern "C" s32 fn_1_196CF0(u32 a, s32 b, s32 c);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_1_9F264(void* self, void* obj, void* e, u32 a, u32 b);
extern "C" void fn_80006E00(void* p);
extern "C" f64 cos(f64 x);
extern "C" f64 sin(f64 x);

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

extern "C" ItRet fn_1_2D79C(void* manager, s32 a, u32 b);
extern "C" NodeRef fn_1_2B4A0(void* list);

static void* list_end(void* list) { return fn_1_2B4A0(list).node; }
static void* node_next(void* node) { return PTR(node, 0); }
static void* node_obj(void* node) { return PTR(node, 8); }

static void* find_match(s32 a, void* meta) {
    void* r = (void*)(long)fn_1_196CF0((u32)a, (s32)(long)meta, 0);
    if (r != 0 && fn_8005A5AC(r, meta) != 0) {
        return r;
    }
    return 0;
}

extern "C" void fn_1_A0214(void* self, s32 a) {
    void* r = find_match(a, lbl_1_bss_4A07C);
    if (r != 0) {
        U32(self, 8) = U32(r, 8);
    }
    U32(self, 0xC) = (u32)(long)find_match(a, lbl_1_bss_4A034);
    U32(self, 0x10) = (u32)(long)find_match(a, lbl_1_bss_4A164);
}

extern "C" void fn_1_A0320(void* self, s32 idx, void* a3, void* outPos, void* outRot) {
    (void)a3;
    void* P = PTR(self, 0x10);
    if (P != 0) {
        u8* rec = (u8*)PTR(PTR(P, 8), 0x10) + idx * 12;
        F32(outPos, 0x0) = F32(rec, 0x0);
        F32(outPos, 0x4) = F32(rec, 0x4);
        F32(outPos, 0x8) = F32(rec, 0x8);
        F32(outPos, 0xC) = 0.0f;   // retail stores an FP register this path never set

        u8* e = (u8*)PTR(PTR(P, 0xC), 0x10) + idx * 16;
        f32 angle = lbl_1_rodata_14D08 * F32(e, 0xC);
        f32 cs = (f32)cos((f64)angle);
        f32 sn = (f32)sin((f64)angle);
        F32(outRot, 0x0) = cs;
        F32(outRot, 0x10) = F32(e, 0x0) * sn;
        F32(outRot, 0x14) = F32(e, 0x4) * sn;
        F32(outRot, 0x18) = F32(e, 0x8) * sn;
        F32(outRot, 0x1C) = 0.0f;  // retail reads an unset stack slot here
    } else {
        f32 k0 = lbl_1_rodata_14D0C;
        F32(outPos, 0x0) = k0;
        F32(outPos, 0x4) = k0;
        F32(outPos, 0x8) = lbl_1_rodata_14D10;
        F32(outPos, 0xC) = 0.0f;   // unset FP register on this path

        f32 cs = (f32)cos(lbl_1_rodata_14D18);
        f32 sn = (f32)sin(lbl_1_rodata_14D18);
        F32(outRot, 0x0) = cs;
        F32(outRot, 0x10) = k0 * sn;
        F32(outRot, 0x14) = k0 * sn;
        F32(outRot, 0x18) = k0 * sn;
        F32(outRot, 0x1C) = 0.0f;  // unset FP register on this path
    }
}

extern "C" void fn_1_A04E8(void* self, void* owner, void* out1, void* out2) {
    if (PTR(self, 8) == 0 || PTR(self, 0xC) == 0) {
        typedef void (*CbFn)(void* self, u32 a, u32 b, void* o1, void* o2);
        CbFn cb = (CbFn)PTR(PTR(self, 4), 0xC);
        cb(self, U32(owner, 0xD4), U32(owner, 0xDC), out1, out2);
        return;
    }

    void* o7c = PTR(owner, 0x7C);
    f32 thr = lbl_1_rodata_14D20;
    s32 r23 = S32(o7c, 0x1C);
    s32 r22 = S32(o7c, 0x20);
    u32 r25 = 0;
    s32 r21;

    for (r21 = 0; r21 < 8; r21++) {
        void* stage = ((void**)PTR(PTR(self, 8), 0x10))[r23];
        u8* recB = (u8*)PTR(PTR(PTR(self, 0xC), 8), 0x10);
        u8* arr30 = (u8*)PTR(PTR(stage, 0x10), 0x10);
        r25 = U32(arr30, r22 * 0x30 + 0x2C);
        u8* r24 = recB + r25 * 32;

        ItRet it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xFF);
        void* list = it.list;
        void* cur = it.cur;
        u32 mask = it.mask;
        u8 type = it.type;
        s32 r20 = 1;

        for (;;) {
            if (cur == list_end(list)) {
                break;
            }
            void* obj = node_obj(cur);
            u8* X = (u8*)PTR(PTR(PTR(PTR(obj, 0x78), 0x2C), 0), 0x94);
            f32 dx = F32(X, 0x30) - F32(r24, 0x0);
            f32 dy = F32(X, 0x34) - F32(r24, 0x4);
            f32 dz = F32(X, 0x38) - F32(r24, 0x8);
            f32 d2 = dz * dz + (dx * dx + dy * dy);
            if (!(d2 >= thr)) {
                r20 = 0;
                break;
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

        if (r20 != 0) {
            break;
        }
        u16 a = U16(r24, 0x1C);
        u16 b = U16(r24, 0x1E);
        if (r23 == (s32)a && r22 == (s32)b) {
            s32 N = S32(PTR(stage, 0x10), 8) - 2;
            r22 = ((u32)r22 < (u32)N) ? r22 + 1 : 0;
        } else {
            r22 = (s32)b;
            r23 = (s32)a;
        }
    }

    u8* recC = (u8*)PTR(PTR(PTR(self, 0xC), 8), 0x10);
    u8* entry = recC + r25 * 32;
    fn_1_9F264(lbl_1_bss_22108, o7c, entry, U16(entry, 0x1C), U16(entry, 0x1E));

    F32(out1, 0x0) = F32(entry, 0x0);
    F32(out1, 0x4) = F32(entry, 0x4);
    F32(out1, 0x8) = F32(entry, 0x8);
    F32(out1, 0xC) = 0.0f;   // unset FP register on this path

    F32(out2, 0x0) = F32(entry, 0x18);
    F32(out2, 0x10) = F32(entry, 0xC);
    F32(out2, 0x14) = F32(entry, 0x10);
    F32(out2, 0x18) = F32(entry, 0x14);
    F32(out2, 0x1C) = 0.0f;  // unset stack slot on this path
}
