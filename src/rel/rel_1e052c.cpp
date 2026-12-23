// REL unit .text 0x1E052C..0x1E08D0: fn_1_1E052C (per-frame channel update and
// entry-list push/pop) and fn_1_1E081C (cached value pair). Equivalent, not matched.

typedef unsigned long u32;
typedef long s32;
typedef short s16;
typedef long long s64;

extern "C" {
float __cvt_sll_flt(s64 v);
float fn_1_1E1A90(void* p, float v);
int fn_8005A5AC(void* p, void* meta);
void fn_800AE3C0(void* p, s32 count, u32 x);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800F7BCC(void* manager, void* entry, s32 index);
s32 fn_801362B8(void* a, void* b);
void fn_1_1E17E0(void* self, s32 idx);
void fn_1_1E18B4(void* self);
void fn_800590E4(void* p);
extern const float lbl_1_rodata_17338;
extern char* lbl_8023955C;
extern char* lbl_80239558;
extern char* lbl_80239560;
extern void* lbl_80239380;
extern char* lbl_80233CF8;
extern char* lbl_1_bss_551A4;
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

extern "C" void fn_1_1E052C(char* self, char* obj) {
    if (*(void**)(self + 0x2C) != 0) {
        void** vt = *(void***)obj;
        s64 raw = ((s64 (*)(void*))vt[0x5C / 4])(obj);
        float t = lbl_1_rodata_17338 * __cvt_sll_flt(raw);
        float v = fn_1_1E1A90(*(void**)(self + 0x2C), t);
        self[0x34] = (v != *(float*)(self + 0x20));
        *(float*)(self + 0x20) = v;
    }

    if (self[0x34] != 0) {
        float v = *(float*)(self + 0x20);
        s32 n = *(s32*)(*(char**)(self + 0x24) + 8);
        for (s32 i = 0; i < n; i++) {
            u32 flags = *(u32*)(self + 0x30);
            char* base = (char*)((u32*)*(char**)(*(char**)(self + 0x24) + 0x10))[i];
            if (flags & 0xE) {
                char* p = base + *(u32*)(lbl_8023955C + 8);
                if (flags & 0x2) *(float*)(p + 0) = v;
                if (flags & 0x4) *(float*)(p + 4) = v;
                if (flags & 0x8) *(float*)(p + 8) = v;
            }
            if (flags & 0x71) {
                char* p = base + *(u32*)(lbl_80239558 + 8);
                if (flags & 0x10) *(float*)(p + 0) = v;
                if (flags & 0x20) *(float*)(p + 4) = v;
                if (flags & 0x40) *(float*)(p + 8) = v;
                if (flags & 0x01) *(float*)(p + 0xC) = v;
            }
            if (flags & 0x380) {
                char* p = base + *(u32*)(lbl_80239560 + 8);
                if (flags & 0x080) *(float*)(p + 0) = v;
                if (flags & 0x100) *(float*)(p + 4) = v;
                if (flags & 0x200) *(float*)(p + 8) = v;
            }
        }
        self[0x34] = 0;
    }

    char* e = lbl_1_bss_551A4;
    char* m = *(char**)(obj + 0x34);
    LIST_PUSH(m, e);
    fn_801362B8(obj, self);
    LIST_POP(m, lbl_1_bss_551A4);
}

// Returns the (hi, lo) pair cached at self+0x28; refills it from lbl_80233CF8 on first use.
extern "C" s64 fn_1_1E081C(char* self) {
    char* q = *(char**)(self + 0xF0);
    s32 cnt = *(s32*)(q + 8);
    if (cnt != 0) {
        u32* ent = (u32*)(*(char**)(q + 0x10) + (cnt - 1) * 8);
        return ((s64)ent[0] << 32) | ent[1];
    }
    if (self[0x30] == 0) {
        if (self[0x18] != 0) {
            *(u32*)(self + 0x28) = *(u32*)(self + 0x10);
            *(u32*)(self + 0x2C) = *(u32*)(self + 0x14);
        } else {
            void** vt = *(void***)lbl_80233CF8;
            s64 r = ((s64 (*)(void*))vt[0x5C / 4])(lbl_80233CF8);
            *(u32*)(self + 0x28) = (u32)(r >> 32);
            *(u32*)(self + 0x2C) = (u32)r;
        }
        self[0x30] = 1;
    }
    return ((s64)*(u32*)(self + 0x28) << 32) | *(u32*)(self + 0x2C);
}
