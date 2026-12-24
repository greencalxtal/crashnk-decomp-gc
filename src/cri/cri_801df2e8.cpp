// cri unit .text 0x801DF2E8-0x801DF448: getter/setter pairs for the three
// cached words at lbl_80294858 (idx 5), lbl_8029485C (idx 6) and
// lbl_80294860 (idx 2).

extern "C" {
void fn_801ABC4C(int idx, int v);
int fn_801ABD94(int idx, int a, int b);
void fn_801ABA98(int idx, void* self, int a, int b);
}

extern int lbl_80294858;
extern int lbl_8029485C;
extern int lbl_80294860;

extern "C" void fn_801DF2E8(void) {
    fn_801ABC4C(5, lbl_80294858);
}

extern "C" void fn_801DF318(int a, int b) {
    lbl_80294858 = fn_801ABD94(5, a, b);
}

extern "C" void fn_801DF34C(void) {
    fn_801ABC4C(6, lbl_8029485C);
}

extern "C" void fn_801DF37C(int a, int b) {
    lbl_8029485C = fn_801ABD94(6, a, b);
}

extern "C" void fn_801DF3B0(void) {
    fn_801ABC4C(2, lbl_80294860);
}

extern "C" void fn_801DF3E0(void* self, int a, int b) {
    fn_801ABA98(2, self, a, b);
    lbl_80294860 = (int)self;
}
