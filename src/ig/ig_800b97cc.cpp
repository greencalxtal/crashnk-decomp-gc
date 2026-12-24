// Engine unit .text 0x800B97CC..0x800B98C0: igClut set (format, entry count,
// optional data). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Clut {
    void* vtable;
    igU32 refCount;
    igS32 fmt;        /* +0x08 */
    igU32 numEntries; /* +0x0C */
    igS32 stride;     /* +0x10 */
    void* data;       /* +0x14 */
    igS32 size;       /* +0x18 */
    igU8 dirty;       /* +0x1C */
    igU8 alphaScaled; /* +0x1D */
};

extern "C" {
void fn_8005A814(void* self, void* block);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_800B9C50(Clut* self, igU32 numEntries);
igS32 fn_800B99A4(igS32 fmt, igS32 numEntries, igS32* size, igS32* stride);
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
}

extern "C" igU8 fn_800B97CC(Clut* self, igS32 fmt, igU32 numEntries, void* data) {
    if (data != 0 && self->data == data && fmt == self->fmt && fmt != -1) {
        fn_800B9C50(self, numEntries);
        return 1;
    }
    if (self->data != 0)
        fn_8005A814(self, self->data);
    self->fmt = fmt;
    self->numEntries = numEntries;
    igS32 size;
    igS32 stride;
    fn_800B99A4(fmt, numEntries, &size, &stride);
    self->size = size;
    self->stride = stride;
    self->data = fn_8005A688(self, self->size, 0x80);
    if (data != 0)
        memcpy(self->data, data, self->size);
    else
        memset(self->data, 0, self->size);
    return 1;
}
