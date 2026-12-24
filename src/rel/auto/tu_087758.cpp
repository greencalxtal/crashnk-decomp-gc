// main_rel unit .text 0x87758-0x8908C
// fn_1_87758 (0x87758..0x87878): one keyed entry; returns 1 if it was active.
// fn_1_87878 (0x87878..0x8908C, cold): menu refresh. Walks a flat chain of
// keyed table lookups (lbl_1_data_F238+key, resolved by fn_1_8908C) and, for
// every entry fn_1_84000 reports as active, calls fn_1_84040 and marks self+0x1c.
// Entries whose name starts with "FMV" are counted in self+0x2914; the others
// and the first FMV entry are pushed to the index list at self+0x20 (count at
// self+0x48, capped at 10).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the retail branch chain is
// kept statement for statement through the helpers below; mwcc schedules the
// long unrolled sequence differently.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define KEY(off) (lbl_1_data_F238 + (off))

extern "C" u8 lbl_1_data_F238[];
extern "C" void* lbl_1_bss_1ED2C;

extern "C" void fn_1_865AC(void* p);
extern "C" u32 fn_1_7FF50(void* mgr, s32 a);
extern "C" s32 fn_1_8908C(void* self, void* key);
extern "C" unsigned char fn_1_84000(void* obj, int index);
extern "C" void fn_1_84040(void* obj, int index);

// Retail guard: the keyed entry exists and fn_1_84000 reports it active.
static bool guard(void* self, void* key)
{
    s32 idx = fn_1_8908C(self, key);
    if (idx == -1) {
        return false;
    }
    return fn_1_84000(PTR(self, 0xc), idx) != 0;
}

static void push_index(void* self, s32 idx)
{
    s32 n = S32(self, 0x48);
    S32(self, 0x20 + n * 4) = idx;
    S32(self, 0x48) = n + 1;
}

// Retail process block: same lookup as guard, then the FMV bookkeeping.
static s32 process_key(void* self, void* key)
{
    s32 done = 0;
    s32 idx = fn_1_8908C(self, key);
    if (idx != -1 && fn_1_84000(PTR(self, 0xc), idx) != 0) {
        s32 off = idx * 12;
        u8* ent = (u8*)PTR(self, 0x14) + off;
        if (U8(ent, 8) != 0 && S32(self, 0x48) < 10) {
            if (S32(self, 0x48) == 0) {
                S32(self, 0x2914) = 0;
            }
            u8* name = (u8*)*(void**)((u8*)PTR(self, 0x14) + off);
            if (name[0] == 'F' && name[1] == 'M' && name[2] == 'V') {
                if (S32(self, 0x2914) == 0) {
                    push_index(self, idx);
                }
                S32(self, 0x2914) += 1;
            } else {
                push_index(self, idx);
            }
        }
        fn_1_84040(PTR(self, 0xc), idx);
        done = 1;
        U8(self, 0x1c) = 1;
    }
    return done;
}

extern "C" s32 fn_1_87758(void* self, void* key)
{
    return process_key(self, key);
}

extern "C" void fn_1_87878(void* self)
{
    void* mgr = lbl_1_bss_1ED2C;

    fn_1_865AC(PTR(mgr, 0x14));
    if (fn_1_7FF50(mgr, 2) >= 4) {
        process_key(self, KEY(0x110));
    }
    if (fn_1_7FF50(mgr, 9) >= 4) {
        process_key(self, KEY(0x11c));
    }
    if (fn_1_7FF50(mgr, 0xd) >= 1) {
        process_key(self, KEY(0x128));
    }
    if (fn_1_7FF50(mgr, 0xb) >= 1) {
        process_key(self, KEY(0x138));
    }
    if (fn_1_7FF50(mgr, 0xc) >= 1) {
        process_key(self, KEY(0x144));
    }
    if (fn_1_7FF50(mgr, 0xe) >= 1) {
        process_key(self, KEY(0x14c));
    }

    if (!(guard(self, KEY(0x154)) && guard(self, KEY(0x168)))) {
        if (!(guard(self, KEY(0x17c)) && guard(self, KEY(0x190)))) {
            process_key(self, KEY(0x1a4));
        }
    }
    if (guard(self, KEY(0x1b4)) && !guard(self, KEY(0x1c4))) {
        process_key(self, KEY(0x1b4));
    }
    if (guard(self, KEY(0x1d0)) && !guard(self, KEY(0x1dc))) {
        process_key(self, KEY(0x1d0));
    }
    if (!(guard(self, KEY(0x1e8)) || guard(self, KEY(0x1fc)) || guard(self, KEY(0x210)) ||
          guard(self, KEY(0x224)) || guard(self, KEY(0x238)) || guard(self, KEY(0x24c)) ||
          guard(self, KEY(0x260)) || guard(self, KEY(0x274)) || guard(self, KEY(0x288)) ||
          guard(self, KEY(0x29c)) || guard(self, KEY(0x2b4)) || guard(self, KEY(0x2cc)) ||
          guard(self, KEY(0x2e4)))) {
        process_key(self, KEY(0x2fc));
    }
    if (!(guard(self, KEY(0x308)) || guard(self, KEY(0x310)) || guard(self, KEY(0x318)) ||
          guard(self, KEY(0x320)))) {
        process_key(self, KEY(0x328));
    }
    if (!guard(self, KEY(0x154))) {
        process_key(self, KEY(0x168));
    }
    if (!guard(self, KEY(0x168))) {
        process_key(self, KEY(0x338));
    }
    if (!guard(self, KEY(0x338))) {
        process_key(self, KEY(0x350));
        process_key(self, KEY(0x360));
    }
    if (!guard(self, KEY(0x17c))) {
        process_key(self, KEY(0x190));
    }
    if (!guard(self, KEY(0x190))) {
        process_key(self, KEY(0x378));
    }
    if (!guard(self, KEY(0x378))) {
        process_key(self, KEY(0x390));
        process_key(self, KEY(0x3a0));
    }
}
