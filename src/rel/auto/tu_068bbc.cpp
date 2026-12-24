// main_rel unit .text 0x68BBC-0x69010
//
// Script/record registry: fn_1_68BBC adds a named record (0x54 bytes each, name
// at +0xC, value at +0x4C, flags at +0x58) to the table at self, either through
// fn_1_69230 or through the fn_1_6DD8 loader. fn_1_68E30 finds or allocates a
// slot in the 0x48-byte pool at self+0x1F90 and builds it from the matching
// record via fn_1_6BD3C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_68BBC: same calls, branches and field writes as retail; the
//   register-based loop counters are plain locals and mwcc schedules the
//   strcmp chain differently.
// - fn_1_68E30: same search order and the same single virtual call; mwcc
//   allocates the pool index and the recursion frame differently.
//
// Every argument and offset below was read from the retail disassembly.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

#define OFS(T, p, off) (*(T*)((u8*)(p) + (off)))
#define POOL(off) ((const char*)lbl_1_data_D130 + (off))

typedef void* (*VFn)(void* self);
#define VCALL(obj, off) ((VFn)((*(void***)(obj))[(off) / 4]))(obj)

// engine globals
extern "C" u8 lbl_1_data_D130[];
extern "C" u8 lbl_1_bss_1709C[];
extern "C" s32 lbl_1_bss_1789C;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_4604;

// callees (other units or SDK)
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_69230(void* self, s32 idx, s32 flag);
extern "C" void fn_1_6BD3C(void* slot, void* obj, void* a5, void* a6, s32 flag);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void* fn_1_11A80(void* p);
extern "C" s32 fn_8003D81C(const void* a, const void* b);
extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strcpy(char*, const char*);
extern "C" char* strstr(const char*, const char*);

// Value of the first table record whose name matches key, 0 if none.
static s32 lookup_value(const char* key) {
    s32 n = lbl_1_bss_1789C;
    for (s32 k = 0; k < n; k++) {
        u8* e = lbl_1_bss_1709C + k * 0x40;
        if (fn_8003D81C(e + 4, key) == 0) {
            return OFS(s32, e, 0);
        }
    }
    return 0;
}

extern "C" s32 fn_1_68BBC(u8* self, const char* name, const char* key, s32 a3, s32 a4,
                         u8 a5, s8 a6, s32 a7, s32 a8) {
    s32 cnt = OFS(s32, self, 0x1F8C);
    s32 i;
    s32 used;

    for (i = 0; i < cnt; i++) {
        if (fn_8003D81C(self + i * 0x54 + 0xC, name) == 0) {
            return -1;
        }
    }

    // first record that is still free (no handle and empty name)
    for (used = 0; used < cnt; used++) {
        u8* e0 = self + used * 0x54;
        if (OFS(s32, e0, 0x50) == 0 && OFS(s8, e0, 0xC) == 0) {
            break;
        }
    }
    if (used == cnt) {
        if (cnt == 0x60) {
            return -1;
        }
        OFS(s32, self, 0x1F8C) = cnt + 1;
    }

    u8* e = self + used * 0x54;
    strcpy((char*)(e + 0xC), name);
    s32 val = lookup_value(key);
    OFS(s32, e, 0x4C) = val;
    OFS(s32, e, 0x50) = 0;
    OFS(s32, e, 0x54) = a3;
    OFS(s8, e, 0x58) = a6;
    OFS(s32, e, 0x5C) = a4;

    if (a5 != 0) {
        fn_1_69230(self, used, 0);
        return used;
    }

    char buf[0x100];
    fn_1_13A2DC((u8*)buf, 0x100, POOL(0xC0), name);
    u8* p = (u8*)lbl_1_bss_730;
    s32 v;
    if (strcmp(key, POOL(0xCC)) == 0) {
        v = OFS(s32, p, 0x64);
    } else if (strcmp(key, POOL(0xD4)) == 0) {
        v = OFS(s32, p, 0x68);
    } else if (strcmp(key, POOL(0xDC)) == 0) {
        v = OFS(s32, p, 0x60);
    } else if (strcmp(key, POOL(0xE8)) == 0) {
        v = OFS(s32, p, 0x58);
    } else {
        v = OFS(s32, p, 0x6C);
        if (v == 0) {
            v = OFS(s32, p, 0x58);
        }
    }
    fn_1_6DD8(lbl_1_bss_E78, buf, (void*)OFS(s32, self, 4), v, v, a7, a8, 0, 0);
    return used;
}

extern "C" void* fn_1_68E30(u8* self, const char* name, s32 flags) {
    s32 cnt = OFS(s32, self, 0x1F8C);
    s32 idx;

    for (idx = 0; idx < cnt; idx++) {
        if (fn_8003D81C(self + idx * 0x54 + 0xC, name) == 0) {
            break;
        }
    }

    if (idx == cnt) {
        if (strstr(name, POOL(0xF4)) != 0 && strstr(name, POOL(0xFC)) == 0) {
            return fn_1_68E30(self, POOL(0x104), flags);
        }
        if (strstr(name, POOL(0x110)) != 0 && strstr(name, POOL(0xFC)) == 0) {
            return fn_1_68E30(self, POOL(0x118), flags);
        }
        idx = 0;
    }

    // first pool entry whose flag byte is set: clear it and use that slot
    s32 k;
    for (k = 0; k < 0x100; k++) {
        u8* f = self + 0x1FB4 + k * 0x48;
        if (*f != 0) {
            *f = 0;
            break;
        }
    }
    u8* slot = self + 0x1F90 + k * 0x48;

    s32 f26;
    if ((flags & 1) == 0) {
        f26 = 1;
    } else {
        f26 = (flags & 2) != 0 ? 1 : 0;
    }

    void* obj = fn_1_11A80(lbl_1_bss_4604);
    u8* e = self + idx * 0x54;
    fn_1_6BD3C(slot, obj, OFS(void*, e, 0x50), OFS(void*, e, 0x4C), f26);

    s32 f9 = 0;
    void* v = OFS(void*, e, 0x4C);
    if (v != 0) {
        void* nm = VCALL(v, 0x10);
        if (fn_8003D81C(nm, POOL(0x124)) == 0) {
            f9 = 1;
        }
    }
    OFS(s8, obj, 0xF9) = (s8)f9;
    return slot;
}
