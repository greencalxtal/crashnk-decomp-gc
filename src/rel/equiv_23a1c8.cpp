// REL unit .text 0x23A1C8..0x23A420 (Havok physics): insert n words at pos in
// a word vector, with reallocation. This is the hkArray-style grow/insert:
//
//   struct Vec { u32 capacity; u32 count; u32* data; };  // +0, +4, +8
//
// If the new count fits the capacity it moves [pos, end) n words right (a
// backward word copy) and copies n words from the source into pos; otherwise
// it grows the capacity (doubling, capped at 0x1FFFFFFF, starting from 1),
// allocates through fn_1_236CD0(bytes, 0xE), copies the prefix, the inserted
// words and the suffix into the new block and frees the old one through
// fn_1_236D24. The source pointer is bumped by n when it lies inside the
// region that the backward move relocates ([pos+n, end)).
//
// The size guard is an assert: it prints through the stream at __files+0xA0
// with the format at lbl_1_data_34238 and aborts. Offsets, constants and call
// arguments read from build/GCNE7D/main_rel/asm/auto/tu_23a1c8.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

struct Vec {
    u32 capacity;  // 0x0
    u32 count;     // 0x4
    u32* data;     // 0x8
};

extern "C" u8 __files[];
extern "C" u8 lbl_1_data_34238[];
extern "C" int fprintf(void* stream, const char* format, ...);
extern "C" void abort(void);
extern "C" void* fn_1_236CD0(u32 size, s32 tag);
extern "C" void fn_1_236D24(void* p);

extern "C" void fn_1_23A1C8(Vec* self, u32* pos, u32 n, u32* items) {
    if (n == 0)
        return;
    if (n > 0x3FFFFFFF || self->count > 0x3FFFFFFF - n) {
        fprintf((void*)(__files + 0xA0), (const char*)lbl_1_data_34238);
        abort();
    }
    u32* oldEnd = self->data + self->count;
    u32 newCount = self->count + n;
    if (newCount <= self->capacity) {
        u32* src = items;
        u32 moved = (u32)(oldEnd - pos);
        if (pos + n <= items && items < oldEnd)
            src = items + n;
        u32* d = oldEnd + n;
        u32* s = oldEnd;
        while (moved--) {
            *--d = *--s;
        }
        u32 i = n;
        u32* q = pos;
        while (i--) {
            *q++ = *src++;
        }
        self->count += n;
    } else {
        u32* oldData = self->data;
        u32 index = (u32)(pos - oldData);
        u32 capacity = self->capacity == 0 ? 1 : self->capacity;
        while (newCount > capacity) {
            if (capacity < 0x1FFFFFFF)
                capacity *= 2;
            else
                capacity = 0x3FFFFFFF;
        }
        u32* newData = (u32*)fn_1_236CD0(capacity * 4, 0xE);
        self->data = newData;
        u32 i = n;
        u32* q = newData + index;
        u32* s = items;
        while (i--) {
            *q++ = *s++;
        }
        if (oldData != 0) {
            u32 j = index;
            u32* d = newData;
            u32* p = oldData;
            while (j--) {
                *d++ = *p++;
            }
            u32 k = self->count - index;
            d = newData + index + n;
            p = oldData + index;
            while (k--) {
                *d++ = *p++;
            }
            fn_1_236D24(oldData);
        }
        self->count = newCount;
        self->capacity = capacity;
    }
}
