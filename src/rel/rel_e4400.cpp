// REL unit .text 0xE4400..0xE477C (HUD): releases the HUD's scene objects
// (the inverse of fn_1_E3838). Only offsets and callees are verified.
//
// EQUIVALENT, not matching.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

struct Obj {
    void** vt;  // 0x00
    s32 refs;   // 0x04
};

struct Hud {
    u8 pad0[0x498];
    Obj* scene;  // 0x498
    u8 pad49c[4];
    u8 ready;    // 0x4A0
    u8 pad4a1[0x550 - 0x4A1];
    Obj* f550;   // 0x550
    Obj* f554;   // 0x554
    Obj* f558;   // 0x558
    Obj* f55c;   // 0x55C
    Obj* f560;   // 0x560
    Obj* f564;   // 0x564
    Obj* f568;   // 0x568
    Obj* f56c;   // 0x56C
    Obj* f570;   // 0x570
};

#define PTR(o, off) (*(void**)((u8*)(o) + (off)))

extern "C" void* lbl_802333A8;
extern "C" void* lbl_1_bss_4604;
extern "C" char lbl_1_data_1307C[];
extern "C" char lbl_1_data_13084[];

extern "C" void* fn_80046988(s32 size);
extern "C" void* fn_8004679C(void* mem);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void fn_800590E4(void* o);
extern "C" void fn_80166B74(void* mgr, void* node);
extern "C" void fn_80166BF0(void* mgr, void* a, void* b);
extern "C" void fn_8014B2FC(Obj* a, Obj* b);

// Pooled, reference-counted string: the header sits 8 bytes before the text.
static inline void* Intern(const char* text) {
    if (text == 0) {
        return 0;
    }
    if (lbl_802333A8 == 0) {
        void* pool = fn_80046988(0x10);
        if (pool != 0) {
            pool = fn_8004679C(pool);
        }
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

// Retail keeps both strings on the stack and releases them on scope exit.
struct HudStr {
    void* p;
    HudStr(const char* text) : p(Intern(text)) {}
    ~HudStr() {
        if (p != 0) {
            u32* h = (u32*)p - 2;
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) {
                fn_8006BD54((void*)h[0], h);
            }
        }
    }
};

static inline void Release(Obj*& o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
    o = 0;
}

extern "C" void fn_1_E4400(Hud* self) {
    HudStr a(lbl_1_data_1307C);
    HudStr b(lbl_1_data_13084);
    void* mgr = *(void**)PTR(lbl_1_bss_4604, 8);

    fn_80166B74(mgr, PTR(self->scene, 8));
    fn_80166BF0(mgr, a.p, PTR(self->scene, 8));
    fn_80166BF0(mgr, PTR(self->scene, 8), b.p);
    fn_8014B2FC(self->scene, 0);
    self->ready = 0;

    Release(self->f558);
    Release(self->f55c);
    Release(self->f560);
    Release(self->f564);
    Release(self->f568);
    Release(self->f56c);
    Release(self->f570);
    Release(self->f554);
    Release(self->f550);
    Release(self->scene);
}
