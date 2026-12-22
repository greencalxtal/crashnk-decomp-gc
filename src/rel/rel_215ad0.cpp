// REL unit .text 0x215AD0..0x21690C: DSP-ADPCM music stream (DVD -> ARAM -> AX).
//
// A stream owns one or two channels. Each channel is a DVD file with a 0x60
// byte DSPADPCM header, an AX voice and an ARAM ring buffer of `bufSize`
// bytes. fn_1_2161DC opens the files (left name, right name = last character
// + 6, "L" -> "R"), fills both halves of the ring and sets the voices up;
// fn_1_215FF8 polls the voice position and refills the half that was just
// played. Reads go through a one-block (4 KB) cache shared by all streams.
//
// Names are local placeholders except the SDK ones: only offsets, slots and
// call targets are verified from retail.

#include "dolphin/types.h"

struct AXVPB {                 // sdk/dolphin/ax.h, fields used here
    char pad0[0x1C];
    u32 sync;                  // 0x01C
    char pad20[0x118];
    struct {                   // 0x138
        char pad0[8];
        u16 srcSelect;         // 0x140
        u16 coefSelect;
        u16 mixerCtrl;         // 0x144
        u16 state;             // 0x146
        u16 type;              // 0x148
        char pad12[0x52];
        struct {               // 0x19C
            u16 currentVolume;
            s16 currentDelta;
        } ve;
        char pad68[6];
        struct {               // 0x1A6
            u16 loopFlag;
            u16 format;
            u16 loopAddressHi;
            u16 loopAddressLo;
            u16 endAddressHi;
            u16 endAddressLo;
            u16 currentAddressHi;
            u16 currentAddressLo;
        } addr;
        struct {               // 0x1B6
            u16 a[8][2];
            u16 gain;
            u16 pred_scale;
            u16 yn1;
            u16 yn2;
        } adpcm;
        char padA6[0xE];
        struct {               // 0x1EC
            u16 loop_pred_scale;
            u16 loop_yn1;
            u16 loop_yn2;
        } adpcmLoop;
    } pb;
};

struct FileInfo {              // DVDFileInfo
    char cb[0x30];
    u32 startAddr;             // 0x30
    u32 length;                // 0x34
    void* callback;            // 0x38
};

struct ArqRequest {            // ARQRequest
    u32 words[8];
};

struct AdpcmHeader {           // DSPADPCM, big-endian file header
    u32 numSamples;            // 0x00
    u32 numNibbles;            // 0x04
    u32 sampleRate;            // 0x08
    u16 loopFlag;              // 0x0C
    u16 format;                // 0x0E
    u32 sa;                    // 0x10
    u32 ea;                    // 0x14
    u32 ca;                    // 0x18
    u16 coef[16];              // 0x1C
    u16 gain;                  // 0x3C
    u16 ps;                    // 0x3E
    u16 yn1;                   // 0x40
    u16 yn2;                   // 0x42
    u16 lps;                   // 0x44
    u16 lyn1;                  // 0x46
    u16 lyn2;                  // 0x48
    u16 pad[11];               // 0x4A
};

struct Channel {
    FileInfo file;             // 0x00
    u32 offset;                // 0x3C read offset after the header
    u32 length;                // 0x40 data bytes
    u32 pos;                   // 0x44 bytes read in this pass
    AdpcmHeader hdr;           // 0x48
    AXVPB* voice;              // 0xA8
    u32 aram;                  // 0xAC
};

struct Owner {                 // reference-counted handle
    void* vt;
    u32 refs;                  // 0x04, low 23 bits
    char pad8[0x10];
    u32 flags;                 // 0x18
};

enum { LOOP = 1, OPEN = 2, PLAYING = 4 };

struct Stream {
    u32 flags;                 // 0x00
    u32 bufSize;               // 0x04
    u8* buf;                   // 0x08 half a ring in main memory
    u32 played;                // 0x0C
    u32 last;                  // 0x10
    int numChannels;           // 0x14
    Channel ch[2];             // 0x18
    Owner* owner;              // 0x178
};

struct AramHeap {
    u32 cur;
    u32 end;

    u32 alloc(u32 size) {
        u32 p = cur;
        u32 next = p + ((size + 31) & ~31);
        if (next > end) return 0;
        cur = next;
        return p;
    }
    void reset() { cur = 0x1C100; }
};

struct MemPool {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4();
    virtual void* allocAligned(u32 size, u32 align); // 0xB8
    virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8();
    virtual void vCC(); virtual void vD0(); virtual void vD4(); virtual void vD8();
    virtual void vDC(); virtual void vE0();
    virtual void free(void* p);                      // 0xE4
};

struct Core {
    char pad[0x20];
    MemPool* pool;             // 0x20
};
struct CoreRef {
    Core* p;
    Core* operator->() { return p; }
};

extern "C" {
extern CoreRef lbl_1_bss_5D550;
extern void (*lbl_1_bss_5D554)(int);      // error callback
extern volatile u8 lbl_1_bss_5D569;       // ARAM transfer done
extern u8* lbl_1_bss_5D56C;               // 4 KB block cache
extern u32 lbl_1_data_308A0;              // cached file (disc address)
extern u32 lbl_1_data_308A4;              // cached block

AXVPB* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext);
void AXFreeVoice(AXVPB* v);
int DVDOpen(const char* path, FileInfo* f);
int DVDClose(FileInfo* f);
s32 DVDReadPrio(FileInfo* f, void* addr, s32 length, s32 offset, s32 prio);
void DCFlushRange(void* p, u32 size);
void ARQPostRequest(ArqRequest* r, u32 owner, u32 type, u32 prio, u32 src, u32 dst, u32 len,
                    void (*cb)(u32));
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);

void fn_800590E4(Owner* o);
void fn_1_2159F4(u32 request);            // sets lbl_1_bss_5D569
void fn_1_2169C4(Stream* s);

void fn_1_215AD0();
void fn_1_215B1C();
u32 fn_1_215B74(Channel* c, void* out, u32 size, bool loop);
void fn_1_215C64(Channel* c, void* out, u32 size);
void fn_1_215D84(Channel* c, u32 block);
void fn_1_216860(Stream* s);
}

static inline u32 halfSize(Stream* s) { return s->bufSize >> 1; }
static inline u32 minU32(u32 a, u32 b) { return a < b ? a : b; }

static inline void uploadToAram(u32 dst, void* src, u32 size) {
    ArqRequest req;
    DCFlushRange(src, size);
    lbl_1_bss_5D569 = 0;
    ARQPostRequest(&req, 0, 0, 1, (u32)src, dst, size, fn_1_2159F4);
    while (!lbl_1_bss_5D569) {}
}

static inline void reportError() {
    if (lbl_1_bss_5D554) lbl_1_bss_5D554(0);
}

static inline void releaseOwner(Stream* s) {
    Owner* o = s->owner;
    o->refs--;
    if (!(o->refs & 0x7FFFFF)) fn_800590E4(o);
    s->owner = 0;
}

// Silence the part of the half buffer the last read did not fill.
static inline void padBuffer(Stream* s, u32 n) {
    u32 half = s->bufSize >> 1;
    if (n < half) memset(s->buf + n, 0, half - n);
}

extern "C" void fn_1_215AD0() {
    lbl_1_bss_5D56C = (u8*)lbl_1_bss_5D550->pool->allocAligned(0x1000, 0x20);
}

extern "C" void fn_1_215B1C() {
    if (lbl_1_bss_5D56C) {
        lbl_1_bss_5D550->pool->free(lbl_1_bss_5D56C);
        lbl_1_bss_5D56C = 0;
    }
}

// Read up to `size` bytes; at the end of the data pad to 8 bytes and either
// rewind (loop) or stop. Returns the bytes written, padding included.
extern "C" u32 fn_1_215B74(Channel* c, void* out, u32 size, bool loop) {
    u32 n;
    u32 total = 0;
    u8* dst = (u8*)out;
    while (total < size) {
        u32 want = size - total;
        n = want;
        u32 left = c->length - c->pos;
        if (left < want) n = left;
        if (n) {
            fn_1_215C64(c, dst, n);
            dst += n;
            total += n;
            c->pos += n;
        }
        if (c->pos >= c->length) {
            u8* p = dst;
            dst = (u8*)(((u32)dst + 7) & ~7);
            while (p < dst) {
                *p++ = 0;
                total++;
            }
            if (!loop) break;
            c->pos = 0;
            c->offset = 0;
        }
    }
    return total;
}

extern "C" void fn_1_215C64(Channel* c, void* out, u32 size) {
    u8* dst = (u8*)out;
    u32 block = c->offset >> 12;
    u32 rem = c->offset & 0xFFF;
    if (rem) {
        fn_1_215D84(c, block++);
        u32 n = minU32(0x1000 - rem, size);
        memcpy(dst, lbl_1_bss_5D56C + rem, n);
        dst += n;
        size -= n;
        c->offset += n;
    }
    int i;
    int blocks = size >> 12;
    for (i = 0; i < blocks; i++) {
        fn_1_215D84(c, block++);
        memcpy(dst, lbl_1_bss_5D56C, 0x1000);
        dst += 0x1000;
        c->offset += 0x1000;
        size -= 0x1000;
    }
    if (size) {
        fn_1_215D84(c, block);
        memcpy(dst, lbl_1_bss_5D56C, size);
        c->offset += size;
    }
}

// Load a 4 KB data block of the file into the shared cache.
extern "C" void fn_1_215D84(Channel* c, u32 block) {
    u32 file = c->file.startAddr;
    if (lbl_1_data_308A0 != file || lbl_1_data_308A4 != block) {
        lbl_1_data_308A0 = file;
        lbl_1_data_308A4 = block;
        u32 offset = block * 0x1000;
        int n = c->file.length - offset - 0x60;
        n = n > 0 ? n : 0;
        n = n < 0x1000 ? n : 0x1000;
        DVDReadPrio(&c->file, lbl_1_bss_5D56C, (n + 31) & ~31, offset + 0x60, 2);
    }
}

extern "C" void fn_1_215E24(Stream* s, bool loop, bool stereo) {
    s->flags = 0;
    s->flags = (s->flags & ~LOOP) | loop;
    s->numChannels = stereo ? 2 : 1;
}

extern "C" bool fn_1_215E58(Stream* s, void* unused, AramHeap* aram) {
    s->bufSize = 0x8000;
    for (int i = 0; i < s->numChannels; i++) {
        Channel* c = &s->ch[i];
        c->voice = AXAcquireVoice(0x1F, 0, 0);
        c->aram = aram->alloc(s->bufSize);
    }
    s->buf = (u8*)lbl_1_bss_5D550->pool->allocAligned(s->bufSize >> 1, 0x20);
    return true;
}

extern "C" void fn_1_215F38(Stream* s, void* unused, AramHeap* aram) {
    if (s->buf) {
        lbl_1_bss_5D550->pool->free(s->buf);
        s->buf = 0;
    }
    for (int i = 0; i < s->numChannels; i++) {
        Channel* c = &s->ch[i];
        AXFreeVoice(c->voice);
        c->voice = 0;
        if (c->aram) {
            aram->reset();
            c->aram = 0;
        }
    }
}

extern "C" void fn_1_215FF8(Stream* s) {
    if (!(s->flags & OPEN) || !(s->flags & PLAYING)) return;

    AXVPB* v = s->ch[0].voice;
    u32 pos = (v->pb.addr.currentAddressHi << 16) | v->pb.addr.currentAddressLo;
    u32 cur = (pos >> 1) - s->ch[0].aram;
    s->played += (s->bufSize + (cur - s->last)) % s->bufSize;
    if (!(s->flags & LOOP) && s->played >= s->ch[0].pos) {
        fn_1_2169C4(s);
        fn_1_216860(s);
        return;
    }

    int half = s->last / halfSize(s);
    int now = cur / halfSize(s);
    s->last = cur;
    if (now == half) return;
    for (int i = 0; i < s->numChannels; i++) {
        Channel* c = &s->ch[i];
        padBuffer(s, fn_1_215B74(c, s->buf, halfSize(s), (s->flags & LOOP) != 0));
        uploadToAram(c->aram + half * halfSize(s), s->buf, halfSize(s));
        if (half == 0) {
            int level = OSDisableInterrupts();
            AXVPB* voice = c->voice;
            voice->sync |= 0x100000;
            voice->pb.adpcmLoop.loop_pred_scale = s->buf[0];
            voice->pb.adpcmLoop.loop_yn1 = 0;
            voice->pb.adpcmLoop.loop_yn2 = 0;
            OSRestoreInterrupts(level);
        }
    }
}

static inline bool openChannel(Channel* c, const char* path) {
    if (!DVDOpen(path, &c->file)) {
        reportError();
        return false;
    }
    u32 length = c->file.length;
    lbl_1_data_308A0 = c->file.startAddr;
    lbl_1_data_308A4 = 0xFFFFFFFF;
    DVDReadPrio(&c->file, lbl_1_bss_5D56C, 0x60, 0, 2);
    c->hdr = *(AdpcmHeader*)lbl_1_bss_5D56C;
    // The file must not be longer than its header says.
    if (((c->hdr.numNibbles + 1) >> 1) + 0x60 < length) {
        DVDClose(&c->file);
        reportError();
        return false;
    }
    c->offset = 0;
    c->length = (c->hdr.numNibbles + 1) >> 1;
    c->pos = 0;
    return true;
}

static inline void abortOpen(Stream* s) {
    s->owner->flags &= ~1;
    releaseOwner(s);
    reportError();
}

extern "C" bool fn_1_2161DC(Stream* s, const char* name, Owner* owner) {
    int i;
    char right[0x400];
    s->owner = owner;
    for (i = 0; i < s->numChannels; i++) {
        Channel* c = &s->ch[i];
        const char* path = name;
        if (i == 1) {
            u32 len = strlen(name);
            memcpy(right, name, len + 1);
            right[len - 1] += 6;
            path = right;
        }
        if (!openChannel(c, path)) {
            while (i-- > 0) DVDClose(&s->ch[i].file);
            abortOpen(s);
            return false;
        }
        if (c->hdr.format != 0 || c->hdr.sampleRate != 32000) {
            i++;
            while (i-- > 0) DVDClose(&s->ch[i].file);
            abortOpen(s);
            return false;
        }
        padBuffer(s, fn_1_215B74(c, s->buf, halfSize(s), (s->flags & LOOP) != 0));
        uploadToAram(c->aram, s->buf, halfSize(s));
        padBuffer(s, fn_1_215B74(c, s->buf, halfSize(s), (s->flags & LOOP) != 0));
        uploadToAram(c->aram + halfSize(s), s->buf, halfSize(s));
    }

    int level = OSDisableInterrupts();
    for (int i = 0; i < s->numChannels; i++) {
        Channel* c = &s->ch[i];
        AXVPB* v = c->voice;
        v->sync |= 0x2120F;
        v->pb.srcSelect = 2;
        v->pb.state = 0;
        v->pb.type = 1;
        if (s->numChannels == 1)
            v->pb.mixerCtrl = 3;
        else
            v->pb.mixerCtrl = i == 0 ? 1 : 2;

        // ARAM addresses are in nibbles; +2 skips the frame header.
        v->pb.addr.loopFlag = 1;
        v->pb.addr.format = 0;
        u32 addr = c->aram * 2 + 2;
        v->pb.addr.loopAddressHi = addr >> 16;
        v->pb.addr.loopAddressLo = addr;
        addr = (c->aram + s->bufSize) * 2 - 1;
        v->pb.addr.endAddressHi = addr >> 16;
        v->pb.addr.endAddressLo = addr;
        addr = c->aram * 2 + 2;
        v->pb.addr.currentAddressHi = addr >> 16;
        v->pb.addr.currentAddressLo = addr;

        v->pb.adpcm.a[0][0] = c->hdr.coef[0];
        v->pb.adpcm.a[0][1] = c->hdr.coef[1];
        v->pb.adpcm.a[1][0] = c->hdr.coef[2];
        v->pb.adpcm.a[1][1] = c->hdr.coef[3];
        v->pb.adpcm.a[2][0] = c->hdr.coef[4];
        v->pb.adpcm.a[2][1] = c->hdr.coef[5];
        v->pb.adpcm.a[3][0] = c->hdr.coef[6];
        v->pb.adpcm.a[3][1] = c->hdr.coef[7];
        v->pb.adpcm.a[4][0] = c->hdr.coef[8];
        v->pb.adpcm.a[4][1] = c->hdr.coef[9];
        v->pb.adpcm.a[5][0] = c->hdr.coef[10];
        v->pb.adpcm.a[5][1] = c->hdr.coef[11];
        v->pb.adpcm.a[6][0] = c->hdr.coef[12];
        v->pb.adpcm.a[6][1] = c->hdr.coef[13];
        v->pb.adpcm.a[7][0] = c->hdr.coef[14];
        v->pb.adpcm.a[7][1] = c->hdr.coef[15];
        v->pb.adpcm.gain = c->hdr.gain;
        v->pb.adpcm.pred_scale = c->hdr.ps;
        v->pb.adpcm.yn1 = c->hdr.yn1;
        v->pb.adpcm.yn2 = c->hdr.yn2;
        v->pb.ve.currentVolume = 0x8000;
        v->pb.ve.currentDelta = 0;
    }
    OSRestoreInterrupts(level);

    s->played = 0;
    s->last = 0;
    s->flags = (s->flags & ~OPEN) | OPEN;
    s->owner->flags = (s->owner->flags & ~2) | 2;
    s->owner->flags &= ~1;
    return true;
}

extern "C" void fn_1_216860(Stream* s) {
    if (s->flags & OPEN) {
        for (int i = 0; i < s->numChannels; i++) DVDClose(&s->ch[i].file);
        s->flags &= ~OPEN;
        s->owner->flags &= ~2;
        releaseOwner(s);
    }
}
