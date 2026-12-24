// cri unit .text 0x801DA980-0x801DAA44
// Appends one (a, b) entry to the record table, or reports through fn_801CFBFC when the state gates it.

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
void fn_801CD810(void* self, int idx, int slot, int* in);

int fn_801DA980(void* self, int slot, int a, int b) {
    if (fn_801CFB04(self) != 0) {
        return fn_801CFBFC(0, 0xFF000191u);
    }
    int cur = CRI_AT(int, self, 0x1cd0);
    unsigned char* base = CRI_AT(unsigned char*, self, 0x1cc8);
    if (cur == 8) {
        return fn_801CFBFC(self, 0xFF000602u);
    }
    int* e = (int*)(base + slot * 16);
    e[1] = a;
    e[2] = b;
    e[3] = 0;
    e[4] = 0;
    fn_801CD810(self, cur, slot, &e[1]);
    return 0;
}

}
