// CRI unit, DOL .text 0x801D7CC4..0x801D7E0C: run the stream state machine,
// test whether every player (lbl_80280C3C+0x204) has finished its step.

#define FI(p, o) (*(int*)((char*)(p) + (o)))

extern "C" {
extern char lbl_80280C3C[];
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
void fn_801D7A64(void* self);

int fn_801D7CC4(void* self) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000138);
    FI(self, 0x44) = 1;
    fn_801D7A64(self);
    return 0;
}
}

static inline int is_done(void* p) {
    if ((unsigned)(FI(p, 0x48) - 1) > 3u) return 1;
    if (FI(p, 0x44) != 0) return 0;
    return 1;
}

extern "C" {
int fn_801D7D20(void) {
    void** tab = (void**)(lbl_80280C3C + 0x204);
    for (int i = 0; i < 8; i++) {
        if (tab[i] != 0 && !is_done(tab[i])) return 0;
    }
    return 1;
}

int fn_801D7DE4(void* p) {
    if ((unsigned)(FI(p, 0x48) - 1) > 3u) return 1;
    int done = FI(p, 0x44) == 0;
    return done;
}
}
