// REL unit .text 0x103B9C..0x10476C (game audio): the voice driver's per-frame
// update (fn_1_103B9C) and its five-pass variant (fn_1_104020). Both drain a
// command ring of four ops (0..3) and refresh the voice list against the
// listener matrix. Equivalent C, not matching: names are local placeholders.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_84C0;
extern s32 lbl_802339D8;
extern u8 lbl_802399F0[];
extern s32 lbl_1_data_15AEC;
extern s32 lbl_1_data_15AF0;

void fn_1_10476C(void* self);
void fn_1_104860(void* self);
void fn_1_106E88(void* p);
void fn_1_106EE4(void* p);
void fn_1_106F40(void* p);
void fn_1_106F9C(void* p);
void fn_1_108188(void* p, float* vec);
void fn_1_1085DC(void* p);
void fn_1_108620(void* p);
void fn_1_108680(void* p);
void* fn_1_10B98(void* p, s32 m);
void fn_1_138D9C(u32 arg);
void fn_1_213BBC(void* node, const void* mat);
void fn_1_214160(void* handle);
void fn_1_214288(void* handle);
void fn_800A82D4(void* out, void* a, void* b);
void fn_1_104020(void* self);
}

extern "C" {

typedef void (*Fn1)(void*);
typedef void (*Fn3)(void*, float*, s32);

// Virtual call with no argument, slot in bytes (0x58 / 0x5C on the host).
static void vcallV(void* obj, u32 slot) {
    void* vt = AT(obj, 0x0, void*);
    ((Fn1)AT(vt, slot, void*))(obj);
}

// Object+0xC holds a table; its slot 0xC takes (obj, vec, value).
static void callVec(void* obj, float* vec, s32 value) {
    void* tbl = AT(obj, 0xC, void*);
    ((Fn3)AT(tbl, 0xC, void*))(obj, vec, value);
}

static void ringPush(void* ring, s32 value) {
    u32 w = AT(ring, 0x10, u32);
    AT(ring, 0x4, s32*)[w] = value;
    AT(ring, 0x10, u32) = (w + 1) % AT(ring, 0x8, u32);
}

static void* voiceHandle(void* self) {
    void* sub = AT(AT(self, 0x294, void*), 0x1C, void*);
    return AT(AT(sub, 0x10, void*), 0x4, void*);
}

// One ring op: 0/1 run the two release paths, 2 and 3 start and stop the voice
// group (direct per-entry calls when the host has bit 2 set, else a ring push).
static void dispatchVoice(void* self, s32 op) {
    u32 hostBit2 = AT(AT(self, 0x294, void*), 0x8, u32) & 2;
    switch (op) {
    case 0:
        fn_1_10476C(self);
        break;
    case 1:
        fn_1_104860(self);
        break;
    case 2: {
        if (hostBit2) {
            for (s32 i = 0; i < AT(self, 0x2B4, s32); i++) {
                fn_1_106EE4(AT(self, 0x2AC, void**)[i]);
            }
            for (s32 j = 0; j < AT(self, 0x2CC, s32); j++) {
                fn_1_108620(AT(self, 0x2C8, void**)[j]);
            }
        } else {
            ringPush(AT(self, 0x2A8, void*), lbl_1_data_15AEC);
        }
        void* h = voiceHandle(self);
        fn_1_214160(h);
        fn_1_214288(h);
        AT(self, 0x2F8, u8) = 1;
        break;
    }
    case 3:
        AT(self, 0x2F8, u8) = 0;
        if (hostBit2) {
            for (s32 i = 0; i < AT(self, 0x2B4, s32); i++) {
                fn_1_106F40(AT(self, 0x2AC, void**)[i]);
            }
            for (s32 j = 0; j < AT(self, 0x2CC, s32); j++) {
                fn_1_108680(AT(self, 0x2C8, void**)[j]);
            }
        } else {
            ringPush(AT(self, 0x2A8, void*), lbl_1_data_15AF0);
        }
        break;
    }
}

// Pop and dispatch every queued op.
static void ringDispatchAll(void* self) {
    void* ring = AT(self, 0x2A8, void*);
    while (AT(ring, 0xC, u32) != AT(ring, 0x10, u32)) {
        u32 c = AT(ring, 0xC, u32);
        s32 op = AT(ring, 0x4, s32*)[c];
        AT(ring, 0xC, u32) = (c + 1) % AT(ring, 0x8, u32);
        dispatchVoice(self, op);
    }
}

// Pop the queue without running it.
static void ringDrop(void* self) {
    void* ring = AT(self, 0x2A8, void*);
    while (AT(ring, 0xC, u32) != AT(ring, 0x10, u32)) {
        AT(ring, 0xC, u32) = (AT(ring, 0xC, u32) + 1) % AT(ring, 0x8, u32);
    }
}

// Listener refresh: pick the emitter matrix, transform the voice list by the
// listener position, then let the host run its update slot 0x5C.
static void refreshVoices(void* self) {
    void* host = AT(self, 0x294, void*);
    void* obj = AT(host, 0x10, void*);
    u8 mat[0x40];
    s32 status;
    if (AT(lbl_1_bss_28B0, 0x60, s32) == 7) {
        fn_800A82D4(&status, mat, fn_1_10B98(lbl_1_bss_4604, 0));
        if (lbl_802339D8 == status) {
            fn_1_213BBC(obj, mat);
        } else {
            fn_1_213BBC(obj, lbl_802399F0);
        }
    } else {
        fn_1_213BBC(obj, lbl_802399F0);
    }
    float vec[3];
    vec[0] = AT(obj, 0x3C, float);
    vec[1] = AT(obj, 0x40, float);
    vec[2] = AT(obj, 0x44, float);
    for (s32 i = 0; i < AT(self, 0x2D4, s32); i++) {
        fn_1_108188(AT(self, 0x2D0, void**)[i], vec);
    }
    s32 cfg = AT(AT(lbl_1_bss_84C0, 0x4, void*), 0xC, s32);
    for (s32 j = 0; j < AT(self, 0x2CC, s32); j++) {
        callVec(AT(self, 0x2C8, void**)[j], vec, cfg);
    }
    vcallV(host, 0x5C);
    for (s32 k = 0; k < AT(self, 0x2B4, s32); k++) {
        fn_1_106F9C(AT(self, 0x2AC, void**)[k]);
    }
}

void fn_1_103B9C(void* self) {
    void* host = AT(self, 0x294, void*);
    u32 notListener = (AT(host, 0x8, u32) >> 1) & 1;
    if (notListener == 0) {
        vcallV(host, 0x58);
        ringDispatchAll(self);
    }
    for (s32 i = 0; i < AT(self, 0x2B4, s32); i++) {
        void* p = AT(self, 0x2AC, void**)[i];
        if (p != 0) {
            fn_1_106E88(p);
        }
    }
    for (s32 j = 0; j < AT(self, 0x2CC, s32); j++) {
        void* p = AT(self, 0x2C8, void**)[j];
        if (p != 0) {
            fn_1_1085DC(p);
        }
    }
    fn_1_104860(self);
    void* h = voiceHandle(self);
    fn_1_214160(h);
    fn_1_214288(h);
    if (notListener == 0) {
        refreshVoices(self);
    }
    ringDrop(self);
    fn_1_104020(self);
}

void fn_1_104020(void* self) {
    void* host = AT(self, 0x294, void*);
    u32 notListener = (AT(host, 0x8, u32) >> 1) & 1;
    if (notListener != 0) {
        refreshVoices(self);
    }
    for (s32 n = 0; n < 5; n++) {
        vcallV(host, 0x58);
        ringDispatchAll(self);
        fn_1_138D9C(0x10);
        refreshVoices(self);
    }
    if (notListener != 0) {
        vcallV(host, 0x58);
        ringDispatchAll(self);
    }
}

}
