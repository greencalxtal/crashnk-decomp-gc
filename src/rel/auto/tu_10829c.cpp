// REL unit .text 0x10829C..0x1085DC (game audio): build a sound name, bind the
// voice's source (cached copy or a new source) and set its gain; plus the
// voice release helper at 0x108590.
//
// Standalone (does not include sound_entry.h): the shared header declares
// fn_1_10829C as void, the retail function returns 0 or 1.
// Names are local placeholders; offsets, calls and arguments are from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef unsigned long size_t;

extern "C" {
struct Source {
    void* vt;     // 0x00
    s32 refcount; // 0x04
    u8 pad08[0x10];
    u32 flags;    // 0x18
};

void fn_800590E4(void* object);

static inline void release(Source* o) {
    if (o != 0) {
        o->refcount--;
        if ((o->refcount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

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

Ref fn_1_213E90(Source* source);
void fn_1_213E58(void* source);
void fn_1_213D9C(void* source);
void fn_1_214A6C(void* arg0, f32 v);
f32 fn_1_1798B0(void* table, s32 row, s32 column);
void fn_1_179B38(void* table, s32 row, s32 column, char* out, s32 size);
u8 fn_1_179CDC(void* reader, s32 row, s32 col, void* out);
s32 fn_1_214DD0(void* registry, const char* name);
void* fn_1_213A6C(void* mgr, const char* name);
Ref fn_1_213578(void* mgr, const char* buf, u8 a, u8 b, u8 c, s32 idx, void* node);
void fn_1_108898(void* voice, const char* name, u8 a, u8 b, u8 c);
void* fn_1_1087C4(const char* name, u8 a, u8 b, u8 c);
u8 fn_1_13B8E0(void* arg, void* buf, s32 size);
void fn_1_13A368(char* dst, const char* src, s32 size);
size_t strlen(const char* s);
char* strcat(char* dst, const char* src);

extern void* lbl_1_bss_5D550;
extern void* lbl_1_bss_E78;
extern const char lbl_1_data_15EC0[];
extern const char lbl_1_data_15EC8[];
}

struct Voice {
    void* heap; // 0x00
    Ref source; // 0x04
    u32 flags;  // 0x08
};

extern "C" {
s32 fn_1_10829C(Voice* voice, void* table, s32 row, s32 column, u8 is3d, u8 stream, s32 column3d, s32 columnA,
                s32 columnB, s32 columnC) {
    char buf[0xA0];
    char name[0x20];
    u8 flag = 0;

    fn_1_13A368(buf, lbl_1_data_15EC0, 0xA0);
    size_t len = strlen(buf);
    fn_1_179B38(table, row, column, buf + len, 0xA0 - (s32)len);
    strcat(buf, lbl_1_data_15EC8);
    fn_1_13B8E0(*(void**)((u8*)lbl_1_bss_E78 + 4), buf, 0xA0);
    if (is3d != 0) {
        fn_1_179CDC(table, row, column3d, &flag);
    }

    void* lib = lbl_1_bss_5D550;
    fn_1_179B38(table, row, columnA, name, 0x20);
    s32 idx = fn_1_214DD0(*(void**)((u8*)lib + 0x14), name);
    fn_1_179B38(table, row, columnB, name, 0x20);
    void* node = fn_1_213A6C(lib, name);
    Voice* found = (Voice*)fn_1_1087C4(buf, is3d, stream, 0);

    if (found == 0) {
        Ref out = fn_1_213578(lib, buf, is3d, stream, 0, idx, node);
        voice->source = out;
        fn_1_108898(voice, buf, is3d, stream, 0);
    } else {
        voice->source = (Source*)0;
        if (found->source.p != 0) {
            Ref copy = fn_1_213E90(found->source.p);
            voice->source = copy;
        }
        voice->flags = 0;
    }

    Source* src = voice->source.p;
    if (src == 0) {
        return 0;
    }
    f32 gain = fn_1_1798B0(table, row, columnC);
    fn_1_214A6C(src, gain);
    return 1;
}

void fn_1_108590(Voice* voice) {
    if (voice->source.p != 0) {
        fn_1_213E58(voice->source.p);
        fn_1_213D9C(voice->source.p);
        voice->flags &= ~1u;
    }
}
}
