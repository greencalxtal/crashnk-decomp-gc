// REL unit .text 0x1E0B24..0x1E0F98: fn_1_1E0B24, the per-frame update of the
// alpha/colour channels with entry-list push/pop. Equivalent, not matched.

typedef unsigned char u8;
typedef unsigned long u32;
typedef long s32;
typedef short s16;
typedef long long s64;

extern "C" {
void fn_1_1E10A8(void* self);
void fn_1_1E0F98(void* self);
void fn_1_1E17E0(void* self, s32 idx);
void fn_1_1E18B4(void* self);
float __cvt_sll_flt(s64 v);
float fn_1_1E1A90(void* p, float v);
int fn_8005A5AC(void* p, void* meta);
void fn_800AE3C0(void* p, s32 count, u32 x);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800F7BCC(void* manager, void* entry, s32 index);
s32 fn_801362B8(void* a, void* b);
extern const float lbl_1_rodata_17344;
extern char* lbl_80233CF8;
extern char* lbl_80239380;
extern char* lbl_1_bss_55518;
extern u8 lbl_1_bss_5551C;
}

// Entry list of manager m: index = h0xA(e) + tab[h8(e)], slot = arr[index].
#define LIST_IDX(m, e) (*(s16*)((char*)(e) + 0xA) + ((u32*)*(char**)((char*)(m) + 0x44))[*(s16*)((char*)(e) + 8)])
#define LIST_ARR(m) (*(char**)(*(char**)((char*)(m) + 0x10) + 0x10))

// Push the descriptor e onto its slot's list (grows the list when full).
#define LIST_PUSH(m, e) do { \
    s32 _idx = LIST_IDX(m, e); \
    char* _ent = ((char**)LIST_ARR(m))[_idx]; \
    s32 _cnt = *(s32*)(_ent + 8); \
    if (_cnt < *(s32*)(_ent + 0xC)) *(s32*)(_ent + 8) = _cnt + 1; \
    else fn_800282F4(_ent, _cnt + 1, 4); \
    ((u32*)*(char**)(_ent + 0x10))[_cnt] = (u32)(e); \
    fn_800F7BCC(m, _ent, _idx); \
} while (0)

// Pop the last entry of the slot's list, calling its callback with the item first.
#define LIST_POP(m, e) do { \
    s32 _idx = LIST_IDX(m, e); \
    char* _ent = ((char**)LIST_ARR(m))[_idx]; \
    s32 _cnt = *(s32*)(_ent + 8); \
    void* _cb = *(void**)(_ent + 0x1C); \
    void* _item = ((void**)*(char**)(_ent + 0x10))[_cnt - 1]; \
    if (_cb) ((void (*)(void*, void*))_cb)(_item, *(void**)((char*)(m) + 0x30)); \
    *(s32*)(_ent + 8) = *(s32*)(_ent + 8) - 1; \
    fn_800F7BCC(m, _ent, _idx); \
} while (0)

extern "C" void fn_1_1E0B24(char* self, char* obj) {
    if (self[0x24] != 0) {
        if (self[0x34] == 1) fn_1_1E10A8(self);
        fn_1_1E0F98(self);
        self[0x24] = 0;
    }

    if (lbl_1_bss_5551C != 0) {
        fn_801362B8(obj, self);
        return;
    }

    if (*(u32*)(self + 0x38) != 0) {
        s64 raw = ((s64 (*)(void*))(*(void***)obj)[0x5C / 4])(obj);
        float t = lbl_1_rodata_17344 * __cvt_sll_flt(raw);
        float v = fn_1_1E1A90(*(void**)(self + 0x38), t);
        self[0x40] = (v != *(float*)(self + 0x28));
        *(float*)(self + 0x28) = v;
    }

    s64 cur = ((s64 (*)(void*))(*(void***)obj)[0x5C / 4])(obj);
    u32 hi = (u32)(cur >> 32);
    u32 lo = (u32)cur;
    int changed = ((*(u32*)(self + 0x48) ^ hi) | (*(u32*)(self + 0x4C) ^ lo)) != 0;
    if (changed) {
        s64 r = ((s64 (*)(void*))(*(void***)lbl_80233CF8)[0x5C / 4])(lbl_80233CF8);
        *(u32*)(self + 0x48) = (u32)(r >> 32);
        *(u32*)(self + 0x4C) = (u32)r;
        *(s32*)(self + 0x54) = 0;
    } else {
        *(s32*)(self + 0x54) += 1;
        if (*(s32*)(self + 0x54) >= *(s32*)(*(char**)(self + 0x30) + 8)) fn_1_1E18B4(self);
    }
    fn_1_1E17E0(self, *(s32*)(self + 0x54));

    if (self[0x40] != 0) {
        char* d = *(char**)(self + 0x2C);
        s32 n = *(s32*)(d + 8);
        for (s32 i = 0; i < n; i++) {
#ifdef PORT
            // shortcut: retail asm loads X->items[0] (lwz 0x10; lwz 0); the draft stopped at the array base
            char* r30 = *(char**)(*(char**)(*(char**)(((char**)*(char**)(d + 0x10))[i] + 0x20) + 0x10));
#else
            char* r30 = *(char**)(*(char**)(((char**)*(char**)(d + 0x10))[i] + 0x20) + 0x10);
#endif
            if (r30 != 0 && (fn_8005A5AC(r30, lbl_80239380) & 0xFF) == 0) r30 = 0;
            if (*(u32*)(self + 0x3C) & 0xF) {
                float tmp[4];
                fn_800AE3C0(tmp, 1, *(u32*)(r30 + 0x1C));
                u32 f = *(u32*)(self + 0x3C);
                if (f & 0x2) tmp[0] = *(float*)(self + 0x28);
                if (f & 0x4) tmp[1] = *(float*)(self + 0x28);
                if (f & 0x8) tmp[2] = *(float*)(self + 0x28);
                if (f & 0x1) tmp[3] = *(float*)(self + 0x28);
                ((void (*)(void*, void*))(*(void***)r30)[0x74 / 4])(r30, tmp);
            }
        }
        self[0x40] = 0;
    }

    char* e = lbl_1_bss_55518;
    char* m = *(char**)(obj + 0x34);
    LIST_PUSH(m, e);
    char* e2 = *(char**)(self + 0x20);
    LIST_PUSH(m, e2);
    fn_801362B8(obj, self);
    LIST_POP(m, *(char**)(self + 0x20));
    LIST_POP(m, lbl_1_bss_55518);
}
