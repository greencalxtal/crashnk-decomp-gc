// REL unit .text 0xBED94..0xBFDD8 (weapons/items: item-manager constructor,
// teardown, and the hot per-entry update fn_1_BF104; part of auto unit
// tu_0bed94).
//
// fn_1_BED94 is the manager constructor: it stores the three arguments, seeds
// the per-kind arrays, initialises the 5-slot widget container at +0x40
// (fn_80007024), takes the entry count from lbl_1_bss_1330C+0x28 and allocates
// count*0x30 bytes of entry storage through the first argument's vtable
// +0x1C; fn_1_C06D8 then resets the entries.
// fn_1_BEEA4 is the teardown: it releases each entry's handles and widget ids
// through the scene manager and the widget pool, frees the entry storage
// through the same vtable (+0x2C), releases the 5 container slots and the
// +0x20/+0x24/+0x94 handles, and frees the object when the s16 flag is > 0.
// fn_1_BF104 updates one entry: the per-kind object at entry+0 drives a
// create/update/release state machine (entry flags +0xC, handles +8/+0x1C/
// +0x20, kind +0x24, active +0x2C), the widget stream at entry+8 gets its
// position/rotation from the kart, and fn_1_1031B8/fn_1_1032D0 register the
// event widgets.
//
// Retail leaves several argument registers holding values from earlier code
// when it calls fn_1_1031B8 (f1 in the one call after a release), fn_1_68E30 (r6) and fn_1_6C33C (only two arguments are real).
// Those are documented at each site and written here as defined values
// (NULL / the last constant retail had in the register); the callees must not
// depend on them.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0bed94.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

struct SceneSub {
    u8 pad0[8];
    u32 flags8;  // 0x08
};

struct Scene {
    u8 pad0[0x294];
    SceneSub* sub;  // 0x294
};

struct Mode {
    u8 pad0[0x24C];
    s32 mode;  // 0x24C
};

struct StreamObj {
    u8 pad0[0xC8];
    s32 fC8;  // 0xC8
};

// Widget stream handle.
struct Handle {
    StreamObj* obj;  // 0x00
    u8 pad4[0x18];
    u8 b1C;  // 0x1C
    u8 pad1D;
    s8 b1E;  // 0x1E
};

struct Kart {
    u8 pad0[0x58];
    f32 x58;  // 0x58
    f32 y5C;  // 0x5C
    f32 z60;  // 0x60
    u8 pad64[0x84C];
    s32 f8B0;  // 0x8B0
};

// Per-kind object at entry+0: five parallel pointer arrays (indexed by the
// entry kind * 4) at +0, +0xC, +0x18, +0x24, +0x30, then the kind vtable.
struct Obj {
    u8 pad0[0x3C];
    u32 flags;  // 0x3C
    s32 f40;    // 0x40
    s32 f44;    // 0x44
    s32 (*f48)(void*, void*);
    s32 (*f4C)(void*, void*);
    void (*f50)(void*, void*);
    void (*f54)(void*, void*);
    void (*f58)(void*, void*);
    s32 (*f5C)(void*, void*);
    s32 (*f60)(void*, void*);
};

// Entry of the manager's 0x30-byte array at self+0x8C.
struct Entry {
    Obj* obj;          // 0x00
    Kart* owner;       // 0x04
    Handle* h8;        // 0x08
    u32 flagsC;        // 0x0C
    f32 x10;           // 0x10
    f32 y14;           // 0x14
    f32 z18;           // 0x18
    s32 h1C;           // 0x1C
    s32 h20;           // 0x20
    s32 idx24;         // 0x24
    u8 pad28[4];
    u8 active2C;       // 0x2C
    u8 changed2D;      // 0x2D
};

struct FlagObj {
    u8 pad0[4];
    u32 flags;  // +4
};

struct Self {
    void* f0;         // 0x00
    Kart* kart;       // 0x04
    FlagObj* f8;      // 0x08
    f32 fC;           // 0x0C
    u8 b10;           // 0x10
    u8 b11;           // 0x11
    u8 pad12[2];
    s32 f14;          // 0x14
    u8 pad18[8];
    Handle* f20;      // 0x20
    Handle* f24;      // 0x24
    u8 pad28[4];
    void* slots2C[5]; // 0x2C..0x3C
    u8 list40[0x3C];  // 0x40..0x7C
    u32 f7C;          // 0x7C
    u32 f80;          // 0x80
    u8 pad84[4];
    u8 b88;  // 0x88
    u8 pad89[3];
    void* f8C;  // 0x8C
    u32 f90;    // 0x90
    s32 f94;    // 0x94
    u8 b98;     // 0x98
    u8 pad99[3];
    s32 f9C;  // 0x9C
    s32 fA0;  // 0xA0
};

extern "C" {
extern Scene* lbl_1_bss_43CDC;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_1330C;
extern f32 lbl_1_rodata_152F0;
extern f32 lbl_1_rodata_152F4;
extern f64 lbl_1_rodata_152F8;

void fn_1_163A0();
void* fn_1_68E30(void* pool, void* name, s32 a, void* b);
void fn_1_69010(void* pool, void* object);
void fn_1_6C060(void* stream, s32 a);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, void* vec);
void fn_1_6C4C0(void* stream);
void fn_1_60F48(void* kart, void* handle, s32 a);
void fn_1_61130(void* kart, void* handle, s32 a);
s32 fn_1_1031B8(void* mgr, void* event, f32* pos, s32 a, s32 b, f32 c,
               f32 d);
void fn_1_1032D0(void* mgr, s32 id, f32* pos, s32 a, f32 c, f32 d);
void fn_1_103308(void* scene, s32 id);
void fn_1_104958(void* scene);
void fn_1_104A24(void* scene);
void fn_1_106EC(void* mgr, s32 id, f32 vol);
void fn_1_BFDD8(f32* out, const f32* in);
void fn_1_C06D8(void* self);
void fn_80006E00(void* object);
void fn_80007024(void* dst, void (*ctor)(), s32 a, s32 b, s32 c);
double cos(double);
double sin(double);
}

// +0x1C vtable slot of the first constructor argument: allocate the entries.
typedef void* (*AllocFn)(void*, s32);

#ifdef __MWERKS__
#pragma always_inline on  // retail expands releaseEntry at all four sites
#endif

static inline u8 sceneReady(Scene* scene) {
    return scene->sub && (scene->sub->flags8 & 2);
}

static inline void releaseEntry(Self* self, Entry* entry) {
    Obj* obj = entry->obj;
    if (entry->flagsC & 1) {
        fn_1_61130(self->kart, entry->h8, 0);
    }
    if (entry->h8) {
        fn_1_69010(lbl_1_bss_16CB0, entry->h8);
        entry->h8 = 0;
    }
    if (entry->h1C != -1 && sceneReady(lbl_1_bss_43CDC)) {
        fn_1_103308(lbl_1_bss_43CDC, entry->h1C);
        entry->h1C = -1;
    }
    if (entry->h20 != -1 && sceneReady(lbl_1_bss_43CDC)) {
        fn_1_103308(lbl_1_bss_43CDC, entry->h20);
        entry->h20 = -1;
    }
    if ((obj->flags & 8) && self->kart->f8B0 != -1 && self->b10) {
        fn_1_104A24(lbl_1_bss_43CDC);
        self->b10 = 0;
    }
    if (obj->f54) {
        obj->f54(self, entry);
    }
    entry->flagsC = 0;
    f32 zero = lbl_1_rodata_152F4;
    entry->x10 = zero;
    entry->y14 = zero;
    entry->z18 = zero;
    entry->idx24 = 0;
    entry->changed2D = 0;
    entry->active2C = 0;
}

// Register the named event widget at the kart position.
static inline s32 makeEvent(Self* self, void* name, s32 b) {
    return fn_1_1031B8(lbl_1_bss_43CDC, name, &self->kart->x58, 0, b,
                       lbl_1_rodata_152F4, lbl_1_rodata_152F0);
}

static inline void updateEvent(Self* self, s32 id) {
    fn_1_1032D0(lbl_1_bss_43CDC, id, &self->kart->x58, 0, lbl_1_rodata_152F4,
                lbl_1_rodata_152F0);
}

#ifdef __MWERKS__
#pragma always_inline off
#endif

extern "C" void* fn_1_BED94(Self* self, void* a, void* b, void* c) {
    self->f0 = a;
    self->kart = (Kart*)c;
    self->f8 = (FlagObj*)b;
    self->fC = lbl_1_rodata_152F0;
    self->b10 = 0;
    self->b11 = 0;
    self->f14 = -1;
    self->f20 = 0;
    self->f24 = 0;
    fn_80007024(self->list40, fn_1_163A0, 0, 0xC, 5);
    self->f7C = 0;
    self->f80 = 0;
    self->b88 = 0;
    self->f8C = 0;
    self->f90 = 0;
    self->f94 = -1;
    self->b98 = 0;
    self->f9C = 0;
    self->fA0 = 0;
    for (s32 i = 0; i < 5; i++) {
        self->slots2C[i] = 0;
    }
    self->f90 = *(u32*)((u8*)lbl_1_bss_1330C + 0x28);
    // vtable +0x1C of the first argument, called with count*0x30.
    AllocFn alloc = (AllocFn)(*(void***)a)[0x1C / 4];
    self->f8C = alloc(a, self->f90 * 0x30);
    fn_1_C06D8(self);
    return self;
}

extern "C" void* fn_1_BEEA4(Self* self, s16 flag) {
    if (self) {
        Entry* entries = (Entry*)self->f8C;
        for (u32 i = 0; i < self->f90; i++) {
            Entry* e = &entries[i];
            if (!e->h8) {
                continue;
            }
            fn_1_69010(lbl_1_bss_16CB0, e->h8);
            e->h8 = 0;
            if (e->h1C != -1 && lbl_1_bss_43CDC->sub &&
                (lbl_1_bss_43CDC->sub->flags8 & 2)) {
                fn_1_103308(lbl_1_bss_43CDC, e->h1C);
                e->h1C = -1;
            }
            if (e->h20 != -1 && lbl_1_bss_43CDC->sub &&
                (lbl_1_bss_43CDC->sub->flags8 & 2)) {
                fn_1_103308(lbl_1_bss_43CDC, e->h20);
                e->h20 = -1;
            }
        }
        // vtable +0x2C of +0, given the entry storage.
        void (*freeEntries)(void*, void*) = *(void (**)(void*, void*))(
            (u8*)*(void**)self->f0 + 0x2C);
        freeEntries(self->f0, self->f8C);
        for (s32 i = 0; i < 5; i++) {
            if (self->slots2C[i]) {
                fn_1_69010(lbl_1_bss_16CB0, self->slots2C[i]);
                self->slots2C[i] = 0;
            }
        }
        if (self->f20) {
            fn_1_69010(lbl_1_bss_16CB0, self->f20);
            self->f20 = 0;
        }
        if (self->f24) {
            fn_1_69010(lbl_1_bss_16CB0, self->f24);
            self->f24 = 0;
        }
        if (self->b10) {
            fn_1_104A24(lbl_1_bss_43CDC);
            self->b10 = 0;
        }
        if (self->b88) {
            fn_1_106EC(lbl_1_bss_4604, self->fA0, lbl_1_rodata_152F0);
            if (self->f94 != -1) {
                fn_1_103308(lbl_1_bss_43CDC, self->f94);
                self->f94 = -1;
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_BF104(Self* self, Entry* entry) {
    Obj* obj = entry->obj;
    if ((obj->flags & 2) && self->kart->f8B0 == -1) {
        if (entry->active2C) {
            releaseEntry(self, entry);
        }
        return;
    }

    u32 earlyMode = 6 > ((Mode*)lbl_1_bss_28B0)->mode;
    u8 use = 0;
    int idx = 0;

    // Retail has no NULL check on this kind slot.
    if (!earlyMode && obj->f48(self, entry)) {
        use = 1;
    }

    if (use) {
        if (obj->f60) {
            idx = obj->f60(self, entry);
        }
        if (entry->active2C && (entry->idx24 != idx || entry->changed2D)) {
            releaseEntry(self, entry);
        }
        if (!entry->active2C) {
            entry->idx24 = idx;
            u8* slot = (u8*)obj + idx * 4;
            entry->owner = self->kart;
            entry->active2C = 1;
            s32 flags = 0;
            if (*(s8*)*(void**)(slot + 0x30)) {
                if (!obj->f4C || obj->f4C(self, entry)) {
                    if (obj->flags & 1) {
                        flags |= 1;
                        entry->flagsC |= 1;
                    }
                    entry->h8 =
                        (Handle*)fn_1_68E30(
                        lbl_1_bss_16CB0, *(void**)(slot + 0x30), flags, 0);
                    if (obj->flags & 4) {
                        entry->h8->obj->fC8 = self->kart->f8B0;
                    }
                    if (obj->flags & 1) {
                        fn_1_60F48(self->kart, entry->h8, 0);
                    }
                    if (obj->f40 != -1) {
                        fn_1_6C160(entry->h8, obj->f40, 0);
                    }
                }
            }
            if (*(s8*)*(void**)((u8*)obj + idx * 4)) {
                makeEvent(self, *(void**)((u8*)obj + idx * 4), 0);
            }
            u32 bits = self->f8->flags;
            u8 create = 1;
            if ((bits & 0x80) || (bits & 0x100000)) {
                create = 0;
            }
            if (create) {
                if (*(s8*)*(void**)(slot + 0xC)) {
                    if (obj->flags & 0x10) {
                        entry->h1C = makeEvent(self, *(void**)(slot + 0xC), 1);
                    } else {
                        entry->h1C = makeEvent(self, *(void**)(slot + 0xC), 0);
                    }
                }
                if (*(s8*)*(void**)(slot + 0x18)) {
                    entry->h20 = makeEvent(self, *(void**)(slot + 0x18), 0);
                }
                if ((obj->flags & 8) && self->kart->f8B0 != -1 &&
                    !self->b10) {
                    fn_1_104958(lbl_1_bss_43CDC);
                    self->b10 = 1;
                }
            } else {
                entry->h1C = -1;
                entry->h20 = -1;
            }
        }
        if (obj->f50) {
            obj->f50(self, entry);
        }
    } else if (entry->active2C) {
        u8 release = 1;
        u8 skip = 0;
        if (earlyMode || !entry->h8 || obj->f44 == -1) {
            skip = 1;
        }
        if (!skip) {
            u8 playing = entry->h8->b1E == obj->f44 && entry->h8->b1C != 0;
            if (!playing) {
                release = 0;
            }
        }
        entry->changed2D = 1;
        if (release) {
            if (obj->f60) {
                idx = obj->f60(self, entry);
            }
            releaseEntry(self, entry);
            if (*(s8*)*(void**)((u8*)obj + idx * 4 + 0x24)) {
                makeEvent(self, *(void**)((u8*)obj + idx * 4 + 0x24), 0);
            }
        } else {
            fn_1_6C160(entry->h8, obj->f44, 0);
        }
    }

    if (entry->h8) {
        u32 fl = entry->flagsC;
        if (fl & 1) {
            if (entry->owner != self->kart) {
                entry->owner = self->kart;
                fn_1_60F48(self->kart, entry->h8, 0);
            }
            fn_1_6C33C(entry->h8, &entry->x10);
            f32 m[8] = {0.0f};
            f32 vx = lbl_1_rodata_152F4;
            f32 vy = lbl_1_rodata_152F4;
            f32 vz = lbl_1_rodata_152F0;
            m[0] = (f32)cos(lbl_1_rodata_152F8);
            f32 s = (f32)sin(lbl_1_rodata_152F8);
            m[4] = vx * s;
            m[5] = vy * s;
            m[6] = vz * s;
            // m[7] is read by fn_1_BFDD8 in retail from an uninitialised
            // stack slot; written as 0.0f here.
            f32 q[4];
            fn_1_BFDD8(q, m);
            fn_1_6C3A8(entry->h8, q);
        } else if (fl & 2) {
            if (entry->owner != self->kart) {
                entry->owner = self->kart;
            }
            fn_1_6C33C(entry->h8, &entry->x10);
            fn_1_6C3A8(entry->h8, (char*)self->kart + 0x64);
        } else {
            if (entry->owner != self->kart) {
                entry->owner = self->kart;
            }
            f32 pos[3];
            pos[0] = self->kart->x58;
            pos[1] = self->kart->y5C;
            pos[2] = self->kart->z60;
            pos[0] += entry->x10;
            pos[1] += entry->y14;
            pos[2] += entry->z18;
            fn_1_6C33C(entry->h8, pos);
            fn_1_6C3A8(entry->h8, (char*)self->kart + 0x64);
        }
    }

    if (entry->active2C) {
        if (use) {
            if (obj->f58) {
                obj->f58(self, entry);
            }
        } else if (obj->f5C && obj->f5C(self, entry) == -1) {
            releaseEntry(self, entry);
        }
        if (entry->h8) {
            fn_1_6C060(entry->h8, self->f9C);
            fn_1_6C4C0(entry->h8);
        }
        if (entry->h1C != -1) {
            updateEvent(self, entry->h1C);
        }
        if (entry->h20 != -1) {
            updateEvent(self, entry->h20);
        }
    }
}
