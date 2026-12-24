// cri unit .text 0x8019E508-0x8019E67C
// CRI error reporting: keep the message, call the user handler, print it.

#pragma optimize_for_size off

extern "C" {
void* memset(void* dst, int c, unsigned long n);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strncat(char* dst, const char* src, unsigned long n);
void fn_801ABF68(const char* fmt, ...);

struct CriErr {
    void (*cb)(void*, char*);
    void* obj;
    char digits[0x20];
    char msg[0x100];
};
extern CriErr lbl_80261728;

void fn_8019E508(const char* msg, const char* name) {
    strncpy(lbl_80261728.msg, msg, 0xFF);
    strncat(lbl_80261728.msg, name, 0xFF);
    if (lbl_80261728.cb != 0) {
        lbl_80261728.cb(lbl_80261728.obj, lbl_80261728.msg);
    }
    fn_801ABF68(lbl_80261728.msg);
}

void fn_8019E588(const char* msg) {
    strncpy(lbl_80261728.msg, msg, 0xFF);
    if (lbl_80261728.cb != 0) {
        lbl_80261728.cb(lbl_80261728.obj, lbl_80261728.msg);
    }
    fn_801ABF68(lbl_80261728.msg);
}

void fn_8019E5EC(void) {
    memset(lbl_80261728.msg, 0, 0x100);
    lbl_80261728.cb = 0;
    lbl_80261728.obj = 0;
}

void fn_8019E634(void) {
    memset(lbl_80261728.msg, 0, 0x100);
    lbl_80261728.cb = 0;
    lbl_80261728.obj = 0;
}
}
