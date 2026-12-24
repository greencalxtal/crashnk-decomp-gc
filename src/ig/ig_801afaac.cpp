// ig unit .text 0x801AFAAC-0x801AFAF4
// fn_801AFAAC: clears the 0x22C-byte table lbl_80279540 and stores the
// two header words (+4 = 0, +8 = 8).

extern "C" {
void* memset(void*, int, unsigned long);
extern char lbl_80279540[];
}

extern "C" void fn_801AFAAC(void) {
    memset(lbl_80279540, 0, 0x22c);
    ((int*)lbl_80279540)[2] = 8;
    ((int*)lbl_80279540)[1] = 0;
}
