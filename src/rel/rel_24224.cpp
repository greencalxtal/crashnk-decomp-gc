// REL unit .text 0x24224..0x2464C (hot census, "Input and controls"):
// controller-channel table init and the per-frame channel update that
// advances each active channel through the 0x94-byte group tables.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same table walks, entry
// fields, float clamps and virtual submit; register colouring and the float
// compare scheduling differ. Call arguments are traced from the retail asm
// where m2c dropped them (fn_1_179780 gets the created table).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
void fn_80006FAC(void* a, void* b, s32 c, s32 d);
void* fn_1_6EE4(void* a, s32 b, void* c);
void fn_1_179780(void* a, s32 b, s32 c);
f32 fn_1_1798B0(void* a, s32 b, s32 c, ...);
void fn_1_179630(void* a, s32 b);
void fn_1_24688(void* p);
}

extern u8 lbl_1_bss_7B90[];
extern u8 lbl_1_bss_8000[];
extern u8 lbl_1_bss_7FFD;
extern u8 lbl_1_bss_84C0[];
extern void* lbl_1_bss_E78;
extern u8 fn_1_23C28[];
extern f32 lbl_1_rodata_140B8;
extern f32 lbl_1_rodata_140BC;
extern f32 lbl_1_rodata_140C0[];
extern f32 lbl_1_rodata_140C8;
extern f32 lbl_1_rodata_140CC;

extern "C" void fn_1_24224() {
    fn_80006FAC(lbl_1_bss_7B90, fn_1_23C28, 0x20, 4);
}

extern "C" void fn_1_2425C(s32 arg0) {
    // r3 is the value of the global, r5 its address (retail: lwz r3, 0(r5)).
    void* table = fn_1_6EE4(lbl_1_bss_E78, arg0, &lbl_1_bss_E78);
    fn_1_179780(table, 0, 0);
    s32 group = 0;
    s32 entry = 0;
    s32 index = 2;
    while (group < 8) {
        f32 f = fn_1_1798B0(table, index, 0);
        if (f <= 0.0f) {
            index++;
            A<s32>(lbl_1_bss_8000, group * 0x94 + 0x90) = entry;
            group++;
            entry = 0;
        } else {
            if (entry < 0xC) {
                u8* e = lbl_1_bss_8000 + group * 0x94 + entry * 0xC;
                A<f32>(e, 0) = f;
                A<f32>(e, 4) = fn_1_1798B0(table, index, 1, lbl_1_bss_8000 + group * 0x94);
                A<f32>(e, 8) = fn_1_1798B0(table, index, 2);
            }
            entry++;
            index++;
        }
    }
    fn_1_179630(table, -1);
    void* obj = *(void**)table;
    (*(void (***)(void*, void*))obj)[0x2C / 4](obj, table);
    lbl_1_bss_7FFD = 1;
}

struct ChannelEntry {
    u8 active;      // 0x00
    u8 flag;        // 0x01
    u8 pad[2];
    s32 index;      // 0x04
    f32 pos;        // 0x08
    f32 timer;      // 0x0C
};

extern "C" void fn_1_243A0(void* self, void* arg1, f32 farg0) {
    if (lbl_1_bss_7FFD == 0) return;
    f32 v0 = lbl_1_rodata_140C0[0];
    f32 v1 = lbl_1_rodata_140C0[1];
    f32 dt = 0.001f * (f32)A<s32>(*(void**)(*(u8**)lbl_1_bss_84C0 + 0xC), 8);
    u8 carry = 0;
    for (s32 i = 0; i < 8; i++) {
        ChannelEntry* e = (ChannelEntry*)((u8*)self + i * 0x10);
        u8* grp = lbl_1_bss_8000 + i * 0x94;
        if (e->active != 0) {
            u8 live;
            if (e->timer == lbl_1_rodata_140BC) {
                live = 1;
            } else {
                e->timer -= dt;
                if (e->timer > lbl_1_rodata_140B8) {
                    live = 1;
                } else {
                    e->timer = lbl_1_rodata_140B8;
                    live = 0;
                    e->active = 0;
                }
            }
            if (live != 0) {
                f32 left = dt;
                while (left > lbl_1_rodata_140B8) {
                    f32 target = A<f32>(grp, e->index * 0xC);
                    f32 gap = target - e->pos;
                    if (gap > left) {
                        e->pos += left;
                        left = lbl_1_rodata_140B8;
                    } else {
                        left -= gap;
                        e->pos = lbl_1_rodata_140B8;
                        e->index = (e->index + 1) % A<s32>(grp, 0x90);
                    }
                }
                f32 t1 = A<f32>(grp, e->index * 0xC + 4);
                if (v0 <= t1) v0 = t1;
                f32 t2 = A<f32>(grp, e->index * 0xC + 8);
                if (v1 <= t2) v1 = t2;
                carry = (carry != 0 || e->flag != 0) ? 1 : 0;
            }
        }
    }
    if (farg0 < lbl_1_rodata_140CC) {
        typedef void (*V24)(void*, u32, f32, f32);
        void* obj = arg1;
        void** vt = *(void***)obj;
        ((V24)vt[0x24 / 4])(obj, carry, v0, v1);
        return;
    }
    void* obj = arg1;
    void** vt = *(void***)obj;
    ((void (*)(void*, u32, f32, f32))vt[0x24 / 4])(obj, 0, 0.0f, 0.0f);
}

extern "C" s32 fn_1_245F8(void* self) {
    for (s32 i = 0; i < 8; i++) {
        A<u8>(self, 0x1C + i * 0x10) = 0;
    }
    fn_1_24688(self);
    return (s32)self;
}
