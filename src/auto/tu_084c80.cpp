// REL unit .text 0x84C80..0x85120 (inside auto/tu_084c80): the
// adventure-tracks table. The object keeps an allocator object at +0,
// ready bytes at +4/+5, a byte table at +8 (row stride 0xF, filled with
// 0xFF sentinels) and the row count at +0xC.
// Read from retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_084c80.s):
//  - fn_1_84D04/fn_1_84EE0 register/open the CSV named by lbl_1_data_EFF0
//    through the global at lbl_1_bss_E78 (fn_1_6DD8 registrar shape, 9
//    arguments with the last homed on the stack).
//  - fn_1_84EE0 allocates count*0x69 bytes through vtable slot 0x20 of
//    the +0 object, then fills rows from the CSV (columns 0/2/4 as
//    strings, 6 as the value byte) keyed by the track-name table at
//    lbl_1_bss_1ED2C+0x34 (entries stride 0x2C, name at entry+0).
//  - fn_1_84D6C's retail index sums arg3 and the +8 table pointer
//    value (lbzx r0,r6,r0 with r0 already containing the +8 word);
//    the t_07fee4 wrapper forwards this function's r3 from its own
//    +0xC field without touching r4-r6, so those registers carry the
//    wrapper's caller's values. The integer sum below reproduces the
//    retail addressing exactly (no pointer+pointer UB).
//
// Names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long uptr;

typedef void* (*Slot20Fn)(void*, s32, s32);
typedef void (*Slot2CFn)(void*, void*);

struct VTable {
    void* slots[16];    // raw slots by byte offset / 4
};

struct AllocObj {
    VTable* vtable;     // 0x00
};

struct NameTable {
    unsigned char pad0[8];   // 0x00
    char** names;            // 0x08: entries of stride 0x2C, name at +0
    s32 count;               // 0x0C
};

struct TrackMgr {
    unsigned char pad0[0x34];   // 0x00
    NameTable* names;           // 0x34
};

struct Tracks {
    AllocObj* alloc;            // 0x00
    u8 loaded;                  // 0x04
    u8 ready;                   // 0x05
    unsigned char pad6[2];      // 0x06
    u8* table;                  // 0x08
    s32 count;                  // 0x0C
};

struct Reader {
    void* first;                // 0x00
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_1ED2C;
extern char lbl_1_data_EFF0[];
void fn_80006E00(void* p);
s32 fn_8003D81C(char* a, char* b);
void fn_1_6DD8(void* g, char* name, s32 arg, s32 a4, s32 a5, s32 a6, s32 a7,
               s32 a8, s32 a9);
void* fn_1_6EE4(void* g, char* name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
void fn_1_179630(void* reader, s32 flags);
s32 fn_1_812AC(char* s);
s32 fn_1_8144C(char* s);
int fn_1_84800(void* self, int kind, unsigned int required);
}

extern "C" void fn_1_84C80(Tracks* self, AllocObj* alloc) {
    self->alloc = alloc;
    self->loaded = 0;
    self->ready = 0;
    self->table = 0;
}

extern "C" Tracks* fn_1_84C98(Tracks* self, s16 flags) {
    if (self != 0) {
        if (self->table != 0) {
            ((Slot2CFn)self->alloc->vtable->slots[11])(self->alloc, self->table);
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_84D04(Tracks* self, s32 arg) {
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_EFF0, arg, 0, 0, 0, 0, 0, 0);
    self->loaded = 1;
}

extern "C" u8 fn_1_84D6C(Tracks* self, s32 a, s32 b, u8* base) {
    // Retail: lbzx with index already containing the +8 word value.
    s32 index = (((a + (self->count * b)) * 0xF) - 1) + (s32)(uptr)self->table;
    u8 v = base[index];
    if (v == 0xFF) {
        v = 0;
    }
    return v;
}

extern "C" s32 fn_1_84DA0(Tracks* self, s32 a, s32 b) {
    s32 best = 0xFF;
    s32 bestIndex = -1;
    s32 rowBase = (a + (self->count * b)) * 0xF;
    for (s32 j = 0; j < 0xF; j++) {
        u8 v = self->table[rowBase + j];
        if (v == 0xFF) {
            v = 0;
        }
        if (v > 0 && (s32)v < best) {
            best = v;
            bestIndex = j;
        }
    }
    return bestIndex + 1;
}

extern "C" s32 fn_1_84E04(Tracks* self, s32 a, s32 b, void* progress) {
    s32 ok = 1;
    s32 rowBase = (a + (self->count * b)) * 0xF;
    for (s32 i = 0; i < 0xF; i++) {
        u8 v = self->table[rowBase + i];
        if (v == 0xFF) {
            v = 0;
        }
        // Retail passes i+1 in r4 and the mapped byte in r5.
        if (fn_1_84800(progress, i + 1, v) == 0) {
            ok = 0;
            break;
        }
    }
    return ok;
}

extern "C" s32 fn_1_84E98(Tracks* self, s32 a, s32 b) {
    for (s32 j = 0; j < 0xF; j++) {
        if ((u8)self->table[(a + (self->count * b)) * 0xF + j] != 0xFF) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_1_84EE0(Tracks* self) {
    char bufName[0x40];
    char bufSecond[0x40];
    char bufThird[0x40];
    TrackMgr* mgr = (TrackMgr*)lbl_1_bss_1ED2C;
    self->count = mgr->names->count;
    self->table = (u8*)((Slot20Fn)self->alloc->vtable->slots[8])(
        self->alloc, self->count * 0x69, 1);
    for (s32 i = self->count * 0x69 - 1; i >= 0; i--) {
        self->table[i] = 0xFF;
    }
    Reader* reader = (Reader*)fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_EFF0);
    s32 firstRow = fn_1_179780(reader, 1, 0) - 1;
    s32 rowCount = fn_1_179780(reader, 2, 0);
    for (s32 row = 0; row < rowCount; row++) {
        s32 csvRow = firstRow + row;
        NameTable* names;
        char* found;
        s32 track;
        fn_1_179B38(reader, csvRow, 0, bufName, 0x40);
        fn_1_179B38(reader, csvRow, 2, bufSecond, 0x40);
        fn_1_179B38(reader, csvRow, 4, bufThird, 0x40);
        s32 value = fn_1_179780(reader, csvRow, 6);
        names = ((TrackMgr*)lbl_1_bss_1ED2C)->names;
        found = 0;
        track = 0;
        while (track < names->count) {
            // Entries are 0x2C bytes; the name pointer is at entry+0.
            char* entry = *(char**)((char*)names->names + track * 0x2C);
            if (fn_8003D81C(entry, bufName) == 0) {
                found = (char*)names->names + track * 0x2C;
                break;
            }
            track += 1;
        }
        if (found == 0) {
            track = -1;
        } else {
            track = (s32)(found - (char*)names->names) / 0x2C;
        }
        if (track != -1) {
            s32 second = fn_1_812AC(bufSecond);
            if (second != -1) {
                s32 third = fn_1_8144C(bufThird);
                if (third != 0) {
                    self->table[((track + (self->count * second)) * 0xF) - 1 + third] =
                        (u8)value;
                }
            }
        }
    }
    fn_1_179630(reader, -1);
    {
        AllocObj* obj = (AllocObj*)reader->first;
        ((Slot2CFn)obj->vtable->slots[11])(obj, reader);
    }
    self->ready = 1;
}
