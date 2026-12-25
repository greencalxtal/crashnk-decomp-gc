// REL unit .text 0x1DA8F8..0x1DAA48 (inside auto/tu_1da230): reserve capacity
// in a vector of 16-byte elements.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// vector {cap, size, begin} at self+0/+4/+8. If n <= cap nothing happens; if
// n > 0x0FFFFFFF the length-error message goes to stderr (&__files[2]) and
// abort() runs. Otherwise a temporary vector takes a fresh fn_1_236CD0(n*16,
// 0xE) block, copies the live elements into it, exchanges the three fields with
// self, runs the temporary's destructor fn_1_1DAAA8 and frees its block through
// fn_1_236D24.

typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Vec4Array {
    u32 cap;      // 0x0
    u32 size;     // 0x4
    Vec4* begin;  // 0x8
};

extern "C" {
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
void fn_1_1DAAA8(Vec4Array* v);
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
extern char __files[];
extern char lbl_1_data_281C4;
}

extern "C" void fn_1_1DA8F8(Vec4Array* self, u32 n) {
    if (n <= self->cap)
        return;
    if (n > 0x0FFFFFFF) {
        fprintf(&__files[0xa0], &lbl_1_data_281C4);
        abort();
    }
    Vec4Array tmp;
    tmp.cap = 0;
    tmp.size = 0;
    tmp.begin = 0;
    tmp.begin = (Vec4*)fn_1_236CD0(n * 16, 0xE);
    tmp.cap = n;
    Vec4* src = self->begin;
    Vec4* end = src + self->size;
    Vec4* dst = tmp.begin;
    while (src < end) {
        if (dst)
            *dst = *src;
        dst++;
        src++;
        tmp.size++;
    }
    if (&tmp != self) {
        u32 cap = self->cap;
        self->cap = tmp.cap;
        tmp.cap = cap;
        u32 size = self->size;
        self->size = tmp.size;
        tmp.size = size;
        Vec4* begin = self->begin;
        self->begin = tmp.begin;
        tmp.begin = begin;
    }
    fn_1_1DAAA8(&tmp);
    if (tmp.begin)
        fn_1_236D24(tmp.begin);
}
