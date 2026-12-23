// REL unit .text 0x1F6E48..0x1F6E88: creates the sprite group and
// initialises it from the given parameter block.
extern "C" {
void* fn_1_1F3164(void* pool);
int fn_1_1F689C(void* group, void* params);
}
extern void* lbl_1_bss_59A78[];

extern "C" int fn_1_1F6E48(void* pool, void* params) {
    lbl_1_bss_59A78[0] = fn_1_1F3164(pool);
    fn_1_1F689C(lbl_1_bss_59A78[0], params);
    return 1;
}
