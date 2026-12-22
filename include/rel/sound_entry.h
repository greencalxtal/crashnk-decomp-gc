// Shared declarations of the sound bank entry (game audio, .text
// 0x106540..0x106E88): one row of the sound table with up to 12 voices. Names
// are local; offsets, calls and arguments were read from the retail
// disassembly.
#ifndef SOUND_ENTRY_H
#define SOUND_ENTRY_H

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef unsigned long size_t;

struct Source {
    void* vt;       // 0x00
    s32 refcount;   // 0x04
    u8 pad08[0x10];
    u32 flags;      // 0x18, bit 0: positional (3D) source
};

extern "C" void fn_800590E4(void* object);

static inline void release(Source* o) {
    if (o != 0) {
        o->refcount--;
        if ((o->refcount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// Owning handle.
struct Ref {
    Source* p;
    Ref() : p(0) {}
    ~Ref() { release(p); }
    Ref& operator=(Source* n) {
        if (n != 0) {
            n->refcount++;
        }
        release(p);
        p = n;
        return *this;
    }
    Ref& operator=(const Ref& o) { return *this = o.p; }
};

// Returns a new handle on a copy of the source (hidden return pointer in r3).
extern "C" Ref fn_1_213E90(Source* source);

struct Heap {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void* alloc(u32 size); // +0x1C
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void free(void* ptr); // +0x2C
};

inline void* operator new(size_t, void* where) { return where; }

struct Voice {
    Heap* heap; // 0x00
    Ref source; // 0x04
    u32 flags;  // 0x08, 2: started, 4: looping

    Voice(Heap* h) : heap(h), flags(0) {}
    Voice(const Voice& o) : heap(o.heap), flags(0) {
        source = 0;
        if (o.source.p != 0) {
            source = fn_1_213E90(o.source.p);
        }
        flags = 0;
    }
};

struct SoundEntry {
    Heap* heap;        // 0x00
    Voice* voices[12]; // 0x04
    char name[0x20];   // 0x34
    u32 mode : 31;     // 0x54
    u32 fixedPan : 1;
    f32 volBase;       // 0x58
    f32 volRange;      // 0x5C
    f32 pitchBase;     // 0x60
    f32 pitchRange;    // 0x64
    f32 minDist;       // 0x68
    f32 maxDist;       // 0x6C
    f32 params[3];     // 0x70
    f32 surroundScale; // 0x7C
};

struct AudioManager {
    u8 pad00[0x2F9];
    u8 surround;
};

struct Settings {
    u8 pad00[0xA70];
    s32 unkA70;
};

extern AudioManager* lbl_1_bss_43CDC;
extern Settings* lbl_1_bss_730;

extern "C" {
struct SoundStrings {
    u8 pad00[0xBC];
    char type1[8];     // 0xBC
    char type2[8];     // 0xC4
    char type3[8];     // 0xCC
    char prefix[8];    // 0xD4
    char name1[0x10];  // 0xDC
    char name2[0x10];  // 0xEC
};
extern SoundStrings lbl_1_data_15D50;
extern char lbl_1_data_5120[][0x20];
extern const f32 lbl_1_rodata_15E68; // 0.0f
extern const f32 lbl_1_rodata_15E6C; // 1.0f
extern f32 lbl_80239B10[3];

int strcmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, size_t n);
size_t strlen(const char* s);

void fn_80006E00(void* ptr); // operator delete
void fn_1_1038D8(const char* text, f32* pair);
s32 fn_1_179780(void* table, s32 row, s32 column);
f32 fn_1_1798B0(void* table, s32 row, s32 column);
void fn_1_179B38(void* table, s32 row, s32 column, char* out, s32 size);
void fn_1_10829C(Voice* voice, void* table, s32 row, s32 column, u8 surround, bool stream, s32 column3d,
                 s32 columnA, s32 columnB, s32 columnC);
void fn_1_108590(Voice* voice);
void fn_1_213C98(Source* source, f32 pitch);
void fn_1_213CB0(Source* source, f32 pan);
void fn_1_213D14(Source* source, f32* pos);
void fn_1_213D40(Source* source, f32* velocity);
void fn_1_213D6C(Source* source, f32 distance);
void fn_1_213D84(Source* source, f32 distance);
void fn_1_214A54(Source* source, f32 volume);

SoundEntry* fn_1_106540(SoundEntry* self, Heap* heap, void* table, s32 row, u8 is3d, u8 checkName);
SoundEntry* fn_1_106A44(SoundEntry* self, s16 flag);
s32 fn_1_106B00(SoundEntry* self, f32* pos, f32* velocity, u8 looping, f32 t, f32 volume);
void fn_1_106C6C(SoundEntry* self, s32 index, f32* pos, f32* velocity, f32 t, f32 volume);
}

#endif
