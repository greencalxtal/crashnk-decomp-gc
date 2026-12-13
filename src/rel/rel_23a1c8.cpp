// REL unit .text 0x23A1C8..0x23A408: vector<s32>::insert(pos,
// n, value) with the usual length_error abort, in-place
// backward shift (with the value self-reference adjustment) or
// doubling reallocation through fn_1_236CD0 and release of the
// old block through fn_1_236D24.

typedef unsigned int u32;
typedef signed long s32;

extern char __files[];
extern char lbl_1_data_34238[];

extern "C" {
void fn_1_23A1C8(void* vec, s32* pos, u32 n, s32* value);
int fprintf(void* fp, const char* fmt, ...);
void abort();
void* fn_1_236CD0(int size, int align);
void fn_1_236D24(void* p);
}

struct Vec4 {
    u32 cap;        // +0x00
    u32 size;       // +0x04
    s32* begin;     // +0x08
};

extern "C" void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value) {
    Vec4* v = (Vec4*)vec_;
    if (n == 0) {
        return;
    }
    if (n > 0x3FFFFFFF || v->size > 0x3FFFFFFF - n) {
        fprintf((void*)((char*)__files + 0xA0), lbl_1_data_34238, __files);
        abort();
    }
    if (v->size + n <= v->cap) {
        s32* end = v->begin + v->size;
        s32 tail = (s32)(end - pos);
        s32* val = value;
        s32* shiftend = pos + (tail - (s32)n);
        if (val >= shiftend && val < end) {
            val = val + n;
        }
        s32* dst = end + n;
        s32* src = end;
        while (src > pos) {
            dst--;
            src--;
            *dst = *src;
        }
        s32* d = pos;
        s32 left = (s32)n;
        while (left != 0) {
            *d = *val;
            left--;
            d++;
        }
        v->size += n;
        return;
    }
    s32* oldBegin = v->begin;
    u32 newCap = v->cap != 0 ? v->cap : 1;
    while (v->size + n > newCap) {
        if (newCap < 0x20000000) {
            newCap *= 2;
        } else {
            newCap = 0x3FFFFFFF;
        }
    }
    s32* newBegin = (s32*)fn_1_236CD0((int)(newCap * 4), 0xE);
    s32* dst = newBegin;
    s32* src = oldBegin;
    while (src < pos) {
        *dst = *src;
        dst++;
        src++;
    }
    s32* fill = dst;
    u32 left = n;
    while (left != 0) {
        *fill = *value;
        fill++;
        left--;
    }
    s32* tailEnd = oldBegin + v->size;
    while (src < tailEnd) {
        *fill = *src;
        fill++;
        src++;
    }
    v->begin = newBegin;
    v->cap = newCap;
    v->size += n;
    if (oldBegin != 0) {
        fn_1_236D24(oldBegin);
    }
}
