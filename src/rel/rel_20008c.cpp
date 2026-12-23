// REL unit .text 0x20008C-0x2002AC: fn_1_20008C, a 0x40-byte igObject
// subclass. Creates one, stores its vtable and zeroes the fields, reads a
// word at the offset the engine global lbl_802329D0+0x390 holds, then tears
// the members down (refcounted at +0x38/+0x20/+0x1C/+0x10/+0xC, counted array
// at +0x8) and deletes it. The vtable stores of the teardown are dead and dropped.
// shortcut: a failed allocation returns 0 where retail reads a word at address 0+off.

typedef signed int s32;

#define WRD(p, o) (*(s32*)((char*)(p) + (o)))
#define FLD(p, o) (*(char**)((char*)(p) + (o)))
#define RELEASE_REF(p) \
    do { if (p) { WRD(p, 4) -= 1; if (!(WRD(p, 4) & 0x7FFFFF)) fn_800590E4(p); } } while (0)

extern "C" {
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_1_data_2D3D0[];
extern char lbl_1_data_2D338[];
extern char* lbl_802329D0;
void* __nw__8igObjectFUlP12igMemoryPool(unsigned long size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
}

extern "C" void* fn_1_20008C(void) {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    char* result = 0;
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_1E2F8;
        WRD(obj, 0x8) = 0;
        *(void**)obj = lbl_80219D14;
        WRD(obj, 0xC) = 0;
        WRD(obj, 0x10) = 0;
        *(void**)obj = lbl_1_data_2D3D0;
        WRD(obj, 0x1C) = 0;
        WRD(obj, 0x20) = 0;
        *(void**)obj = lbl_1_data_2D338;
        WRD(obj, 0x38) = 0;

        result = *(char**)(obj + WRD(lbl_802329D0, 0x390));

        { char* t = FLD(obj, 0x38); RELEASE_REF(t); }
        { char* t = FLD(obj, 0x20); RELEASE_REF(t); }
        { char* t = FLD(obj, 0x1C); RELEASE_REF(t); }
        { char* t = FLD(obj, 0x10); RELEASE_REF(t); }
        { char* t = FLD(obj, 0xC); RELEASE_REF(t); }
        {
            char* t = FLD(obj, 0x8);
            if (t) {
                char* h = t - 8;
                s32 rc = WRD(t, -4) - 1;
                WRD(h, 4) = rc;
                if (rc == 0) fn_8006BD54(FLD(h, 0), h);
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
