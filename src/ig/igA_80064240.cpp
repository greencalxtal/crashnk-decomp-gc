// Engine unit .text 0x80064240..0x800649A4: the engine report/print service
// (9 functions). fn_80064240 registers the report meta object; fn_800643C8,
// fn_80064468 and fn_80064508 are the va-list forwarders (modes 4/1/2);
// fn_800645A8 prints one report (level prefix + message + stack-trace note);
// fn_800646C0 formats into a 0x1000 buffer and hands it to the sink;
// fn_80064748 reads the report level from the engine configuration;
// fn_800648C8 installs the sink; fn_800648F4 looks an instance up by name.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"
#include "sdk/msl/stdarg.h"

extern "C" {
extern void* lbl_80233970;
extern void* lbl_80233968;
extern void* lbl_80232F98;
extern void* lbl_80233B00;
extern void* lbl_80232BB4;
extern char* lbl_801FC674;
extern igU8 lbl_80233988;
extern igU8 lbl_801FBB9C;
extern igU32 lbl_801FBAF8;
extern igS32 (*lbl_801FBB98)(igS32, char*);
extern char lbl_801FB9D0[];
extern char lbl_801E6660[];

void* fn_80056B18(void* reg);
void fn_800566BC(void* reg, char* name, igS32 n);
void* fn_80056674(void* reg, void* idx);
void* fn_800575B0(void* arg);
void fn_8001F2FC(void* obj, igS32 n);
void fn_80056738(void* reg, char* a, char* b, char* c, void* idx);
void fn_800627B4(void* cfg, igS32 n, char* name, char* value, igS32 a, igS32 b);
igU32 fn_80062194(void* cfg, igS32 n, char* name, void* out, char* def, igS32 a);
void fn_8005E37C(char* fmt, ...);
void fn_8005E220(char* fmt, ...);
void fn_8005E4F8();
void fn_8005E548();
void* fn_8005BF04(void* table, void* key, char* name);
igObject* fn_80064B80(void* self);
igS32 vsnprintf(char* buf, igU32 size, const char* fmt, va_list args);
igS32 fn_800646C0(igS32 mode, const char* fmt, va_list args);
igS32 strcmp(const char* a, const char* b);
void* fn_8006AF4C(void* pool);
}

// Registration entry returned by fn_80056674.
struct Reg : igObject {
    igU8 _08[0x34 - 0x08];
    igU8 b34;        // 0x34
    igU8 _35[3];
    void* p38;       // 0x38
};

struct CfgHandle {
    void* vt;        // 0
    igU32 refCount;  // 4
    char* str8;      // 8
};

extern "C" void fn_80064240() {
    char* base = lbl_801FB9D0;
    void* reg = lbl_80233970;
    void* idx = fn_80056B18(reg);
    fn_800566BC(reg, base + 0x1C, 5);
    Reg* o = (Reg*)fn_80056674(reg, idx);
    if (!lbl_80233968)
        lbl_80233968 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80233968;
    o->b34 = 1;

    o = (Reg*)fn_80056674(reg, (char*)idx + 1);
    if (!lbl_80232F98)
        lbl_80232F98 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80232F98;
    o->b34 = 1;

    o = (Reg*)fn_80056674(reg, (char*)idx + 2);
    if (!lbl_80233B00)
        lbl_80233B00 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80233B00;
    o->b34 = 1;

    o = (Reg*)fn_80056674(reg, (char*)idx + 4);
    fn_8001F2FC(o, 1);
    fn_80056738(reg, base + 0x8C, base + 0xA0, base + 0xB4, idx);
}

extern "C" igS32 fn_800643C8(char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return fn_800646C0(4, fmt, ap);
}

extern "C" igS32 fn_80064468(char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return fn_800646C0(1, fmt, ap);
}

extern "C" igS32 fn_80064508(char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return fn_800646C0(2, fmt, ap);
}

extern "C" igS32 fn_800645A8(igS32 id, char* message) {
    char* base = (char*)&lbl_801FBAF8;
    char* msg;
    if (id > (igS32)lbl_801FBAF8)
        return 0;
    switch (id) {
    case 0: msg = base + 0xC; break;
    case 1: msg = base + 0x1C; break;
    case 2: msg = base + 0x24; break;
    case 3: msg = base + 0x2C; break;
    case 4: msg = base + 0x38; break;
    case 5: msg = base + 0x40; break;
    case 6: msg = base + 0x48; break;
    default: msg = base + 4; break;
    }
    if (id <= 3) {
        fn_8005E37C(base + 0x50, msg, message);
        fn_8005E548();
    } else {
        fn_8005E220(base + 0x50, msg, message);
        fn_8005E4F8();
        return 0;
    }
    fn_8005E37C(base + 0x58);
    fn_8005E548();
    if (lbl_801FBB9C && (id == 0 || id == 1))
        return 1;
    return 0;
}

extern "C" igS32 fn_800646C0(igS32 mode, const char* fmt, va_list args) {
    char buf[0x1000];
    if (!lbl_801FBB98)
        return 0;
    igS32 n = vsnprintf(buf, 0x1000, fmt, args);
    if (n < 0 || n >= 0x1000)
        buf[0xFFF] = 0;
    return lbl_801FBB98(mode, buf);
}

extern "C" void fn_80064748() {
    lbl_80233988 = 1;
    char* base = (char*)&lbl_801FBAF8;
    void* cfg = lbl_802329D0->_38;
    if (!cfg)
        return;
    fn_800627B4(cfg, 2, base + 0xA8, base + 0xA4, 1, 0);
    CfgHandle* h = (CfgHandle*)fn_8006AF4C(0);
    if (fn_80062194(cfg, 2, base + 0xB8, &h, base + 0xCC, 0) & 0xFF) {
        char* s = h->str8;
        if (!s)
            s = lbl_801FC674;
        if (!strcmp(s, base + 0xD0))
            lbl_801FBAF8 = 6;
        else if (!strcmp(s, base + 0xD8))
            lbl_801FBAF8 = 5;
        else if (!strcmp(s, base + 0xE0))
            lbl_801FBAF8 = 4;
        else if (!strcmp(s, base + 0xE8))
            lbl_801FBAF8 = 2;
        else if (!strcmp(s, base + 0xF4))
            lbl_801FBAF8 = 1;
    }
    if (h)
        ((igObject*)h)->release();
}

extern "C" void fn_800648C8() {
    lbl_80233988 = 0;
    lbl_801FBB98 = fn_800645A8;
    lbl_801FBAF8 = 5;
}

extern "C" void fn_800648F4(igObject** out, void* self, char* name) {
    igObject* o;
    if (!strcmp(name, lbl_801E6660)) {
        o = fn_80064B80(self);
    } else {
        o = (igObject*)fn_8005BF04(*(void**)((char*)self + 0xC), lbl_80232BB4, name);
    }
    *out = o;
    if (o)
        o->addRef();
}
