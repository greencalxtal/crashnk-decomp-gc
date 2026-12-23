// REL unit .text 0x18EEA0..0x18EF30 (Level data and scene object classes):
// fn_1_18EEA0 creates a 0x24-byte igObject with vtable lbl_21DC8, reads the
// field at obj + (*lbl_802329D0)->0x390, destroys the object again and returns
// that field. EQUIVALENT, not matching: same calls and offsets; the frame and
// register allocation differ.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_data_21DC8[];
extern void* lbl_802329D0;
extern void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern void __ct__8igObjectFv(void* self);
extern void __dl__8igObjectFPv(void* self);
}

extern "C" void* fn_1_18EEA0(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_1_data_21DC8;
    }
    u32 off = *(u32*)((u8*)lbl_802329D0 + 0x390);
    void* r = *(void**)((u8*)obj + off);
    __dl__8igObjectFPv(obj);
    return r;
}
