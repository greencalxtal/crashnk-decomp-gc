// REL unit .text 0x23A1C8..0x23A420 (Havok: serialisation).
//
// fn_1_23A1C8 inserts n 4-byte elements at pos into a growable array
// {capacity, size, data} at self+0/+4/+8. It aborts on overflow
// (0x3FFFFFFF maximum), reallocates when size+n exceeds the capacity
// (capacity doubles from the old one or 1, capped at 0x3FFFFFFF, block from
// fn_1_236CD0(n*4, 0xE), old block released with fn_1_236D24), else moves the
// tail up, shifts the elements after pos backwards and fills n copies of the
// value (re-pointed when it lies inside the moved range).
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_23a1c8.s); names are local placeholders.

typedef unsigned int u32;

struct Arr23A1C8 {
    u32 cap;   // 0x00
    u32 size;  // 0x04
    u32* data; // 0x08
};

extern "C" {
extern char __files[];
extern char lbl_1_data_34238;

int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
}

extern "C" void fn_1_23A1C8(Arr23A1C8* v, u32* pos, u32 n, u32* src) {
    if (n == 0)
        return;
    if (n > 0x3FFFFFFF || v->size > 0x3FFFFFFF - n) {
        fprintf(&__files[0xa0], &lbl_1_data_34238);
        abort();
    }
    u32 newsize = v->size + n;
    if (newsize <= v->cap) {
        u32* end = v->data + v->size;
        u32 after = (u32)(end - pos);
        u32* val = src;
        if (pos <= src && src < end)
            val = src + n;
        if (after != 0) {
            u32* dst = end + n;
            u32* s = end;
            u32 count = after;
            while (count-- != 0)
                *--dst = *--s;
        }
        u32* d = pos;
        u32 left = n;
        while (left-- != 0)
            *d++ = *val++;
        v->size += n;
    } else {
        u32* old = v->data;
        u32 index = (u32)(pos - old);
        u32 newcap = v->cap != 0 ? v->cap : 1;
        while (newsize > newcap) {
            if (newcap < 0x1FFFFFFF)
                newcap *= 2;
            else
                newcap = 0x3FFFFFFF;
        }
        v->data = (u32*)fn_1_236CD0(newcap * 4, 0xE);
        u32* dst = v->data + index;
        for (u32 i = 0; i < n; i++)
            dst[i] = src[i];
        if (old != 0) {
            u32* s = old;
            u32* d = v->data;
            u32* mid = old + index;
            while (s < mid)
                *d++ = *s++;
            s = mid;
            d = v->data + index + n;
            u32* e = old + v->size;
            while (s < e)
                *d++ = *s++;
            fn_1_236D24(old);
        }
        v->size = newsize;
        v->cap = newcap;
    }
}
