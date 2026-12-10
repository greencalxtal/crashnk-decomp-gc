// Engine unit .text 0x80070824..0x80070994: four lazy meta-object builders.
// Each returns the class meta object, building it through fn_80054328 from a
// table base (field slots, names, creators, count) on first use.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern char lbl_801FD368[];
extern char lbl_801FD390[];
extern char lbl_801FD3D0[];
extern char lbl_801FD400[];
extern void* lbl_80233CD8;
extern void* lbl_80233CE0;
extern void* lbl_80233CE8;
extern void* lbl_80233CF0;
void* fn_80054328(void* creators, void* names, void* slots, int count);
}

extern "C" void* fn_80070824() {
    char* base = lbl_801FD368;
    if (!lbl_80233CD8)
        lbl_80233CD8 = fn_80054328(base + 0x20, base + 0x10, base + 0x18, 2);
    return lbl_80233CD8;
}

extern "C" void* fn_80070880() {
    char* base = lbl_801FD390;
    if (!lbl_80233CE0)
        lbl_80233CE0 = fn_80054328(base + 0x38, base + 0x20, base + 0x2C, 3);
    return lbl_80233CE0;
}

extern "C" void* fn_800708DC() {
    char* base2 = lbl_801FD3D0;
    if (!lbl_80233CE8)
        lbl_80233CE8 = fn_80054328(base2 + 0x28, base2 + 0x18, base2 + 0x20, 2);
    return lbl_80233CE8;
}

extern "C" void* fn_80070938() {
    char* base3 = lbl_801FD400;
    if (!lbl_80233CF0)
        lbl_80233CF0 = fn_80054328(base3 + 0x60, base3 + 0x30, base3 + 0x48, 6);
    return lbl_80233CF0;
}
