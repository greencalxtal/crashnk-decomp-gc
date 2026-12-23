// Cut from the unit at 0x2623FC: only .text 0x2623FC..0x26265C; the rest of that
// range is owned by other units.
// REL unit .text 0x2623FC..0x2642B4: fn_1_2623FC
// and fn_1_26265C sweep pair finders (sorted 12-byte
// interval lists, cror >= inner matches, strict >
// outer matches, fn_1_262DAC emit); fn_1_2627F8
// sort wrapper; fn_1_262828 bitmask field test;
// fn_1_262B38 overlap test (same-body/flag gates,
// AABB, type-0x400 transforms via fn_1_284CA0,
// mask test, user callback unkAC); fn_1_262DAC
// ordered pair emit with dedupe search;
// fn_1_262EAC list migration; fn_1_263020
// quicksort (insertion cutoff, cycling pivots).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern s32 lbl_1_bss_66B2C;
extern u8 lbl_1_bss_66B30;

typedef u8 (*UserFn)(void* a, void* b);
typedef void (*Slot2Fn)(void* self, int one);

extern "C" {
void fn_1_2623FC(void* arg0, void* arg1);
void fn_1_26265C(void* arg0);
void fn_1_2627F8(void* arg0, void* arg1);
u8 fn_1_262828(void* arg0, u32 arg1, u32 arg2);
u8 fn_1_262B38(void* arg0, void* arg1, void* arg2);
void fn_1_262DAC(void* arg0, void* arg1, void* arg2);
void fn_1_262EAC(void* arg0, u8 arg1, u8 arg2);
void fn_1_263020(void* arg0, void* arg1);
void fn_1_2622C4(void* self, void* list, void* src);
void fn_1_263718(void* list, int minus1);
void fn_1_263250(void** out, void* container, void* key);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263778(void* a, void* b, void* c);
void* fn_1_263898(void* begin, void* end, void* pivotHolder);
void* fn_1_263A58(void* begin, void* end, void* pivotHolder);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263C48(void* begin, void* end);
u8 fn_1_284CA0(void* a, void* b, void* c, void* d, f32 f1, f32 f2,
               f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9,
               f32 f10, f32 f11);
void fn_1_28EE64(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};

extern "C" void fn_1_2627F8(void* arg0_, void* arg1_);

extern "C" u8 fn_1_262828(void* arg0_, u32 arg1, u32 arg2);

static inline void emitPair(void* arg0, void* a, void* b) {
    fn_1_262DAC(arg0, a, b);
}

extern "C" void fn_1_2623FC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    struct Vec3 list;
    list.f0 = 0;
    list.count = 0;
    list.data = 0;
    fn_1_2622C4(arg0_, &list, arg1_);
    fn_1_2627F8(arg0_, &list);
    if (*(u8*)(arg0 + 0x185) != 0) {
        fn_1_2622C4(arg0_, arg0 + 0x1AC, arg0 + 0x28);
        fn_1_2627F8(arg0_, arg0 + 0x1AC);
        *(u8*)(arg0 + 0x185) = 0;
    }
    char* c1 = *(char**)(arg0 + 0x1A8);
    char* c1end = c1 + *(s32*)(arg0 + 0x1A4) * 12;
    char* c2 = *(char**)(arg0 + 0x1B4);
    char* c2end = c2 + *(s32*)(arg0 + 0x1B0) * 12;
    char* c3 = *(char**)(arg0 + 0x1C0);
    char* c3end = c3 + *(s32*)(arg0 + 0x1BC) * 12;
    char* cur = (char*)list.data;
    char* curEnd = cur + list.count * 12;
    while (cur != curEnd) {
        char* inner = cur + 12;
        while (inner != curEnd) {
            if (*(f32*)(cur + 4) < *(f32*)(inner + 0)) {
                break;
            }
            emitPair(arg0_, *(void**)(cur + 8), *(void**)(inner + 8));
            inner += 12;
        }
        while (c1 != c1end && *(f32*)(c1 + 4) < *(f32*)(cur + 0)) {
            c1 += 12;
        }
        {
            char* q = c1;
            while (q != c1end) {
                if (*(f32*)(cur + 4) < *(f32*)(q + 0)) {
                    break;
                }
                u32* arr = *(u32**)((char*)arg1_ + 8);
                u32* arrEnd = arr + *(s32*)((char*)arg1_ + 4);
                u32* s = arr;
                while (s != arrEnd && *s != (u32)*(void**)(q + 8)) {
                    s++;
                }
                if (s != arrEnd) {
                    emitPair(arg0_, *(void**)(cur + 8),
                             *(void**)(q + 8));
                }
                q += 12;
            }
        }
        while (c2 != c2end && *(f32*)(c2 + 4) < *(f32*)(cur + 0)) {
            c2 += 12;
        }
        {
            char* q = c2;
            while (q != c2end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        while (c3 != c3end && *(f32*)(c3 + 4) < *(f32*)(cur + 0)) {
            c3 += 12;
        }
        {
            char* q = c3;
            while (q != c3end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        cur += 12;
    }
    fn_1_263718(&list, 0);
}

extern "C" void fn_1_26265C(void* arg0_);

extern "C" u8 fn_1_262B38(void* arg0_, void* arg1_, void* arg2_);

extern "C" void fn_1_262DAC(void* arg0_, void* arg1_, void* arg2_);

extern "C" void fn_1_262EAC(void* arg0_, u8 arg1, u8 arg2);

extern "C" void fn_1_263020(void* arg0_, void* arg1_);
