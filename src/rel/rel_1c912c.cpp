// REL unit .text 0x1C912C..0x1C93F0: releases the four objects of one engine
// manager (fn_1_1C912C, 0x2C4 bytes). Each slot holds an object whose
// destructor chain (three base vtables at +8) releases a kind-tagged
// sub-object at +4 through one of three functions, clears the object and
// deletes it.
//
// Carved from auto/tu_1c858c.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_1c858c.s); names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
extern char lbl_1_bss_4F1B8[];
extern char lbl_1_data_24B44[];
extern char lbl_1_data_24B34[];
extern char lbl_1_data_24B28[];
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
}

// The object's layout as read by the retail destructor chain.
struct SlotObj {
    void* _00; // 0x00
    void* _04; // 0x04 kind-tagged sub-object
    void* _08; // 0x08 vptr
    s32 _0C;   // 0x0C kind
};

// Inlined destructor chain plus delete.
static inline void destroySlot(SlotObj* o) {
    if (o == 0)
        return;
    o->_08 = lbl_1_data_24B44;
    o->_08 = lbl_1_data_24B34;
    o->_08 = lbl_1_data_24B28;
    if (o->_04) {
        switch (o->_0C) {
        case 0:
            fn_1_1B8DCC(o->_04);
            break;
        case 1:
            fn_1_1B8E20(o->_04);
            break;
        case 2:
            fn_1_1B8EB8(o->_04);
            break;
        }
        o->_04 = 0;
    }
    o->_00 = 0;
    fn_1_1B8DCC(o);
}

extern "C" void fn_1_1C912C() {
    char* base = lbl_1_bss_4F1B8;
    SlotObj* o;
    o = *(SlotObj**)(base + 0x5F4);
    destroySlot(o);
    *(void**)(base + 0x5F4) = 0;
    o = *(SlotObj**)(base + 0x5F8);
    destroySlot(o);
    *(void**)(base + 0x5F8) = 0;
    o = *(SlotObj**)(base + 0x5FC);
    destroySlot(o);
    *(void**)(base + 0x5F8) = 0; // retail clears 5F8 again, not 5FC
    o = *(SlotObj**)(base + 0x600);
    destroySlot(o);
    *(void**)(base + 0x600) = 0;
}
