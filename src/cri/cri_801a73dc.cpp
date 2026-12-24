// CRI file system wrappers (cvFs*), the debug callback and the device open
// (.text 0x801A73DC..0x801A7F0C). Flags: cflags_engine in configure.py (GC/2.7).

// {callback, context} of the debug/error print, and the device and handle tables
struct CvDev;
struct CvDevEnt {  // 16 bytes
    CvDev* obj;    // +0
    char name[12]; // +4
};
struct CvRec {     // 8 bytes: a handle record returned by fn_801A78A8
    CvDev* obj;    // +0
    void* h;       // +4 0 = free
};
struct CvDbg {
    void (*fn)(void* ctx, const char* msg, int lvl);  // +0
    void* ctx;                                        // +4
    void* pad8;                                       // +8
    char buf[0x12c];                                  // +0xC path buffer
    char dflt[12];                                    // +0x138 default device name
    CvDevEnt devs[32];                                // +0x144
    CvRec recs[40];                                   // +0x344
};

struct CvFsVt {
    void* p0[5];                                            // +0x00..0x10
    void (*Close)(void* self);                              // +0x14
    int (*Seek)(void* self, void* a, void* b);              // +0x18
    int (*Tell)(void* self);                                // +0x1C
    int (*ReqRd)(void* self, void* a, void* b);             // +0x20
    void* p24;                                              // +0x24
    void (*StopTr)(void* self);                             // +0x28
    int (*GetStat)(void* self);                             // +0x2C
};

struct CvFs {
    CvFsVt* vt;   // +0
    void* inner;  // +4
};

struct CvDev {
    char pad0[0x10];
    void* (*openFn)(char* path, void* a, void* b);  // +0x10
    char pad1[0x60 - 0x14];
    int (*probe)(void* a, int b, int c, int d);     // +0x60
};

struct CvObj {
    void (*fn)(CvObj* self);  // +0: the first word is the function
};

struct CvEnt {  // 16 bytes
    CvObj* obj;
    int a, b, c;
};

extern "C" {
extern CvDbg lbl_8026D6A0;
extern CvEnt lbl_8026D7E4[32];
extern char lbl_801E9F08[];
extern char lbl_801EA7C0[];
extern char lbl_801EA7DC[];
extern char lbl_801EA7F8[];
extern char lbl_801EA814[];
extern char lbl_801EA864[];
extern char lbl_801EA880[];
extern char lbl_801EA898[];
extern char lbl_801EA8B4[];
extern char lbl_801EA8CC[];
extern char lbl_801EA8E8[];
extern char lbl_801EA900[];
extern char lbl_801EA91C[];

int strncmp(const char* a, const char* b, unsigned long n);
unsigned long strlen(const char* s);
char* strcpy(char* d, const char* s);
void* memcpy(void* d, const void* s, unsigned long n);
int sprintf(char* d, const char* fmt, ...);
}

static void dbgMsg(const char* msg) {
    if (lbl_8026D6A0.fn) lbl_8026D6A0.fn(lbl_8026D6A0.ctx, msg, 0);
}

// the device whose name starts with `name` (the registry is searched by prefix)
static CvDev* findDev(const char* name) {
    unsigned long len = strlen(name);
    for (int i = 0; i < 32; i++) {
        if (strncmp(name, lbl_8026D6A0.devs[i].name, len) == 0) return lbl_8026D6A0.devs[i].obj;
    }
    return 0;
}

extern "C" {

void fn_801A749C(void) {
    for (int i = 0; i < 32; i++) {
        CvObj* o = lbl_8026D7E4[i].obj;
        if (o && o->fn) o->fn(o);
    }
}

int cvFsGetStat(CvFs* h) {
    if (!h) {
        dbgMsg(lbl_801EA7C0);
        return 3;
    }
    if (h->vt->GetStat) return h->vt->GetStat(h->inner);
    dbgMsg(lbl_801EA7DC);
    return 3;
}

void cvFsStopTr(CvFs* h) {
    if (!h) {
        dbgMsg(lbl_801EA7F8);
        return;
    }
    if (h->vt->StopTr) {
        h->vt->StopTr(h->inner);
        return;
    }
    dbgMsg(lbl_801EA814);
}

int cvFsReqRd(CvFs* h, void* a, void* b) {
    if (!h) {
        dbgMsg(lbl_801EA864);
        return 0;
    }
    if (h->vt->ReqRd) return h->vt->ReqRd(h->inner, a, b);
    dbgMsg(lbl_801EA880);
    return 0;
}

int cvFsSeek(CvFs* h, void* a, void* b) {
    if (!h) {
        dbgMsg(lbl_801EA898);
        return 0;
    }
    if (h->vt->Seek) return h->vt->Seek(h->inner, a, b);
    dbgMsg(lbl_801EA8B4);
    return 0;
}

int cvFsTell(CvFs* h) {
    if (!h) {
        dbgMsg(lbl_801EA8CC);
        return 0;
    }
    if (h->vt->Tell) return h->vt->Tell(h->inner);
    dbgMsg(lbl_801EA8E8);
    return 0;
}

void cvFsClose(CvFs* h) {
    if (!h) {
        dbgMsg(lbl_801EA900);
        return;
    }
    if (h->vt->Close) {
        h->vt->Close(h->inner);
        h->inner = 0;
        h->vt = 0;
        return;
    }
    dbgMsg(lbl_801EA91C);
}

// open "dev:path" (or "path" on the default device): returns the free record or 0
CvRec* fn_801A78A8(const char* P, void* a, void* b) {
    char rest[0x12c];  // the path after the device name
    char dev[300];     // the device name, upper case

    if (!P) {
        dbgMsg(lbl_801E9F08 + 0xa2c);
        return 0;
    }

    int k = 0;
    while (k < 297) {
        char c = P[k];
        if (c == ':' || c == 0) break;
        dev[k++] = c;
    }
    if (P[k] == 0) {
        dev[k] = 0;
        memcpy(rest, dev, strlen(dev) + 1);
        dev[0] = 0;
    } else {
        dev[k] = 0;
        if (++k == 2) {  // a one-letter drive is not a device name
            k = 0;
            dev[0] = 0;
        }
        int t = 0;
        if (k < 0x129) {
            for (; t < 0x129 - k; t++) {
                char c = P[k + t];
                if (!c) break;
                rest[t] = c;
            }
        }
        rest[t] = 0;
        unsigned long len = strlen(dev);
        for (unsigned long i = 0; i <= len; i++) {
            char c = dev[i];
            if (c >= 'a' && c <= 'z') dev[i] = c - 0x20;
        }
    }
    if (rest[0] == 0) {
        dbgMsg(lbl_801E9F08 + 0xa2c);
        return 0;
    }

    CvRec* r = 0;
    for (int m = 0; m < 40; m++) {
        if (!lbl_8026D6A0.recs[m].h) {
            r = &lbl_8026D6A0.recs[m];
            break;
        }
    }
    if (!r) {
        dbgMsg(lbl_801E9F08 + 0xa4c);
        return 0;
    }

    CvDev* obj = 0;
    if (dev[0] == 0 && lbl_8026D6A0.dflt[0]) {
        memcpy(dev, lbl_8026D6A0.dflt, strlen(lbl_8026D6A0.dflt) + 1);
    }
    if (dev[0] != 0) {
        obj = findDev(dev);
        if (obj) {
            int r1 = obj->probe ? obj->probe(0, 0x64, 0, 0) : 0;
            if (r1 == 1) {
                strcpy(lbl_8026D6A0.buf, rest);
                sprintf(rest, lbl_801E9F08 + 0x34, dev, lbl_8026D6A0.buf);
            }
        }
        obj = findDev(dev);
        if (!obj) {
            if (lbl_8026D6A0.dflt[0]) {
                memcpy(dev, lbl_8026D6A0.dflt, strlen(lbl_8026D6A0.dflt) + 1);
            } else {
                dev[0] = 0;
            }
            obj = findDev(dev);
            if (obj) strcpy(rest, P);
        }
    }

    r->obj = obj;
    if (!obj) {
        r->h = 0;
        r->obj = 0;
        dbgMsg(lbl_801E9F08 + 0xa90);
        return 0;
    }
    if (!obj->openFn) {
        r->h = 0;
        r->obj = 0;
        dbgMsg(lbl_801E9F08 + 0xab0);
        return 0;
    }
    r->h = obj->openFn(rest, a, b);
    if (!r->h) {
        r->h = 0;
        r->obj = 0;
        dbgMsg(lbl_801E9F08 + 0xac8);
        return 0;
    }
    return r;
}
}
