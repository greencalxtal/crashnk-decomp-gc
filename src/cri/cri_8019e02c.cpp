// cri unit .text 0x8019E02C-0x8019E508
// Appends two numbers to a message. Retail bugs kept: the digits are written raw into
// the output (not to the scratch buffer that is then reversed), and the second
// call gets sizeof(pointer) as the buffer size.

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
unsigned long strlen(const char* s);
char* strncat(char* dst, const char* src, unsigned long n);
extern char lbl_80261730[];
}

static inline void append(int val, char* out, int n) {
    int i;
    for (i = 0; i < 32; i++) {
        out[i] = val % 10;
        val /= 10;
        if (val == 0) {
            out[i] = 0;
            break;
        }
    }
    int len = strlen(lbl_80261730);
    if (len >= n - 1) {
        len = n - 1;
    }
    for (i = 0; i < len; i++) {
        out[i] = lbl_80261730[len - 1 - i];
    }
    out[i] = 0;
}

extern "C" {
void fn_8019E02C(int a, int b, char* out, int n) {
    append(a, out, n);
    strncat(out, " ", n - strlen(out) - 1);
    int rest = sizeof(char*) - strlen(out);
    append(b, out + strlen(out), rest);
}
}
