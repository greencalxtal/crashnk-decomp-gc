// REL unit .text 0x18A538-0x18A790: fn_1_18A538 (registers a five-entry name
// table on the class metaobject) and fn_1_18A604 (builds a temporary igObject,
// reads its dynamic-offset field and destroys it).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and vtable
// stores; register allocation differs.
// shortcut: fn_1_18A604 with a failed allocation returns 0 (retail speculatively
// loads a stray word there); no caller reaches that path.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define REL(o) do { if (o) { S32(o, 4) -= 1; if (!(S32(o, 4) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" {
extern void* lbl_1_bss_4A07C;
extern void* lbl_1_bss_4A050;
extern void* lbl_802329D0;
extern u8 lbl_1_data_20160[];
extern char lbl_1_data_22F58[];
extern void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern void __ct__8igObjectFv(void* self);
extern void __dl__8igObjectFPv(void* self);
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, const char* name, s32 count);
extern void* fn_80056674(void* meta, s32 index);
extern void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
extern void* fn_800575B0(void* arg);
extern void fn_800590E4(void* obj);
}

extern "C" void fn_1_18A538(void) {
    void* meta = lbl_1_bss_4A07C;
    u8* base = lbl_1_data_20160;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x4A4), 1);
    void* obj = fn_80056674(meta, count);
    if (lbl_1_bss_4A050 == 0) {
        lbl_1_bss_4A050 = fn_800575B0(PTR(lbl_802329D0, 0x34));
    }
    PTR(obj, 0x38) = lbl_1_bss_4A050;
    U8(obj, 0x34) = 1;
    fn_80056738(meta, base + 0x4A8, base + 0x4AC, base + 0x4B0, count);
}

extern "C" void* fn_1_18A604(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    void* result = 0;
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        PTR(obj, 0x00) = lbl_1_data_22F58;
        U32(obj, 0x08) = 0;
        U32(obj, 0x0C) = 0;
        U32(obj, 0x10) = 0;
        U32(obj, 0x14) = 0;
        U32(obj, 0x18) = 0;
    }
    void* G = lbl_802329D0;
    if (obj != 0) {
        result = PTR(obj, U32(G, 0x390));
        PTR(obj, 0x00) = lbl_1_data_22F58;
        REL(PTR(obj, 0x18));
        REL(PTR(obj, 0x14));
        REL(PTR(obj, 0x10));
        REL(PTR(obj, 0x0C));
        REL(PTR(obj, 0x08));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
