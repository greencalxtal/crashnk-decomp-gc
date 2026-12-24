// CRI unit, DOL .text 0x801D1C8C..0x801D1D28: fn_801D1C8C (take the next ready
// frame slot). self+0xef8/0xefc receive two words of the returned frame.

#define FW(p, o) (*(int*)((char*)(p) + (o)))

extern "C" {
int fn_801D5CF8(void* self);
void* fn_801D5AE4(void* self, int* last);
void fn_801D1B58(void* self, void* slot, void** out);

int fn_801D1C8C(void* self, void** out) {
    if (fn_801D5CF8(self) == -1) {
        *out = 0;
        return 0;
    }
    int last;
    void* slot = fn_801D5AE4(self, &last);
    if (slot == 0) {
        *out = 0;
        return 0;
    }
    fn_801D1B58(self, slot, out);
    FW(self, 0xef8) = FW(*out, 0x14);
    FW(self, 0xefc) = FW(*out, 0x18);
    return 0;
}
}
