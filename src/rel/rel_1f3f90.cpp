// REL unit .text 0x1F3F90..0x1F40A8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Fractional part of a 64-bit fixed-point value at self+0x20, scaled by
// 0.001 and clamped at zero, then handed to fn_1_1F4828 together with the
// object at self+0x10; when that object's +0x50 cursor is below its +0x0C
// limit, vtable slot +0x68 runs. The incoming 64-bit raw value is at
// argument+0x58. The float constants are retail .rodata values (0.001,
// 1000000, 0): lbl_1_rodata_17480/17484/17488.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

struct Obj {
    char pad[0x0C];
    unsigned int limit;    // 0x0C
    char pad2[0x40];
    unsigned int cursor;   // 0x50
};

struct VTable68 {
    char pad[0x68];
    void (*slot)(void* self);
};

extern "C" void fn_1_1F4828(void* self, float v);

extern "C" void fn_1_1F3F90(void* self, char* arg) {
    char* p = (char*)self;
    Obj* obj = *(Obj**)(p + 0x10);
    if (obj == 0) {
        return;
    }
    float f30 = (float)(*(long long*)(arg + 0x58));
    if (*(int*)(p + 0x20) == -1 && *(int*)(p + 0x24) == -1) {
        *(unsigned long long*)(p + 0x20) = (unsigned long long)f30;
    }
    float f1 = (float)(*(long long*)(p + 0x20));
    float f31 = 0.001f * ((f30 - f1) / 1000000.0f);
    if (!(f31 > 0.0f)) {
        f31 = 0.0f;
    }
    *(unsigned long long*)(p + 0x20) = (unsigned long long)f30;
    fn_1_1F4828(obj, f31);
    if (obj->cursor < obj->limit) {
        VTable68* vt = *(VTable68**)obj;
        vt->slot(obj);
    }
}
