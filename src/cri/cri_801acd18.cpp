// CRI small helpers: the error log at lbl_80276DE0 and two no-argument
// accessors (.text 0x801ACD18..0x801ACD90).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// fn_801ACD18 returns with cr0 = compare(0, 0x28) and no r3; no caller in
// this range reads it, so it is a plain void function here.
extern "C" {
char* strncpy(char* dst, const char* src, unsigned long n);

struct ErrLog {
    void (*func)(void* obj, const char* msg);   // +0x00
    void* obj;                                  // +0x04
    char msg[0x100];                            // +0x08
};

extern ErrLog lbl_80276DE0;
extern char lbl_8022D6E0[];

void fn_801ACD18(void) {
}

void* fn_801ACD24(void) {
    return lbl_8022D6E0;
}

// Copies msg into the log buffer and reports it through the hook.
void fn_801ACD38(const char* msg) {
    strncpy(lbl_80276DE0.msg, msg, 0xFF);
    if (lbl_80276DE0.func)
        lbl_80276DE0.func(lbl_80276DE0.obj, lbl_80276DE0.msg);
}
}
