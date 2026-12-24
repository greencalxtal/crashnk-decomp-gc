// REL unit .text 0x103380..0x103814 (game audio): two voice-pick entry points.
// fn_1_103380 gates on an id, fn_1_1035B0 gates on a position. Both finish in
// pickVoice, whose candidate tail is identical in retail. Equivalent C, not
// matching: names are local placeholders.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_B834;

s32 fn_1_105D98(void* self, s32 id, s32 idx, s32 i);
void fn_1_2140C4(void* handle, void* arg);
void fn_1_214160(void* handle);
void fn_1_21423C(void* handle);
void* fn_1_392DC(void* base, u32 index);
s32 fn_1_59A10(s32 id);
s32 fn_1_59BB8(s32 m);
}

extern "C" {

// Call vtable slot 0x14 of obj with one s32 argument.
static s32 vcall14(void* obj, s32 arg) {
    void* vt = AT(obj, 0x0, void*);
    return ((s32 (*)(void*, s32))AT(vt, 0x14, void*))(obj, arg);
}

// Collect the candidates, let the host pick one, then take it if its priority
// beats the current one (self+0x2EC) or the handle is idle.
static void* pickVoice(void* self, s32 id, s32 idx) {
    s32 cand[10];
    s32 n = 0;
    for (s32 i = 0; i < 10; i++) {
        s32 v = fn_1_105D98(self, id, idx, i);
        if (v != -1) {
            cand[n] = v;
            n += 1;
        }
    }
    if (n == 0) {
        return 0;
    }
    s32 pick = cand[vcall14(AT(self, 0x2A4, void*), n)];
    if (AT(lbl_1_bss_28B0, 0x184, s32) != 0 && AT(AT(lbl_1_bss_84C0, 0x10, void*), 0x8, u32) == 0) {
        return 0;
    }
    void* var = AT(self, 0x2B8, void**)[pick];
    void* handle = AT(AT(AT(AT(self, 0x294, void*), 0x1C, void*), 0x10, void*), 0x4, void*);
    if (AT(handle, 0x14, u32) == 0 || AT(var, 0x24, s32) > AT(self, 0x2EC, s32)) {
        AT(self, 0x2EC, s32) = AT(var, 0x24, s32);
        fn_1_214160(handle);
        fn_1_21423C(handle);
        if (AT(var, 0x28, u32) != 0) {
            fn_1_2140C4(handle, AT(var, 0x28, void*));
        }
        return var;
    }
    return 0;
}

void* fn_1_103380(void* self, s32 id, s32 idx) {
    void* ent = (u8*)self + idx * 8;
    if (vcall14(AT(self, 0x2A4, void*), 0x64) > AT(ent, 0x4, s32)) {
        return 0;
    }
    if (AT(ent, 0x8, u8) != 0 && AT(lbl_1_bss_28B0, 0x180, s32) != 5) {
        void* list = lbl_1_bss_B834;
        s32 n = AT(list, 0x154, s32);
        s32 k = 0;
        for (; k < n; k++) {
            s32 v = AT(fn_1_392DC(list, k), 0x0, s32);
            if (id == fn_1_59A10(v)) {
                break;
            }
            if (id == 0x1A && fn_1_59BB8(v) == 1) {
                break;
            }
            if (id == 0x1B && fn_1_59BB8(v) == 2) {
                break;
            }
        }
        if (k == n) {
            return 0;
        }
    }
    return pickVoice(self, id, idx);
}

void* fn_1_1035B0(void* self, const float* pos, s32 id, s32 idx) {
    void* ent = (u8*)self + idx * 8;
    if (vcall14(AT(self, 0x2A4, void*), 0x64) > AT(ent, 0x4, s32)) {
        return 0;
    }
    if (AT(ent, 0x8, u8) != 0 && AT(lbl_1_bss_28B0, 0x180, s32) != 5) {
        void* list = lbl_1_bss_B834;
        s32 n = AT(list, 0x154, s32);
        s32 k = 0;
        for (; k < n; k++) {
            if (id == fn_1_59A10(AT(fn_1_392DC(list, k), 0x0, s32))) {
                break;
            }
        }
        if (k == n) {
            return 0;
        }
    }
    if (AT(self, 0x2F9, u8) == 0) {
        void* e = AT(AT(self, 0x294, void*), 0x10, void*);
        float dx = AT(e, 0x3C, float) - pos[0];
        float dy = AT(e, 0x40, float) - pos[1];
        float dz = AT(e, 0x44, float) - pos[2];
        if (dz * dz + (dx * dx + dy * dy) > 225.0f) {
            return 0;
        }
    }
    return pickVoice(self, id, idx);
}

}
