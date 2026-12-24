// CRI SFX stream table setup, the ARAM-table entry claims and the
// 0x44-byte entry table (.text 0x801AF8FC..0x801AFAA8).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
extern "C" {
void* memset(void* p, int v, unsigned long n);
void* fn_801AB114(const void* in, const char* name, const char* name2, void* out);

extern char lbl_80279498[];
extern char lbl_80279540[];
extern const char lbl_801EB728[];

void fn_801AF8FC(void) {
    memset(lbl_80279498, 0, 0xA8);
    ((int*)lbl_80279498)[1] = 8;
}

// Set up a stream: a/b are the two-word pair looked up by tag, filling the
// two table entries; a == 0 marks both as absent.
void fn_801AF93C(char* p, int a, int b) {
    const char* tbl = lbl_801EB728;
    *(int*)(p + 0x8) = 1;
    *(int*)(p + 0xC) = a;
    *(int*)(p + 0x10) = b;
    if (a != 0) {
        int in[2] = {a, b};
        int out[2];
        fn_801AB114(in, tbl + 0x98, tbl + 0x60, out);
        *(int*)(p + 0x18) = 1;
        *(int*)(p + 0x1C) = out[0];
        *(int*)(p + 0x20) = out[1];
        fn_801AB114(in, tbl + 0xA0, tbl + 0x60, out);
        *(int*)(p + 0x28) = 1;
        *(int*)(p + 0x2C) = out[0];
        *(int*)(p + 0x30) = out[1];
    } else {
        *(int*)(p + 0x18) = 1;
        *(int*)(p + 0x1C) = 0;
        *(int*)(p + 0x20) = 0;
        *(int*)(p + 0x28) = 1;
        *(int*)(p + 0x2C) = 0;
        *(int*)(p + 0x30) = 0;
    }
}

// Release a lbl_80279540 entry and drop the live count.
void fn_801AFA14(char* p) {
    if (p == 0) {
        return;
    }
    *(int*)p = 0;
    int* live = (int*)lbl_80279540;
    *live = *live - 1;
}

// Claim the first free 0x44-byte entry (count at +8, entries from +0xC).
void* fn_801AFA38(void) {
    int* base = (int*)lbl_80279540;
    int count = base[2];
    char* e = lbl_80279540 + 0xC;
    int i;
    for (i = 0; i < count; i++, e += 0x44) {
        if (*(int*)e == 0) {
            break;
        }
    }
    if (i == count) {
        return 0;
    }
    float f = *(const float*)lbl_801EB728;
    *(float*)(e + 0x3C) = f;
    *(float*)(e + 0x40) = f;
    base[0] = base[0] + 1;
    *(int*)e = 1;
    return e;
}

}
