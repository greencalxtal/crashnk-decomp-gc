// CRI unit, DOL .text 0x801D5C08..0x801D5C5C: frame slot status changes.
extern "C" {
void fn_801D5C08(int* p) {
    if (p == 0) return;
    if (*p == 4) {
        *p = 3;
    } else {
        *p = 0;
    }
}

void fn_801D5C34(int* p) {
    if (p == 0) return;
    *p = 4;
}

void fn_801D5C48(int* p) {
    if (p == 0) return;
    *p = 2;
}
}
