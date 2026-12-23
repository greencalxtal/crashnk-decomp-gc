// REL unit .text 0x1F7C24..0x1F7C8C: creates a 0x10-byte object, reads the
// word the engine global points at (+0x390) and deletes the object again.

typedef unsigned long u32;

struct Global {
    char pad0[0x390];
    u32 offset;    // 0x390
};

extern "C" {
extern void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern void __ct__8igObjectFv(void* self);
extern void __dl__8igObjectFPv(void* obj);
extern char lbl_1_data_2C16C[];
extern Global* lbl_802329D0;

u32 fn_1_1F7C24() {
    char* o = (char*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        *(void**)o = lbl_1_data_2C16C;
    }
    u32 result = *(u32*)(o + lbl_802329D0->offset);
    __dl__8igObjectFPv(o);
    return result;
}
}
