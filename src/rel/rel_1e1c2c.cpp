// REL unit .text 0x1E1C2C..0x1E1E3C: lazily built table (fn_1_1E1C2C) and an
// object create/read/destroy helper (fn_1_1E1C88).
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
extern u8 lbl_1_data_292E0[];
extern void* lbl_1_bss_557E8;
extern void* lbl_802329D0;
extern u8 lbl_1_data_1E2F8[];
extern u8 lbl_1_data_299D4[];
extern u8 lbl_8021EB20[];
extern u8 lbl_1_data_29BB8[];
u32 fn_80054328(void* a, void* b, void* c, s32 n);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* chunk);
void fn_800590E4(void* p);
}

static inline void igRelease(void* p) {
    if (p) {
        u32* rc = (u32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

extern "C" void* fn_1_1E1C2C() {
    if (lbl_1_bss_557E8 == 0) {
        lbl_1_bss_557E8 = (void*)fn_80054328(lbl_1_data_292E0 + 0xF4, lbl_1_data_292E0 + 0xDC,
                                            lbl_1_data_292E0 + 0xE8, 3);
    }
    return lbl_1_bss_557E8;
}

extern "C" void* fn_1_1E1C88() {
    u8* obj = (u8*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        // inlined base-class constructors: the last vtable store wins
        *(void**)obj = (void*)lbl_1_data_1E2F8;
        *(s32*)(obj + 8) = 0;
        *(void**)obj = (void*)lbl_1_data_299D4;
        *(s32*)(obj + 0x14) = 0;
        *(void**)obj = (void*)lbl_8021EB20;
        *(s32*)(obj + 0x1C) = 0;
        *(s32*)(obj + 0x20) = 0;
        *(void**)obj = (void*)lbl_1_data_29BB8;
    }

    void* g = lbl_802329D0;
    s32 off = *(s32*)((u8*)g + 0x390);
    // shortcut: retail reads obj+off before its null check; nw never returns null
    void* r30 = obj ? *(void**)(obj + off) : 0;

    if (obj) {
        *(void**)obj = (void*)lbl_1_data_29BB8;
        *(void**)obj = (void*)lbl_8021EB20;
        igRelease(*(void**)(obj + 0x20));
        igRelease(*(void**)(obj + 0x1C));
        *(void**)obj = (void*)lbl_1_data_299D4;
        igRelease(*(void**)(obj + 0x14));
        *(void**)obj = (void*)lbl_1_data_1E2F8;
        void* arr = *(void**)(obj + 8);
        if (arr) {
            u8* hdr = (u8*)arr - 8;
            s32 cnt = *(s32*)(hdr + 4) - 1;
            *(s32*)(hdr + 4) = cnt;
            if (cnt == 0) fn_8006BD54(*(void**)hdr, hdr);
        }
        __dl__8igObjectFPv(obj);
    }
    return r30;
}
