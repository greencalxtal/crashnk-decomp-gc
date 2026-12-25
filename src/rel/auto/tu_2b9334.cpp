// main_rel unit .text 0x2B9334-0x2B94D4
// Bit vector (vector<bool> style) insert of n copies of a bit before pos.
typedef unsigned char u8;
typedef unsigned int u32;

struct BitVec {
    u32 cap;    // 0x0, in bits
    u32 size;   // 0x4, in bits
    u32 *data;  // 0x8
};

struct BitIter {
    BitVec *vec;
    u32 off;
};

extern "C" {
u32 fn_1_2B94D4(BitVec *v);  // max_size
void fn_1_2B94DC(BitVec *b, u32 start, u32 count, u8 value);
void fn_1_2B976C(BitVec *b, u32 *src, u32 start, u32 end, u32 dst);
void fn_1_2B9840(BitVec *v, BitIter pos, u32 n);
void *fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void *p);
int fprintf(void *stream, const char *fmt, ...);
void abort(void);
extern char __files[];
extern char lbl_1_rodata_1C448[];

void fn_1_2B9334(BitVec *v, BitIter *pos, u32 n, const u8 *value) {
    if (n != 0) {
        u32 max = fn_1_2B94D4(v);
        if (n > max || v->size > max - n) {
            fprintf(&__files[0xa0], lbl_1_rodata_1C448);
            abort();
        }
        u32 newSize = v->size + n;
        if (newSize <= v->cap) {
            if (v->size - pos->off != 0) {
                fn_1_2B9840(v, *pos, n);
            }
            fn_1_2B94DC(v, pos->off, n, *value);
            v->size += n;
        } else {
            u32 *old = v->data;
            u32 off = pos->off;
            u32 cap = v->cap;
            if (cap == 0) {
                cap = 32;
            }
            while (newSize > cap) {
                if (cap < max >> 1) {
                    cap <<= 1;
                } else {
                    cap = max;
                }
            }
            v->data = (u32 *)fn_1_236CD0((((cap - 1) >> 5) + 1) * 4, 0xe);
            if (off != 0) {
                fn_1_2B976C(v, old, 0, off, 0);
            }
            fn_1_2B94DC(v, off, n, *value);
            if (off < v->size) {
                fn_1_2B976C(v, old, off, v->size, off + n);
            }
            if (old != 0) {
                fn_1_236D24(old);
            }
            v->size = newSize;
            v->cap = cap;
        }
    }
}
}
