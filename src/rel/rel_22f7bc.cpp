// main_rel unit .text 0x22F7BC-0x22F7FC: vvStencilShadowShader field init hook.

struct MetaSlots {
    unsigned char pad0[0x3C];
    void* hook;   // 0x3C
};

extern "C" {
extern MetaSlots* lbl_1_bss_60E40;
void fn_1_22F7FC();
void fn_1_22F868();
// Retail leaves the meta object in r4 for the callee.
void fn_80056B24(void (*callback)(), void* object);

void fn_1_22F7BC() {
    MetaSlots* meta = lbl_1_bss_60E40;
    meta->hook = (void*)fn_1_22F7FC;
    fn_80056B24(fn_1_22F868, meta);
}
}
