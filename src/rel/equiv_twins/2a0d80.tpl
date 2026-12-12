//@ group: fn_1_2A0D80
//@ reference: fn_1_2A0D80
// 136 B, 2 copies. Grow a word vector: the new capacity is twice the count
// (2 when empty), a new buffer is allocated with 4-byte alignment, the live
// elements are copied, the old buffer is freed with the old byte size, then
// the capacity and the buffer are stored back. The count is compared signed.
#include "rel/twins.h"

struct Eq2A0D80Vec {
    s32 count;     // 0x00
    u8 pad4[4];    // 0x04
    void* data;    // 0x08
};

extern "C" {
extern void* ${s1}(u32 size, u32 align);
extern void ${s2}(void* dst, void* src, u32 n);
extern void ${s3}(void* ptr, u32 n, u32 align);
}

extern "C" void ${name}(Eq2A0D80Vec* v) {
    s32 cap = 2;
    if (v->count != 0) cap = v->count * 2;
    void* p = ${s1}(cap * 4, 4);
    ${s2}(p, v->data, v->count * 4);
    ${s3}(v->data, v->count * 4, 4);
    v->count = cap;
    v->data = p;
}
