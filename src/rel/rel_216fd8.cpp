// REL unit .text 0x216FD8..0x21736C: sound voice callbacks and loading of a
// sound's DSP-ADPCM file into ARAM. Names are local placeholders.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

struct AXVPB {
    u8 pad00[0x14];
    u32 userContext;    // 0x14
};

struct RefObject {
    void* vt;           // 0x00
    u32 refs;           // 0x04, low 23 bits
};

extern "C" void fn_800590E4(void* p);

static inline void release(RefObject* o) {
    if (o) {
        o->refs--;
        if (!(o->refs & 0x7FFFFF)) fn_800590E4(o);
    }
}

struct Info : RefObject {
    u32 aramAddr;       // 0x08
    u32 size;           // 0x0C
};

struct DspFile : RefObject {
    void* file;         // 0x08
    u32 dataSize;       // 0x0C
    u32 pos;            // 0x10
    u8 header[0x60];    // 0x14
};

struct DspFileRef {
    DspFile* p;
    DspFileRef(DspFile* f) : p(f) {}
    ~DspFileRef() { release(p); }
};

struct Sound {
    u8 pad00[0x18];
    u32 flags;          // 0x18
    u8 pad1C[0x30];
    void* voice;        // 0x4C
    u32 samples;        // 0x50
    Info* info;         // 0x54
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
    virtual void* allocAligned(u32 size, u32 align);  // 0xB8
    virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8();
    virtual void vCC(); virtual void vD0(); virtual void vD4(); virtual void vD8();
    virtual void vDC(); virtual void vE0();
    virtual void free(void* p);                       // 0xE4
};

struct AramHeap {
    u32 cur;
    u32 end;
};

struct Audio {
    u8 pad00[0x20];
    MemPool* pool;      // 0x20
    u8 pad24[8];
    AramHeap heap;      // 0x2C
};

extern "C" {
extern Audio* lbl_1_bss_5D550;
void* memset(void* dst, int value, unsigned long size);
void MIXReleaseChannel(void* voice);
void fn_80058A40(void* self, void* other);
void* fn_8005A8B4(void* self);
DspFile* fn_1_2118C8(void* pool);
Info* fn_1_211F24(void* pool);
bool fn_1_218310(DspFile* self, const char* name);
void fn_1_218480(DspFile* self);
s32 fn_1_2184B0(DspFile* self, void* dst, u32 size, u8 loop, u32 align);
// The fifth argument is passed by retail and ignored by the callee.
bool fn_1_217E6C(Info* self, u32 size, const void* header, u8 loop, const char* name);
void fn_1_215A44(AramHeap* heap, u32 dst, void* src, u32 size);
}

// AX voice drop callback.
extern "C" void fn_1_216FD8(AXVPB* v) {
    Sound* self = (Sound*)v->userContext;
    if (self->voice) {
        MIXReleaseChannel(self->voice);
        self->voice = 0;
    }
    self->flags = (self->flags & ~0x10) | 0x10;
}

extern "C" void fn_1_217028(Sound* self, Sound* other) {
    fn_80058A40(self, other);
    self->samples = other->info->aramAddr * 2 + 2;
}

extern "C" u32 fn_1_217074(Sound* self) {
    if (self->info) return self->info->size;
    return 0;
}

extern "C" bool fn_1_217090(Sound* self, const char* name) {
    DspFileRef file(fn_1_2118C8(fn_8005A8B4(self)));
    if (!fn_1_218310(file.p, name)) return false;

    Audio* audio = lbl_1_bss_5D550;
    u32 size = file.p->dataSize;
    u32 rounded = (size + 31) & ~31;
    u8* buf = (u8*)audio->pool->allocAligned(0x4000, 0x20);

    void* pool = fn_8005A8B4(self);
    release(self->info);
    self->info = fn_1_211F24(pool);

    if (!fn_1_217E6C(self->info, size, file.p->header, (self->flags >> 1) & 1, name)) {
        release(self->info);
        self->info = 0;
        audio->pool->free(buf);
        fn_1_218480(file.p);
        return false;
    }

    self->samples = self->info->aramAddr * 2 + 2;
    u32 dst = self->info->aramAddr;
    while (size >= 0x4000) {
        if (fn_1_2184B0(file.p, buf, 0x4000, 0, 1) != 0x4000) memset(buf, 0, 0x4000);
        fn_1_215A44(&lbl_1_bss_5D550->heap, dst, buf, 0x4000);
        dst += 0x4000;
        size -= 0x4000;
    }
    if (size) {
        if (size != fn_1_2184B0(file.p, buf, size, 0, 1)) memset(buf, 0, 0x4000);
        memset(buf + size, 0, 0x4000 - size);
        // Retail bug: the tail transfer uses the rounded size of the whole file.
        fn_1_215A44(&lbl_1_bss_5D550->heap, dst, buf, rounded);
    }

    fn_1_218480(file.p);
    audio->pool->free(buf);
    return true;
}
