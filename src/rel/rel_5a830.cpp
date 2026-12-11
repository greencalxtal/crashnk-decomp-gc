// REL unit .text 0x5A830..0x5A978 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): iterates the player list of
// lbl_1_bss_12C5C with fn_1_1B804 as the end sentinel and records the first
// node whose object (+0x14 == 0xE) has a sub-object matching the local
// player's u16 id and a set byte at +0x72. The bucket filter
// (flags at +0x10 / byte +0xC) is kept as retail lays it out.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_4E498(void*, void*, s32, s32);
void fn_1_1B804(void*, void*);
}

extern void* lbl_1_bss_12C5C;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

extern "C" void fn_1_5A830(void* self) {
    *(u32*)B(self, 0xC90) = 0;
    void* g = *(void**)&lbl_1_bss_12C5C;
    if (*(u32*)B(g, 0xB4) == 0) return;

    u32 buf[4];
    fn_1_4E498(buf, g, 8, 0xFF);
    u32 begin = buf[0];
    void* node = (void*)buf[1];
    u32 mask = buf[2];
    u8 want = *(u8*)B(buf, 0xC);
    u32 lim = mask + 0x10000;

    u32 out;
    for (;;) {
        fn_1_1B804(&out, (void*)begin);
        if (out == (u32)node) return;
        for (;;) {
            void* o = *(void**)((char*)node + 8);
            if (*(s32*)B(o, 0x14) == 0xE) {
                void* sub = *(void**)B(o, 8);
                void* scene = *(void**)B(self, 8);
                if (*(u16*)B(sub, 0x70) == *(u16*)B(scene, 8) &&
                    *(u8*)B(sub, 0x72) != 0) {
                    *(void**)B(self, 0xC90) = o;
                    return;
                }
            }
            node = *(void**)node;
            fn_1_1B804(&out, (void*)begin);
            if (out == (u32)node) break;
            if (lim == 0xFFFF) return;
            void* o2 = *(void**)((char*)node + 8);
            if ((mask & *(u32*)B(o2, 0x10)) != 0) return;
            if (want != *(u8*)B(o2, 0xC)) return;
            node = *(void**)node;
        }
    }
}
