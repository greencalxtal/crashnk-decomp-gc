// main_rel unit .text 0x23A60-0x23B28: per-object wrappers around the four
// controller entries (auto/tu_023d30) and the memory card probe (tu_024020).
// Names are local placeholders.

typedef unsigned char u8;

extern "C" {
void* fn_1_23C64(void* entry);
void* fn_1_23F0C(void* unused, int i);
void fn_1_24020(u8* p);
void fn_1_2415C(void* p);

int fn_1_23A60(u8* self) {
    for (int i = 0; i < 4; i++) {
        if ((int)fn_1_23C64(fn_1_23F0C(self + 0x159, i)) == 2) {
            return 1;
        }
    }
    return 0;
}

void fn_1_23AC4(u8* self) {
    self[0x15A] = 1;
    fn_1_24020(self + 0x15C);
}

void fn_1_23AF0(u8* self) {
    fn_1_2415C(self + 0x15C);
    self[0x15A] = 0;
}
}
