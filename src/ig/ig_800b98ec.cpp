// Engine unit .text 0x800B98EC..0x800B9EF0: igClut alpha scaling, entry
// layout, copy, free, resize and .act palette loading.
// Flags: cflags_engine in configure.py (GC/2.7).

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

#pragma auto_inline off

class File : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual igU32 open(const char* name, const char* mode); /* +0x58 */
    virtual void close();                                   /* +0x5C */
    virtual void read(void* dst, igS32 size, igS32 count);  /* +0x60 */
};

extern "C" {
void fn_8005A814(void* self, void* block);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void* fn_8005A778(void* self, void* block, igU32 size, igU32 align);
File* fn_80039850(void* pool);
char* fn_800CCFB4(const char* name);
extern char lbl_80208E98[]; /* ".act" */
extern char lbl_80208EA0[]; /* ".ACT" */
extern char lbl_80208EA8[]; /* "rb" */
int strcmp(const char* a, const char* b);
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
igU8 fn_800B9D3C(Clut* self, const char* name);
}

extern "C" igU8 fn_800B98EC(Clut* self) {
    igU8 done = 0;
    if (self->fmt == 7) {
        igU32 i = 0;
        igU8* p = (igU8*)self->data;
        for (; i < self->numEntries; i++, p += 4) {
            igU8 alpha = p[3];
            p[3] = (alpha & 0x80) ? ~(alpha & 0xFF) << 1 : alpha << 1;
        }
        done = 1;
    } else if (self->fmt != 5) {
        return 0;
    }
    return done;
}

extern "C" igU8 fn_800B995C(Clut* self) {
    if (self->alphaScaled) {
        igU8 done = fn_800B98EC(self);
        self->alphaScaled = 0;
        return done;
    }
    return 1;
}

extern "C" igS32 fn_800B99A4(igS32 fmt, igS32 numEntries, igS32* size, igS32* stride) {
    switch (fmt) {
    case 0: *stride = 1; break;
    case 1: *stride = 1; break;
    case 2: *stride = 1; break;
    case 3: *stride = 2; break;
    case 4: *stride = 1; break;
    case 5: *stride = 3; break;
    case 6: *stride = 1; break;
    case 7: *stride = 4; break;
    case 8: *stride = 2; break;
    case 0x10000: *stride = 1; break;
    case 0x10001: *stride = 1; break;
    default:
        *stride = *size = -2;
        return *size;
    }
    *size = numEntries * *stride;
    return *size;
}

extern "C" void fn_800B9AB8(Clut* self, Clut* other, igU8 copyData) {
    if (self == other)
        return;
    if (self->data != 0) {
        fn_8005A814(self, self->data);
        self->data = 0;
    }
    self->fmt = other->fmt;
    self->numEntries = other->numEntries;
    self->stride = other->stride;
    self->size = other->size;
    self->alphaScaled = other->alphaScaled;
    if (copyData) {
        self->data = fn_8005A688(self, self->size, 0x80);
        memcpy(self->data, other->data, self->size);
    }
}

extern "C" igU8 fn_800B9BAC(Clut* self);

extern "C" igU8 fn_800B9B64(Clut* self) {
    if (!self->alphaScaled) {
        igU8 done = fn_800B9BAC(self);
        self->alphaScaled = 1;
        return done;
    }
    return 1;
}

extern "C" igU8 fn_800B9BAC(Clut* self) {
    igU8 done = 0;
    if (self->fmt == 7) {
        igU32 i = 0;
        igU8* p = (igU8*)self->data;
        for (; i < self->numEntries; i++, p += 4) {
            p[3] = (p[3] >> 1) + (p[3] & 1);
        }
        done = 1;
    } else if (self->fmt != 5) {
        return 0;
    }
    return done;
}

extern "C" void fn_800B9C10(Clut* self) {
    if (self->data != 0) {
        fn_8005A814(self, self->data);
        self->data = 0;
    }
}

extern "C" void fn_800B9C50(Clut* self, igU32 numEntries) {
    if (numEntries != self->numEntries) {
        self->data = fn_8005A778(self, self->data, numEntries * self->stride, 0x80);
        self->numEntries = numEntries;
        self->size = numEntries * self->stride;
    }
}

extern "C" igU8 fn_800B9CB8(Clut* self, const char* name) {
    char* ext = fn_800CCFB4(name);
    if (ext != 0 && (strcmp(ext, lbl_80208E98) == 0 || strcmp(ext, lbl_80208EA0) == 0))
        return fn_800B9D3C(self, name);
    return 0;
}

extern "C" igU8 fn_800B9D3C(Clut* self, const char* name) {
    igRef<File> file(fn_80039850(0));
    file._p->release(); /* the creation reference */
    if (self->data != 0)
        fn_8005A814(self, self->data);
    self->data = 0;
    if (!file._p->open(name, lbl_80208EA8))
        return 0;
    self->data = fn_8005A688(self, 0x400, 0x80);
    igU32 i;
    igU8* p = (igU8*)self->data;
    for (i = 0; i < 0x100; i++, p += 4) {
        file._p->read(p, 1, 3);
        p[3] = 0xFF;
    }
    if (i < 0x100)
        memset(p, 0, (0x100 - i) * 4);
    self->size = 0x400;
    self->stride = 4;
    self->numEntries = 0x100;
    self->fmt = 7;
    file._p->close();
    return 1;
}
