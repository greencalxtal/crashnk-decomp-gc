// REL unit .text 0x274530..0x274680.
//
// fn_1_274530 erases the range [first, last) from an array of 8-byte elements
// (count at +4, data pointer at +8): the tail is copied down to first, the
// count drops by the range length and first is returned. The retail
// destructor-walk loop over the vacated tail has no observable effect (the
// element type is trivial) and is not reproduced.

typedef unsigned int u32;
typedef int s32;

struct Elem8 {
    u32 w0;  // 0x00
    u32 w4;  // 0x04
};

struct Arr8 {
    u32 f00;      // 0x00
    s32 count;    // 0x04
    Elem8* data;  // 0x08
};

extern "C" void* fn_1_274530(Arr8* self, Elem8* first, Elem8* last) {
    if (first == last) {
        return first;
    }
    Elem8* end = self->data + self->count;
    s32 tail = end - last;  // elements after last
    s32 erased = last - first;
    if (tail > 0) {
        Elem8* dst = first;
        for (s32 i = 0; i < tail; i++) {
            *dst++ = *last++;
        }
    }
    self->count -= erased;
    return first;
}
