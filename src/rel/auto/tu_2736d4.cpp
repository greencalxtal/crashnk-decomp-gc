// main_rel unit .text 0x2736D4-0x273AA4: Vec<Pair> range insert (the 8-byte
// element std::vector::insert(pos, first, last)), strong exception safety.

#include "rel/havok_island.h"

extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

struct Guard {
    void* vt;  // 0x00
    char* str;  // 0x04
};

extern "C" {
extern char lbl_1_data_35558;
extern char lbl_1_data_35568;
extern char lbl_1_data_35578;
extern char lbl_1_rodata_1AA38;
extern char lbl_1_rodata_1AA70;
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_1_2588C4(void*);
void fn_800081C4(char* msg, Guard* g, void* dtor);
void* fn_1_236CD0(u32 size, int align);
void fn_1_38298(void* vec, int flag);
}

static inline void append(Vec<Pair>* v, Pair*& dst, const Pair* src) {
    if (dst != 0) {
        *dst = *src;
    }
    dst++;
    v->size++;
}

extern "C" void fn_1_2736D4(Vec<Pair>* v, Pair* pos, Pair* first, Pair* last, RangeTag tag) {
    u32 n = last - first;
    if (n == 0) {
        return;
    }
    if (n > 0x1FFFFFFF || v->size > 0x1FFFFFFF - n) {
        Guard g;
        g.vt = &lbl_1_data_35578;
        g.vt = &lbl_1_data_35568;
        fn_1_258AA8(&g.str, fn_80006D70(strlen(&lbl_1_rodata_1AA70) + 1));
        strcpy(g.str, &lbl_1_rodata_1AA70);
        g.vt = &lbl_1_data_35558;
        fn_800081C4(&lbl_1_rodata_1AA38, &g, (void*)fn_1_2588C4);
    }
    if (v->size + n <= v->cap) {
        Pair* end = v->data + v->size;
        u32 after = v->size - (pos - v->data);
        if (n > after) {
            Pair* mid = first + after;
            Pair* dst = end;
            for (Pair* src = mid; src != last; src++) {
                append(v, dst, src);
            }
            for (Pair* src = pos; src < end; src++) {
                append(v, dst, src);
            }
            last = mid;
        } else {
            Pair* dst = end;
            for (Pair* src = end - n; src < end; src++) {
                append(v, dst, src);
            }
            Pair* from = pos + (after - n);
            while (from > pos) {
                *--end = *--from;
            }
        }
        for (Pair* src = first; src < last; src++) {
            *pos++ = *src;
        }
    } else {
        Vec<Pair> tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.data = 0;
        u32 newCap = v->cap != 0 ? v->cap : 1;
        while (v->size + n > newCap) {
            if (newCap < 0x0FFFFFFF) {
                newCap *= 2;
            } else {
                newCap = 0x1FFFFFFF;
            }
        }
        Pair* dst = (Pair*)fn_1_236CD0(newCap * 8, 0xE);
        tmp.cap = newCap;
        tmp.data = dst;
        Pair* oldEnd = v->data + v->size;
        Pair* src = v->data;
        for (; src < pos; src++) {
            append(&tmp, dst, src);
        }
        for (; first != last; first++) {
            append(&tmp, dst, first);
        }
        for (; src < oldEnd; src++) {
            append(&tmp, dst, src);
        }
        if (&tmp != v) {
            u32 cap = tmp.cap;
            tmp.cap = v->cap;
            v->cap = cap;
            Pair* data = tmp.data;
            tmp.data = v->data;
            v->data = data;
            u32 size = tmp.size;
            tmp.size = v->size;
            v->size = size;
        }
        fn_1_38298(&tmp, -1);
    }
}
