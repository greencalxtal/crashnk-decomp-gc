// REL unit .text 0xA0EFC-0xA1210: fn_1_A0EFC, the four-stage version of the
// nearest-record search of fn_1_A0A5C: for each stage record it walks the
// lbl_1_bss_967C object list (skipping the owner), keeps the smallest squared
// distance, then keeps the stage with the largest one and writes its position
// and rotation (cos/sin of the entry angle) to the two outputs.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the same list walk and
// calls as retail; the stored w components that the path never sets are 0
// here, and mwcc's loop shape differs.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_967C;
extern "C" f32 lbl_1_rodata_14D38;
extern "C" f32 lbl_1_rodata_14D3C;
extern "C" f32 lbl_1_rodata_14D40;

extern "C" f64 cos(f64 x);
extern "C" f64 sin(f64 x);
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

extern "C" ItRet fn_1_2D79C(void* manager, s32 a, u32 b);
extern "C" NodeRef fn_1_2B4A0(void* list);

static void* list_end(void* list) { return fn_1_2B4A0(list).node; }
static void* node_next(void* node) { return PTR(node, 0); }
static void* node_obj(void* node) { return PTR(node, 8); }

extern "C" void fn_1_A0EFC(void* self, void* owner, void* out1, void* out2) {
    if (PTR(self, 0x10) == 0) {
        fn_1_A04E8(self, owner, out1, out2);
        return;
    }

    f32 best = lbl_1_rodata_14D38;
    s32 bestI = 0;
    for (s32 i = 0; i < 4; i++) {
        void* P = PTR(self, 0x10);
        u8* rec = (u8*)PTR(PTR(P, 8), 0x10) + i * 12;
        f32 d = lbl_1_rodata_14D3C;

        ItRet it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xFF);
        void* list = it.list;
        void* cur = it.cur;
        u32 mask = it.mask;
        u8 type = it.type;
        while (cur != list_end(list)) {
            void* obj = node_obj(cur);
            if (obj != owner) {
                f32 dx = F32(rec, 0x0) - F32(obj, 0x10);
                f32 dy = F32(rec, 0x4) - F32(obj, 0x14);
                f32 dz = F32(rec, 0x8) - F32(obj, 0x18);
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

    void* P = PTR(self, 0x10);
    u8* rec = (u8*)PTR(PTR(P, 8), 0x10) + bestI * 12;
    F32(out1, 0x0) = F32(rec, 0x0);
    F32(out1, 0x4) = F32(rec, 0x4);
    F32(out1, 0x8) = F32(rec, 0x8);
    F32(out1, 0xC) = 0.0f;

    u8* e = (u8*)PTR(PTR(P, 0xC), 0x10) + bestI * 16;
    f32 angle = lbl_1_rodata_14D40 * F32(e, 0xC);
    f32 cs = (f32)cos((f64)angle);
    f32 sn = (f32)sin((f64)angle);
    F32(out2, 0x0) = cs;
    F32(out2, 0x10) = F32(e, 0x0) * sn;
    F32(out2, 0x14) = F32(e, 0x4) * sn;
    F32(out2, 0x18) = F32(e, 0x8) * sn;
    F32(out2, 0x1C) = 0.0f;
}
