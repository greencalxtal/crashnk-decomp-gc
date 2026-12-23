// REL unit .text 0x1C7CA0..0x1C8420 (fn_1_1C7CA0, fn_1_1C7CC0, fn_1_1C7D74,
// fn_1_1C7E10). Carved from auto/tu_1c7ca0.cpp.
//
// fn_1_1C7E10 rebuilds the list tables lbl_1_data_2642C / lbl_1_data_26434
// (two entries each, 0x14-byte list objects: +0 count, +4 data, +8 vtable,
// +0xC allocation mode, +0x10 spare). Entries of the source lists are 0x20-byte
// path strings; each is turned into a reader entry through the list's vtable.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
extern void* lbl_1_bss_28B0;     // state object (+0x60 is the state)
extern void* lbl_1_bss_3B46C;    // table object (+0xC: enable flag)
extern char lbl_1_bss_4F1B8[];   // state block (source lists at +0x5F4..+0x600)
extern void* lbl_1_bss_46584;    // handle passed to fn_1_1135DC
extern void* lbl_1_bss_730;      // game state pointer; +0x58 is the scene root
extern void* lbl_1_bss_4F7C8;    // current selection (pointer variable)
extern void* lbl_1_data_2642C[]; // list table A, two entries
extern void* lbl_1_data_26434[]; // list table B, two entries
extern void* lbl_1_data_264E4[]; // list vtable (slot 0xC = fn_1_1C8420)
extern void* lbl_1_data_264F4[];
extern void* lbl_1_data_26504[];
extern char lbl_1_data_26370[];  // string table: "." at +0xD4, "hintmask" +0xD8, "%d" +0xE4
extern const u32 lbl_1_rodata_17190[2];  // two zero words

void* fn_1_1135DC(void* h);
void* fn_1_1B8D78(u32 size);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void fn_1_1A1D54(char* dst, const char* src, int n);
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void* fn_1_1C7C8C(void* self);
void* fn_1_1C9658(char* path);
void* fn_1_1C9A88(char* path);
void fn_1_FCAF0(void** out, void* table, s32 index);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void* fn_800F5AD0(void* pool);
void* fn_800924F0(void* pool);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** out, void* a, s32 b);
unsigned long strlen(const char* s);
char* strstr(const char* s, const char* sub);
}

#define RC(o) (*(s32*)((char*)(o) + 4))
#define PTR_AT(p, off) (*(void**)((char*)(p) + (off)))
#define VSLOT(o, off) (((void**)*(void**)(o))[(off) / 4])

// Drops one reference; the object is freed when the low 23 bits reach zero.
static void release(void* o) {
    if (o != 0) {
        RC(o) -= 1;
        if ((RC(o) & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

// Seven loads: self -> +0x20 -> +0x1C -> +0x10 -> * -> +0x1C -> +0x10 -> *.
static void* chain(void* self) {
    void* p = PTR_AT(self, 0x20);
    p = PTR_AT(p, 0x1C);
    p = PTR_AT(p, 0x10);
    p = *(void**)p;
    p = PTR_AT(p, 0x1C);
    p = PTR_AT(p, 0x10);
    return *(void**)p;
}

extern "C" s32 fn_1_1C7CA0(void* self) {
    return (s32)chain(self);
}

extern "C" void fn_1_1C7CC0(void* self, void* arg) {
    void* p = ((void* (*)(void*))VSLOT(self, 0xC))(self);
    s32 kind = 0;
    void* inner = PTR_AT(p, 0x1C);
    if (inner != 0)
        kind = *(s32*)((char*)inner + 8);
    if (arg != 0) {
        if (kind == 1) {
            void* tmp = 0;
            fn_8011302C(&tmp, p, 0);
            release(tmp);
        }
        fn_80112E94(p, arg);
    }
}

extern "C" void fn_1_1C7D74(void* self, void* arg) {
    void* n = arg != 0 ? PTR_AT(arg, 0x68) : 0;
    void* o = chain(self);
    if (n != 0)
        RC(n) += 1;
    release(PTR_AT(o, 0x68));
    PTR_AT(o, 0x68) = n;
}

// List object: +0 count, +4 data, +8 vtable, +0xC mode, +0x10 spare.
// The mode selects the allocator (0: fn_1_1B8D78, 1: fn_1_1B8D58, 2: fn_1_1B8E40);
// fn_1_1C858C frees with the matching release. Retail stores 26504, 264F4 and
// then 264E4 into +8, so the last one stays.
static void* allocMode(s32 mode, u32 bytes) {
    switch (mode) {
    case 0:
        return fn_1_1B8D78(bytes);
    case 1:
        return fn_1_1B8D58(bytes);
    case 2:
        return fn_1_1B8E40(bytes);
    }
    return 0;
}

static void* newList(s32 count, u32 bytes) {
    void* l = fn_1_1B8D58(0x14);
    if (l != 0) {
        PTR_AT(l, 8) = (void*)lbl_1_data_26504;
        *(s32*)l = count;
        *(s32*)((char*)l + 0xC) = 1;
        PTR_AT(l, 4) = allocMode(*(s32*)((char*)l + 0xC), bytes);
        PTR_AT(l, 8) = (void*)lbl_1_data_264F4;
        *(s32*)((char*)l + 0x10) = 0;
        PTR_AT(l, 8) = (void*)lbl_1_data_264E4;
    }
    return l;
}

extern "C" s32 fn_1_1C7E10(void) {
    void* st = lbl_1_bss_28B0;
    s32 state = *(s32*)((char*)st + 0x60);
    char* blk = lbl_1_bss_4F1B8;
    void* src[2] = {0, 0};
    // shortcut: retail leaves r28 unset for states other than 2, 6, 10 (caller's
    // value); 0 here means no list is rebuilt.
    s32 groups = 0;
    switch (state) {
    case 10:
        groups = 1;
        src[0] = PTR_AT(blk, 0x600);
        break;
    case 2:
        groups = 1;
        src[0] = PTR_AT(blk, 0x5F4);
        break;
    case 6:
        src[0] = PTR_AT(blk, 0x5F8);
        if (PTR_AT(st, 0x180) == 0 && PTR_AT(st, 0x184) == 0) {
            groups = 2;
            src[1] = PTR_AT(blk, 0x5FC);
        } else {
            groups = 1;
        }
        break;
    }

    for (s32 g = 0; g < groups; ++g) {
        void* s = src[g];
        if (s != 0) {
            s32 n = *(s32*)((char*)s + 0x10);
            if (n > 0) {
                lbl_1_data_2642C[g] = newList(n, n * 0x14);
                for (s32 j = 0; j < n; ++j) {
                    char* path = (char*)PTR_AT(s, 4) + j * 0x20;
                    void* o = fn_1_1C9A88(path);
                    RC(o) += 1;

                    // Basename: after the last '\\' or '/' that is not the final char.
                    char* base = 0;
                    s32 len = (s32)strlen(path);
                    for (s32 i = len - 2; i >= 0; --i) {
                        if (path[i] == '\\' || path[i] == '/') {
                            base = path + i + 1;
                            break;
                        }
                    }
                    if (base == 0)
                        base = path;

                    char* buf = (char*)fn_1_1B8E40(0x100);
                    fn_1_1A1D54(buf, base, 0x100);
                    char* dot = strstr(buf, ".");
                    if (dot != 0)
                        *dot = 0;
                    char name[16];
                    fn_1_1A1D54(name, buf, 0x10);
                    fn_1_1B8EB8(buf);

                    void* w = lbl_1_data_2642C[g];
                    ((void (*)(void*, void*))VSLOT(w, 0xC))(w, &o);
                }
            }
        }

        if (state == 6 && PTR_AT(st, 0x180) == 0 && PTR_AT(st, 0x184) == 0) {
            lbl_1_data_26434[g] = newList(1, 0x14);
            void* sp30 = fn_1_1135DC(lbl_1_bss_46584);
            void* pool = fn_800F5AD0(PTR_AT(lbl_1_bss_730, 0x58));
            void* rt = fn_800924F0(PTR_AT(lbl_1_bss_730, 0x58));
            ((void (*)(void*, s32))VSLOT(rt, 0x74))(rt, 0);
            fn_8005B9F8(PTR_AT(pool, 0x20), rt);
            fn_80112E94(pool, sp30);
            sp30 = pool;
            s32 oldRc = RC(pool);
            RC(pool) = oldRc + 1;
            char buf34[0x10];
            fn_1_13A2DC(buf34, 0x10, "hintmask", oldRc, pool);
            void* w = lbl_1_data_26434[g];
            ((void (*)(void*, void*))VSLOT(w, 0xC))(w, &sp30);
            release(rt);
            release(pool);
        }

        void* o3 = lbl_1_bss_3B46C;
        if (state == 6 && *(u8*)((char*)o3 + 0xC) != 0) {
            lbl_1_data_26434[g] = newList(8, 0xA0);
            for (s32 k = 0; k < 8; ++k) {
                void* ref[2];
                fn_1_FCAF0(ref, o3, k);
                void* o = ref[0];
                release(o);
                RC(o) += 1;
                char buf20[0x10];
                fn_1_13A2DC(buf20, 0x10, "%d", k + 1, RC(o));
                void* w = lbl_1_data_26434[g];
                ((void (*)(void*, void*))VSLOT(w, 0xC))(w, &o);
            }
        }
    }
    return 1;
}
