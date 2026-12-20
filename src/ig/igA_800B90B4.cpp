// Engine unit .text 0x800B90B4..0x800B92A8: the scratch vertex-buffer ring of
// the skinned attribute path. fn_800B90B4 (336 bytes) resizes the ring to
// newCount slots of vertCount*stride*12 bytes each: it frees the old buffers
// and the slot array through the manager's vtable, allocates the new ones
// through slot +0xB4 and reallocates the slot array with fn_8005A728 (slot
// +0xC4). fn_800B9204 (164 bytes) hands out a slot: the first one whose GPU
// token is not newer than the current frame value (fn_800E5CA8), else the one
// with the smallest token, after waiting on that token with fn_800E5C0C.
// Every call's arguments were traced in the retail registers:
//   fn_80007708 / fn_80007754: register save/restore (r23..r31)
//   fn_8005A8B4(self) -> manager; manager vtable +0xB4(manager, bytes) -> buf
//   manager vtable +0xE4(manager, buf) frees a buffer or the slot array
//   fn_8005A728(self, slots, count*8) -> new slot array (manager +0xC4)
//   fn_800E5CA8(self) -> frame value (signed), fn_800E5C0C(token) waits
// Status: fn_800B9204 matches byte-for-byte. fn_800B90B4 is EQUIVALENT, not
// matching (docs/EQUIVALENT.md): same calls, slot offsets and stores; the one
// difference is that GC/2.7 copies the loop counter's zero into the token
// register instead of materialising a fresh `li`.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

struct Slot {
    void* buf;       // +0x00: vertex buffer from the manager
    s32 token;       // +0x04: frame token the buffer was last used under
};

struct Self {
    void** vtable;   // +0x00
    u8 _04[0x460 - 0x04];
    s32 count;       // +0x460: slot count
    Slot* slots;     // +0x464: slot array
    u32 bytes;       // +0x468: buffer size of one slot (vertCount*stride*12)
};

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_8005A728(void* self, void* slots, s32 bytes);
s32 fn_800E5CA8(void* self);
void fn_800E5C0C(s32 token);
}

extern "C" void fn_800B90B4(Self* self, u32 newCount, u32 vertCount, s32 stride) {
    Slot* slots = self->slots;
    s32 i;

    // Free the old buffers; each waits on its own frame token first.
    if (self->count != 0) {
        for (i = 0; i < self->count; i++) {
            fn_800E5C0C(slots[i].token);
            {
                void* mgr = fn_8005A8B4(self);
                ((igObjectVt*)mgr)->v0x0E4(slots[i].buf);
            }
            slots[i].buf = 0;
        }
    }

    if (newCount != (u32)self->count) {
        if (newCount == 0) {
            {
                void* mgr = fn_8005A8B4(self);
                ((igObjectVt*)mgr)->v0x0E4(slots);
            }
            self->count = newCount;
            self->slots = 0;
        } else {
            slots = (Slot*)fn_8005A728(self, slots, newCount * 8);
            self->count = newCount;
            self->slots = slots;
        }
    }

    self->bytes = vertCount * stride * 12;

    for (i = 0; i < self->count; i++) {
        {
            void* mgr = fn_8005A8B4(self);
            slots[i].buf = ((igObjectVt*)mgr)->v0x0B4((void*)self->bytes);
        }
        slots[i].token = 0;
    }
}

extern "C" Slot* fn_800B9204(Self* self) {
    s32 key = fn_800E5CA8(self);
    s32 count = self->count;
    Slot* slots = self->slots;
    s32 i;
    s32 best = 0;

    for (i = 0; i < count; i++) {
        if (slots[i].token <= key) {
            return &slots[i];
        }
        if (slots[i].token < slots[best].token) {
            best = i;
        }
    }

    fn_800E5C0C(slots[best].token);
    return &slots[best];
}
