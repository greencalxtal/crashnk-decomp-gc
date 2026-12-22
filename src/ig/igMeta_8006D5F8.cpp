// Engine unit .text 0x8006D5F8..0x8006D6A8:
// fn_8006D5F8 forwards the third argument to strlen;
// fn_8006D61C interns the 4-byte value at o+0xC through the lazily created
// table lbl_802333A8 (16-byte element via fn_80046988/fn_8004679C, lookup
// fn_800468DC) and stores the result in *out.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern void* lbl_802333A8;

int strlen(const char*);
void* fn_80046988(int);
void* fn_8004679C(void*);
void* fn_800468DC(void*, void*);

int fn_8006D5F8(void*, int, const char* s) {
    return strlen(s);
}

void fn_8006D61C(void** out, char* o) {
    void* v = *(void**)(o + 0xC);
    if (!v) {
        *out = 0;
        return;
    }
    if (!lbl_802333A8) {
        void* p = fn_80046988(16);
        if (p)
            p = fn_8004679C(p);
        lbl_802333A8 = p;
    }
    *out = fn_800468DC(lbl_802333A8, v);
}
}
