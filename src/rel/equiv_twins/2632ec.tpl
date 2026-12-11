//@ group: fn_1_2632EC
//@ reference: fn_1_2632EC
// 972 B, 3 copies. std::vector<8-byte element>::insert(pos, n, value) with
// strong exception safety: capacity 0, size 4, begin 8. Reallocates when
// size+n exceeds capacity (doubling, capped at 0x1FFFFFFF, allocator at
// fn_1_236CD0(n*8, 0xE), the old block released by fn_1_38298(tmp, -1)),
// otherwise moves the tail, shifts the middle backwards and fills n copies
// from value, adjusting value when it points inside the moved range. The
// length_error path builds the message string and calls the throw helper.
#include "rel/twins.h"

extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

struct Eq2632ECVec {
    u32 cap;        // 0x00
    u32 size;       // 0x04
    u32* begin;     // 0x08
};

struct Eq2632ECGuard {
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
extern void ${s9}(char* msg, Eq2632ECGuard* g, void (*dtor)(void*));
extern void* ${s10}(u32 size, int align);
extern void ${s11}(Eq2632ECVec* v, int flag);
}

extern "C" void ${name}(Eq2632ECVec* v, u32* pos, u32 n, u32* value) {
    if (n == 0) return;
    if (n > 0x1FFFFFFF || v->size > 0x1FFFFFFF - n) {
        Eq2632ECGuard g;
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
        Eq2632ECVec tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = v->cap != 0 ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x10000000) newcap *= 2;
            else newcap = 0x1FFFFFFF;
        }
        tmp.begin = (u32*)${s10}(newcap * 8, 0xE);
        tmp.cap = newcap;
        u32* last = v->begin + v->size * 2;
        u32* src = v->begin;
        while (src < pos) {
            u32 w0 = src[0];
            u32 w1 = src[1];
            tmp.begin[tmp.size * 2] = w0;
            tmp.begin[tmp.size * 2 + 1] = w1;
            src += 2;
            tmp.size++;
        }
        u32 left = n;
        while (left != 0) {
            tmp.begin[tmp.size * 2] = value[0];
            tmp.begin[tmp.size * 2 + 1] = value[1];
            left--;
            tmp.size++;
        }
        while (src < last) {
            tmp.begin[tmp.size * 2] = src[0];
            tmp.begin[tmp.size * 2 + 1] = src[1];
            src += 2;
            tmp.size++;
        }
        u32 c = v->cap;
        u32 s = v->size;
        u32* b = v->begin;
        v->cap = tmp.cap;
        v->size = tmp.size;
        v->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        ${s11}(&tmp, -1);
    } else {
        u32* end = v->begin + v->size * 2;
        u32 after = (u32)(end - pos) / 2;
        u32 left = n;
        u32* val = value;
        if (left > after) {
            u32* dst = end;
            while (left > after) {
                dst[0] = value[0];
                dst[1] = value[1];
                dst += 2;
                left--;
                v->size++;
            }
            u32* src = pos;
            while (src < end) {
                dst[0] = src[0];
                dst[1] = src[1];
                src += 2;
                dst += 2;
                v->size++;
            }
        } else {
            u32* dst = end;
            u32* src = end - n * 2;
            while (src < end) {
                dst[0] = src[0];
                dst[1] = src[1];
                src += 2;
                dst += 2;
                v->size++;
            }
            u32* shiftend = pos + (after - n) * 2;
            u32* dst2 = end;
            if (shiftend <= val && val < end) val = val + n * 2;
            while (shiftend > pos) {
                shiftend -= 2;
                dst2 -= 2;
                dst2[0] = shiftend[0];
                dst2[1] = shiftend[1];
            }
        }
        u32* d = pos;
        while (left != 0) {
            d[0] = val[0];
            d[1] = val[1];
            left--;
            d += 2;
        }
    }
}
