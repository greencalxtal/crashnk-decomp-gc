// REL unit .text 0xEDCC4..0xEE394 (six HUD element functions).
//
// Shared tail (every function that refreshes the element): the element's
// object at +0x8C gets its colour-alpha and float fields copied in, the name
// is resolved with fn_1_1E4830 and fn_80147C6C, and the renderer reached via
// element+0x9C -> +0x20 -> +0x10 is told to set the item (vtable +0x90). With
// no object it is told to reset (vtable +0x78).
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders. Argument registers the callee reads, in case the caller
// does not write them:
//   - fn_1_ED2F0: r3 = self (r3 is not changed before the call).
//   - fn_1_1E4830: r3 = the +0x8C object, r4 = renderer+0xC, r5 = name,
//     r6/r7 = element +0x90/+0x94, r8 = element+0x20 + 0x20.
//   - strcmp in fn_1_EDD8C: r4 = the argument name (still in r4).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

#define NULL 0

// Object at element+0x8C: refcounted (count in the low 23 bits of +4).
struct HudObj {
    char pad0[4];
    u32 refs;
    char pad8[0x24];
    s32 unk2C;   // <- element+0xA4
    float unk30; // <- element+0x3C
};

struct HudMid {
    char pad0[0x10];
    void** unk10; // *unk10 is the renderer object
};

struct HudNode {
    char pad0[0x20];
    HudMid* unk20;
};

struct HudElem {
    char pad0[0x20];
    char* unk20;     // passed as (unk20 + 0x20) to the renderer
    char pad24[0x18];
    float unk3C;
    char pad40[8];
    float col[4];    // +0x48 .. +0x57: r, g, b, a (fn_1_EE230)
    char name[0x34]; // +0x58
    HudObj* unk8C;
    u32 unk90;
    u32 unk94;
    char pad98[4];
    HudNode* unk9C;
    char padA0[4];
    s32 unkA4;
};

extern "C" void fn_1_ED2F0(void* self);
extern "C" void fn_1_1E4830(HudObj* obj, void* rend_c, const char* name, u32 c90, u32 c94, char* p);
extern "C" s32 fn_80147C6C(HudObj* obj, const char* name);
extern "C" void fn_800590E4(void*);
extern "C" void fn_80082340(char* buf);
extern "C" s32 fn_1_13A2DC(char* buf, u32 n, const char* fmt, const char* s);
extern "C" char* fn_1_9FF4(const char* table, char* key);
extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strncpy(char* dst, const char* src, unsigned long n);
extern "C" void fn_1_EE140(HudElem* self, u32* pair);

extern "C" char* lbl_1_bss_1ED2C; // pointer to global HUD state (+0x181: enable byte)
extern "C" char* lbl_1_bss_84C0;  // pointer -> +4 pointer -> +8 u32 (fade source)
extern "C" float lbl_1_bss_3CA6C; // fade level
extern "C" s8 lbl_1_bss_3CA70;    // fade level initialised flag
extern "C" const char lbl_1_data_13B4C[]; // "HUD_%s"
extern "C" const char lbl_1_data_13B54[]; // "ldict.dct"

// Virtual slot of an object: vtable pointer at +0, slot at byte offset off.
static inline void* vslot(void* obj, u32 off) {
    return (*(void***)obj)[off / 4];
}

// Shared refresh tail, expanded in each function as in retail (mwcc does not
// inline the static helper here). renderer = **(self+0x9C+0x20+0x10).
#define HUD_REFRESH(self_)                                                            \
    do {                                                                              \
        void* rend_ = *(self_)->unk9C->unk20->unk10;                                  \
        if ((self_)->unk8C != NULL) {                                                 \
            (self_)->unk8C->unk2C = (self_)->unkA4;                                   \
            (self_)->unk8C->unk30 = (self_)->unk3C;                                   \
            fn_1_1E4830((self_)->unk8C, *(void**)((char*)rend_ + 0xC), (self_)->name, \
                        (self_)->unk90, (self_)->unk94, (self_)->unk20 + 0x20);       \
            s32 h_ = fn_80147C6C((self_)->unk8C, (self_)->name);                      \
            ((void (*)(void*, s32, s32, s32))vslot(rend_, 0x90))(rend_, 3, h_, 0);    \
        } else {                                                                      \
            ((void (*)(void*, void*))vslot(rend_, 0x78))(rend_, (self_)->unk20 + 0x20); \
        }                                                                             \
    } while (0)

extern "C" void fn_1_EDCC4(HudElem* self) {
    fn_1_ED2F0(self);
    HUD_REFRESH(self);
}

extern "C" void fn_1_EDD8C(HudElem* self, const char* name) {
    if (name != NULL && strcmp(self->name, name) != 0) {
        const char* src = NULL;
        s8 c = (s8)*name;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            char buf[128];
            fn_1_13A2DC(buf, 0x80, lbl_1_data_13B4C, name);
            fn_80082340(buf);
            src = fn_1_9FF4(lbl_1_data_13B54, buf);
        }
        if (src == NULL) {
            src = name;
        }
        strncpy(self->name, src, 0x32);
        HUD_REFRESH(self);
    }
}

extern "C" void fn_1_EDEE8(HudElem* self) {
    char* g = lbl_1_bss_1ED2C;
    if (*(u8*)(g + 0x181) != 0) {
        u32 pair[2];
        pair[0] = self->unk90;
        pair[1] = self->unk94;
        if (lbl_1_bss_3CA70 == 0) {
            lbl_1_bss_3CA70 = 1;
            lbl_1_bss_3CA6C = 0.5f;
        }
        char* p = lbl_1_bss_84C0;
        char* q = *(char**)(p + 4);
        u32 fade_src = *(u32*)(q + 8);
        float alpha_in = (float)(pair[0] >> 24) / 255.0f;
        float t = alpha_in - 0.001f * lbl_1_bss_3CA6C * (float)(s32)fade_src;
        float var = (t >= 0.0f) ? t : 0.0f;
        s32 a = (s32)(255.0f * var);
        pair[0] = ((u32)a << 24) | (pair[0] & 0xFFFFFF);
        pair[1] = ((u32)a << 24) | (pair[1] & 0xFFFFFF);
        fn_1_EE140(self, pair);
    }
}

extern "C" void fn_1_EE03C(HudElem* self, HudObj* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs + 1;
    }
    HudObj* old = self->unk8C;
    if (old != NULL) {
        old->refs = old->refs - 1;
        if ((old->refs & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    self->unk8C = obj;
    HUD_REFRESH(self);
}

extern "C" void fn_1_EE140(HudElem* self, u32* pair) {
    u32 c0 = pair[0];
    if (c0 != self->unk90 || pair[1] != self->unk94) {
        self->unk90 = c0;
        self->unk94 = pair[1];
        HUD_REFRESH(self);
    }
}

extern "C" void fn_1_EE230(HudElem* self, const float* rgba) {
    self->col[0] = rgba[0];
    self->col[1] = rgba[1];
    self->col[2] = rgba[2];
    self->col[3] = rgba[3];
    u32 c = (u32)(s32)(255.0f * rgba[0]) | ((u32)(s32)(255.0f * rgba[1]) << 8) |
            ((u32)(s32)(255.0f * rgba[3]) << 24) | ((u32)(s32)(255.0f * rgba[2]) << 16);
    if (c != self->unk90 || c != self->unk94) {
        self->unk90 = c;
        self->unk94 = c;
        HUD_REFRESH(self);
    }
}
