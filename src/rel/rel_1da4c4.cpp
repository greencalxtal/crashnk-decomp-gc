// REL unit .text 0x1DA4C4..0x1DA8F8 (inside auto/tu_1da230): insert n copies of
// a value into a vector of 16-byte elements.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// vector {cap, size, begin} at self+0/+4/+8. n == 0 returns; n > 0x0FFFFFFF or
// size > 0x0FFFFFFF-n is the length error (message to stderr = &__files[2],
// abort). Reallocating path: growth doubles from cap (or 1) below 0x07FFFFFF
// and jumps to 0x0FFFFFFF, fn_1_236CD0(newcap*16, 0xE), copy the prefix, the n
// copies of value and the suffix into the new block, exchange the three
// fields, fn_1_1DAAA8(&tmp) and fn_1_236D24(old). In-place path: when n exceeds
// the tail, fill past the end then move the tail; otherwise move the tail up,
// shift the middle backwards and re-point value when it lies in the moved
// range; finally fill n copies at pos. Element copies are four word moves.

typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Vec4Vec {
    u32 cap;      // 0x0
    u32 size;     // 0x4
    Vec4* begin;  // 0x8
};

extern "C" {
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
void fn_1_1DAAA8(Vec4Vec* v);
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
extern char __files[];
extern char lbl_1_data_281A4;
}

extern "C" void fn_1_1DA4C4(Vec4Vec* v, Vec4* pos, u32 n, Vec4* value) {
    if (n == 0)
        return;
    if (n > 0x0FFFFFFF || v->size > 0x0FFFFFFF - n) {
        fprintf(&__files[0xa0], &lbl_1_data_281A4);
        abort();
    }
    if (v->size + n > v->cap) {
        Vec4Vec tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = v->cap != 0 ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x07FFFFFF)
                newcap *= 2;
            else
                newcap = 0x0FFFFFFF;
        }
        tmp.begin = (Vec4*)fn_1_236CD0(newcap * 16, 0xE);
        tmp.cap = newcap;
        Vec4* last = v->begin + v->size;
        Vec4* src = v->begin;
        while (src < pos) {
            if (tmp.begin) {
                tmp.begin[tmp.size] = *src;
            }
            src++;
            tmp.size++;
        }
        u32 left = n;
        while (left != 0) {
            if (tmp.begin) {
                tmp.begin[tmp.size] = *value;
            }
            left--;
            tmp.size++;
        }
        while (src < last) {
            if (tmp.begin) {
                tmp.begin[tmp.size] = *src;
            }
            src++;
            tmp.size++;
        }
        u32 c = v->cap;
        u32 s = v->size;
        Vec4* b = v->begin;
        v->cap = tmp.cap;
        v->size = tmp.size;
        v->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        fn_1_1DAAA8(&tmp);
        if (tmp.begin)
            fn_1_236D24(tmp.begin);
    } else {
        Vec4* end = v->begin + v->size;
        u32 after = (u32)(end - pos);
        u32 left = n;
        Vec4* val = value;
        if (left > after) {
            Vec4* dst = end;
            while (left > after) {
                *dst = *value;
                dst++;
                left--;
                v->size++;
            }
            Vec4* src = pos;
            while (src < end) {
                *dst = *src;
                src++;
                dst++;
                v->size++;
            }
        } else {
            Vec4* dst = end;
            Vec4* src = end - n;
            while (src < end) {
                *dst = *src;
                src++;
                dst++;
                v->size++;
            }
            Vec4* shiftend = pos + (after - n);
            Vec4* dst2 = end;
            if (pos + n <= val && val < end)
                val = val + n;
            while (shiftend > pos) {
                shiftend--;
                dst2--;
                *dst2 = *shiftend;
            }
        }
        Vec4* d = pos;
        while (left != 0) {
            *d = *val;
            left--;
            d++;
        }
    }
}
