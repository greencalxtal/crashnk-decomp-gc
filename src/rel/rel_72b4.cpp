// REL unit .text 0x72B4..0x73CC (inside auto/tu_007164): walks the 0xFA
// 0x60-byte slots, dispatches every idle (0x4C == 0) slot in state 2..8 to its
// handler (marking it active) and resets the 0x5DD0 flag.

extern "C" {
void fn_1_7A80(char*, char*);
void fn_1_7CD8(char*, char*);
void fn_1_7F9C(char*, char*);
void fn_1_80F0(char*, char*);
void fn_1_8204(char*, char*);
void fn_1_8324(char*, char*);
void fn_1_8404(char*, char*);

void fn_1_72B4(char* self) {
    for (int i = 0; i < 0xFA; i++) {
        char* e = self + i * 0x60 + 8;
        if (*(int*)(e + 0x4C) != 0)
            continue;
        int t = *(int*)(e + 0x48);
        if (!(t >= 2 && t < 9))
            continue;
        *(int*)(e + 0x4C) = 1;
        switch (t) {
        case 2:
            fn_1_7A80(self, e);
            break;
        case 3:
            fn_1_7CD8(self, e);
            break;
        case 4:
            fn_1_7F9C(self, e);
            break;
        case 5:
            fn_1_80F0(self, e);
            break;
        case 6:
            fn_1_8204(self, e);
            break;
        case 7:
            fn_1_8404(self, e);
            break;
        case 8:
            fn_1_8324(self, e);
            break;
        default:
            *(int*)(e + 0x4C) = 4;
            break;
        }
    }
    *(unsigned char*)(self + 0x5DD0) = 0;
}
}
