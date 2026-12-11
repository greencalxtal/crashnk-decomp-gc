//@ group: fn_1_277348
//@ reference: fn_1_277348
// 1068 B, 2 copies. std::vector<0x18-byte element>::insert(pos, n, value):
// capacity 0, size 4, begin 8, maximum 0x0AAAAAAA. Reallocates when size+n
// exceeds capacity (doubling capped at 0x05555555, allocator fn_1_236CD0(n*24,
// 0xE), old block released by fn_1_275A64(tmp, -1)), otherwise moves the tail,
// shifts the middle backwards and fills n copies from value, adjusting value
// when it points inside the moved range. The length_error path builds the
// message string and calls the throw helper; each element copy is three
// 8-byte moves in retail.
#include "rel/twins.h"

extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

struct Eq277348Elem {
    u32 w[6];       // 0x18
};

struct Eq277348Vec {
    u32 cap;        // 0x00
    u32 size;       // 0x04
    Eq277348Elem* begin;  // 0x08
};

struct Eq277348Guard {
    void* vt;       // 0x00
    char* str;      // 0x04
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern void* ${s4}(u32 size);
extern void ${s5}(char** str, void* buf);
extern char ${s6};
extern char ${s7};
extern void ${s8}(void*);
extern void ${s9}(char* msg, Eq277348Guard* g, void (*dtor)(void*));
extern void* ${s10}(u32 size, int align);
extern void ${s11}(Eq277348Vec* v, int flag);
}

extern "C" void ${name}(Eq277348Vec* v, Eq277348Elem* pos, u32 n, Eq277348Elem* value) {
    if (n == 0) return;
    if (n > 0x0AAAAAAA || v->size > 0x0AAAAAAA - n) {
        Eq277348Guard g;
        g.vt = &${s1};
        g.vt = &${s2};
        u32 len = (u32)strlen(&${s3});
        char* buf = (char*)${s4}(len + 1);
        ${s5}(&g.str, buf);
        strcpy(g.str, &${s3});
        g.vt = &${s6};
        ${s9}(&${s7}, &g, ${s8});
    }
    if (v->size + n > v->cap) {
        Eq277348Vec tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = v->cap != 0 ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x05555555) newcap *= 2;
            else newcap = 0x0AAAAAAA;
        }
        tmp.begin = (Eq277348Elem*)${s10}(newcap * 0x18, 0xE);
        tmp.cap = newcap;
        Eq277348Elem* last = v->begin + v->size;
        Eq277348Elem* src = v->begin;
        while (src < pos) {
            Eq277348Elem e = *src;
            tmp.begin[tmp.size] = e;
            src++;
            tmp.size++;
        }
        u32 left = n;
        while (left != 0) {
            tmp.begin[tmp.size] = *value;
            left--;
            tmp.size++;
        }
        while (src < last) {
            tmp.begin[tmp.size] = *src;
            src++;
            tmp.size++;
        }
        u32 c = v->cap;
        u32 s = v->size;
        Eq277348Elem* b = v->begin;
        v->cap = tmp.cap;
        v->size = tmp.size;
        v->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        ${s11}(&tmp, -1);
    } else {
        Eq277348Elem* end = v->begin + v->size;
        u32 after = (u32)(end - pos);
        u32 left = n;
        Eq277348Elem* val = value;
        if (left > after) {
            Eq277348Elem* dst = end;
            while (left > after) {
                *dst = *value;
                dst++;
                left--;
                v->size++;
            }
            Eq277348Elem* src = pos;
            while (src < end) {
                *dst = *src;
                src++;
                dst++;
                v->size++;
            }
        } else {
            Eq277348Elem* dst = end;
            Eq277348Elem* src = end - n;
            while (src < end) {
                *dst = *src;
                src++;
                dst++;
                v->size++;
            }
            Eq277348Elem* shiftend = pos + (after - n);
            Eq277348Elem* dst2 = end;
            if (shiftend <= val && val < end) val = val + n;
            while (shiftend > pos) {
                shiftend--;
                dst2--;
                *dst2 = *shiftend;
            }
        }
        Eq277348Elem* d = pos;
        while (left != 0) {
            *d = *val;
            left--;
            d++;
        }
    }
}
