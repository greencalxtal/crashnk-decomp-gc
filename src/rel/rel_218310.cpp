// main_rel unit .text 0x218310-0x218604
// Streamed GC-DSP ADPCM file: open and check the 0x60-byte header, close, and
// read with zero padding / looping. Errors go to the callback at
// lbl_1_bss_5D554 (0 = open failed, 1 = read failed).
// Names are placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

enum { DSP_HEADER_SIZE = 0x60 };

struct File {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual u32 open(const char* name, const char* mode);        // 0x58
    virtual void close();                                        // 0x5C
    virtual u32 read(void* dst, u32 size, u32 count);            // 0x60
    virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80();
    virtual void v84(); virtual void v88();
    virtual void seek(s32 offset, s32 whence);                   // 0x8C
    virtual u32 tell();                                          // 0x90
};

struct DspFile {
    u8 pad00[0x08];
    File* file;    // 0x08
    u32 dataSize;  // 0x0C
    u32 pos;       // 0x10
    // GC-DSP ADPCM header
    u32 numSamples;  // 0x14
    u32 numNibbles;  // 0x18
    u8 pad1C[DSP_HEADER_SIZE - 8];
};

extern "C" {
extern void (*lbl_1_bss_5D554)(s32 error);
extern const char lbl_1_data_30AB0[];  // "rb"
void fn_1_218480(DspFile* self);
}

static inline void reportError(s32 error) {
    if (lbl_1_bss_5D554) lbl_1_bss_5D554(error);
}

extern "C" bool fn_1_218310(DspFile* self, const char* name) {
    if (!self->file->open(name, lbl_1_data_30AB0)) {
        reportError(0);
        return false;
    }
    self->file->seek(0, 2);
    u32 fileSize = self->file->tell();
    self->file->seek(0, 0);
    if (self->file->read(&self->numSamples, 1, DSP_HEADER_SIZE) != DSP_HEADER_SIZE) {
        fn_1_218480(self);
        reportError(0);
        return false;
    }
    u32 size = (self->numNibbles + 1) / 2;
    if (size + DSP_HEADER_SIZE < fileSize) {
        fn_1_218480(self);
        reportError(0);
        return false;
    }
    self->dataSize = size;
    self->pos = 0;
    return true;
}

extern "C" void fn_1_218480(DspFile* self) {
    self->file->close();
}

// Returns the bytes written (padding included), -1 on a read error. The end of
// the data is zero-padded to `align` (a power of two), then it rewinds or stops.
extern "C" s32 fn_1_2184B0(DspFile* self, u8* dst, u32 size, u8 loop, u32 align) {
    u8* out = dst;
    u32 done = 0;
    while (done < size) {
        u32 want = size - done;
        u32 count = want;
        u32 left = self->dataSize - self->pos;
        if (left < want) count = left;
        if (count) {
            u32 got = self->file->read(out, 1, count);
            if (got != count) {
                reportError(1);
                return -1;
            }
            out += count;
            done += count;
            self->pos += count;
        }
        if (self->pos >= self->dataSize) {
            u8* p = out;
            out = (u8*)((align - 1 + (u32)out) & ~(align - 1));
            while (p < out) {
                *p++ = 0;
                done++;
            }
            if (!loop) break;
            self->pos = 0;
            self->file->seek(DSP_HEADER_SIZE, 0);
        }
    }
    return done;
}
