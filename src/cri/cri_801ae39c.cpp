// CRI SFX voice slots, channel teardown and the sound manager init
// (.text 0x801AE39C..0x801AE5C4).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// lbl_80277FBC is 16 channels of 0xE8 bytes; the manager at lbl_80276EE8
// holds the init count at +0 and the aligned buffer at +4.
extern "C" {
void MIXReleaseChannel(void* voice);
void AXFreeVoice(void* voice);
void fn_801AD840(void* h, int arg);
void fn_801AD9E0(void* h, int arg);
void fn_801ACD38(const char* msg);
void fn_801ACDA4(void);
void fn_801ACDC4(void);
void fn_801AE634(void** p);
void fn_801AE750(void);
void fn_801AE8BC(void);
void* memset(void* p, int v, unsigned long n);

extern char lbl_80277FBC[];
extern char lbl_80276EE8[];
}

extern "C" {

// Release the voice held in any channel slot (slot k at +8 + 4k).
void fn_801AE39C(void* voice) {
    for (int ch = 0; ch < 16; ch++) {
        char* c = lbl_80277FBC + ch * 0xE8;
        for (int k = 0; k < 2; k++) {
            void** slot = (void**)(c + 8 + 4 * k);
            if (*slot == voice) {
                MIXReleaseChannel(*slot);
                *slot = 0;
                return;
            }
        }
    }
}

// Shutdown: when the last user leaves, tear down every active channel.
void fn_801AE430(void) {
    int* cnt = (int*)lbl_80276EE8;
    if (--*cnt != 0) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        char* ch = lbl_80277FBC + i * 0xE8;
        if (*(unsigned char*)ch == 1) {
            fn_801AD840(ch, 0);
            fn_801AD9E0(ch, 0);
            signed char n = ch[2];
            for (int j = 0; j < n; j++) {
                char* e = ch + 4 * j;
                void* obj = *(void**)(e + 0x38);
                if (obj != 0) {
                    void** vt = *(void***)obj;
                    ((void (*)(void*))vt[3])(obj);
                }
                void* p10 = *(void**)(e + 0x10);
                if (p10 != 0) {
                    fn_801AE634((void**)p10);
                }
                fn_801ACDC4();
                void* v = *(void**)(e + 0x8);
                if (v != 0) {
                    MIXReleaseChannel(v);
                    AXFreeVoice(v);
                }
                fn_801ACDA4();
            }
            memset(ch, 0, 0xE8);
        }
    }
    memset(lbl_80277FBC, 0, 0xE80);
    fn_801AE750();
}

// Init: the first user sets up the channel table and the 32-byte aligned
// buffer after the header; every user bumps the count.
void fn_801AE550(void) {
    int* cnt = (int*)lbl_80276EE8;
    if (*cnt == 0) {
        fn_801AE8BC();
        memset(lbl_80277FBC, 0, 0xE80);
        unsigned long base = (unsigned long)lbl_80276EE8 + 0x94;
        *(unsigned long*)(lbl_80276EE8 + 4) = (base + 0x1F) & ~0x1FUL;
    }
    *cnt = *cnt + 1;
}

}
