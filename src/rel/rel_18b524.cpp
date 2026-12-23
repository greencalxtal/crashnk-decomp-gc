// REL unit .text 0x18B524-0x18B634 (fn_1_18B524): builds a temporary 0x2C-byte
// igObject (vtable 0x1E2F8 then 0x225AC), reads its dynamic-offset field,
// releases the object at +0x28 and the counted array at +0x08, destroys it.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and vtable
// stores; register allocation differs.
// shortcut: a failed allocation returns 0 (retail speculatively loads a stray
// word there); no caller reaches that path.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define REL(o) do { if (o) { S32(o, 4) -= 1; if (!(S32(o, 4) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" {
extern void* lbl_802329D0;
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_225AC[];
extern void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern void __ct__8igObjectFv(void* self);
extern void __dl__8igObjectFPv(void* self);
extern void fn_800590E4(void* obj);
extern void fn_8006BD54(void* block, void* chunk);
}

// Drops one reference of the counted array whose data starts at p (count at p-4,
// block header at p-8).
static void release_array(void* p) {
    if (p == 0) {
        return;
    }
    s32 n = S32(p, -4) - 1;
    S32(p, -4) = n;
    if (n == 0) {
        fn_8006BD54(PTR(p, -8), (u8*)p - 8);
    }
}

extern "C" void* fn_1_18B524(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    void* result = 0;
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        PTR(obj, 0x00) = lbl_1_data_1E2F8;
        U32(obj, 0x08) = 0;
        PTR(obj, 0x00) = lbl_1_data_225AC;
        U32(obj, 0x28) = 0;
    }
    void* G = lbl_802329D0;
    if (obj != 0) {
        result = PTR(obj, U32(G, 0x390));
        PTR(obj, 0x00) = lbl_1_data_225AC;
        REL(PTR(obj, 0x28));
        PTR(obj, 0x00) = lbl_1_data_1E2F8;
        release_array(PTR(obj, 0x08));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
