// REL unit .text 0x22E5C4..0x22E6B4: a probe of the class layout (retail
// fn_1_22E5C4, 1 function). Allocates a temporary igObject (0x2C bytes), runs
// its constructor, reads the word at obj + ctx->0x390 (per-engine offset) and
// deletes the object again. Returns that word.
// Retail reads the word before the null test; with a null allocation this
// returns 0 here instead of reading low memory.
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;
typedef unsigned int u32;

struct Ref {
    u8 _00[4];
    int rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* obj);
extern u8 lbl_801FEB08[];          // vtables (addresses)
extern u8 lbl_1_data_2A2D0[];
extern u8 lbl_1_data_3393C[];
extern u8 lbl_1_data_33A30[];
extern void* lbl_802329D0;         // engine context (pointer)
}

static void release(void* p) {
    Ref* r = (Ref*)p;
    r->rc -= 1;
    if (((u32)r->rc & 0x007FFFFFu) == 0) {
        fn_800590E4(p);
    }
}

extern "C" void* fn_1_22E5C4() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_801FEB08;
        *(void**)obj = (void*)lbl_1_data_2A2D0;
        *(void**)obj = (void*)lbl_1_data_3393C;
        *(void**)((u8*)obj + 0xC) = 0;
        *(void**)obj = (void*)lbl_1_data_33A30;
    }
    void* r30 = 0;
    if (obj) {
        u32 off = *(u32*)((u8*)lbl_802329D0 + 0x390);
        r30 = *(void**)((u8*)obj + off);
    }
    if (obj) {
        *(void**)obj = (void*)lbl_1_data_33A30;
        *(void**)obj = (void*)lbl_1_data_3393C;
        void* child = *(void**)((u8*)obj + 0xC);
        if (child) {
            release(child);
        }
        __dl__8igObjectFPv(obj);
    }
    return r30;
}
