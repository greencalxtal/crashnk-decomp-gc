// CRI default device registry: cvFsSetDefDev and the device add (.text 0x801A7F0C..0x801A8300).

struct CvDevEnt {  // 16 bytes
    void* obj;     // +0
    char name[12]; // +4
};
struct CvDbg {
    void (*fn)(void* ctx, const char* msg, int lvl);  // +0
    void* ctx;                                        // +4
    char pad8[0x138 - 8];                             // +8 path buffer
    char dflt[12];                                    // +0x138 default device name
    CvDevEnt devs[32];                                // +0x144
};
struct CvNode {  // the object the arg1 callback returns; +4 is its callback
    void* p0;
    void (*cb)(void (*)(void), void*);
};

extern "C" {
extern CvDbg lbl_8026D6A0;
extern char lbl_801E9F08[];
extern char lbl_801EA9E8[];
extern char lbl_801EAA10[];

unsigned long strlen(const char* s);
int strncmp(const char* a, const char* b, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);
void fn_801A82BC(void);

void cvFsSetDefDev(char* arg0) {
    if (arg0 == 0) {
        if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, lbl_801EA9E8, 0);
        return;
    }
    unsigned long n = strlen(arg0);
    if (n == 0) {
        lbl_8026D6A0.dflt[0] = 0;
        return;
    }
    for (unsigned long i = 0; i <= n; i++) {
        char c = arg0[i];
        if (c >= 0x61 && c <= 0x7A) arg0[i] = c - 0x20;
    }
    int i = 0;
    for (; i < 32; i++) {
        if (strncmp(arg0, lbl_8026D6A0.devs[i].name, n) == 0) break;
    }
    if (i < 32) {
        memcpy(lbl_8026D6A0.dflt, arg0, n + 1);
        return;
    }
    if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, lbl_801EAA10, 0);
}

void fn_801A8040(char* arg0, void* (*arg1)()) {
    if (arg0 == 0) {
        if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, lbl_801E9F08 + 0xB54, 0);
        return;
    }
    if (arg1 == 0) {
        if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, lbl_801E9F08 + 0xB78, 0);
        return;
    }
    unsigned long n = strlen(arg0);
    for (unsigned long i = 0; i <= n; i++) {
        char c = arg0[i];
        if (c >= 0x61 && c <= 0x7A) arg0[i] = c - 0x20;
    }
    void* obj = arg1();
    void* hit = 0;
    for (int i = 0; i < 32; i++) {
        if (strncmp(arg0, lbl_8026D6A0.devs[i].name, n) == 0) {
            hit = lbl_8026D6A0.devs[i].obj;
            break;
        }
    }
    if (hit == 0) {
        int k = 0;
        while (k < 32 && lbl_8026D6A0.devs[k].name[0] != 0) k++;
        if (k == 32) {
            obj = 0;
        } else {
            lbl_8026D6A0.devs[k].obj = obj;
            memcpy(lbl_8026D6A0.devs[k].name, arg0, n + 1);
        }
    }
    if (obj == 0) {
        if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, lbl_801E9F08 + 0xB9C, 0);
    } else {
        CvNode* o = (CvNode*)obj;
        if (o->cb) o->cb(fn_801A82BC, 0);
    }
}

void fn_801A82BC(void) {
    if (lbl_8026D6A0.fn) ((void (*)(void*))lbl_8026D6A0.fn)(lbl_8026D6A0.ctx);
}

}
