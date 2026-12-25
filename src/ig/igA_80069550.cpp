// Engine unit .text 0x80069550..0x800699A4: string interning and counted-
// string helpers (4 functions). fn_80069550 interns a key into self+0x20;
// fn_800695F8 returns the aligned size of the interned string; fn_80069688
// interns a counted string (copying it when it is not NUL-terminated);
// fn_800698E4 serialises a string as an aligned [size][text] block.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_types.h"

struct StrObj {
    void* vt;  // 0
    int ref;   // 4
};

struct CountedStr {
    int count;
    char data[1];
};

extern "C" {
extern void* lbl_802333A8;
extern void* lbl_80233394;
void* fn_80046988(igU32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* table, void* key);
void fn_8006BD54(void* p, void* chunk);
void fn_8004612C(void** out, void* a, void* elem);
void fn_80045CE0();
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* p);
void* memcpy(void* dst, const void* src, igU32 n);
char* strcpy(char* dst, const char* src);
igU32 strlen(const char* s);
}

static void ensureTable() {
    if (lbl_802333A8 == 0) {
        void* mem = fn_80046988(16);
        lbl_802333A8 = mem ? fn_8004679C(mem) : 0;
    }
}

static void releaseStr(void* s) {
    StrObj* h = (StrObj*)((char*)s - 8);
    if (--h->ref == 0)
        fn_8006BD54(h->vt, h);
}

static void setSlot(void** slot, void* s) {
    if (*slot != 0)
        releaseStr(*slot);
    *slot = s;
}

extern "C" void fn_80069550(void* self, void* key) {
    void** slot = *(void***)((char*)self + 0x20);
    ensureTable();
    void* interned = fn_800468DC(lbl_802333A8, key);
    setSlot(slot, interned);
}

extern "C" igU32 fn_800695F8(void* self, void* arg) {
    if (*(igU8*)((char*)self + 0x26) == 0)
        return 0;
    void* ref;
    fn_8004612C(&ref, self, arg);
    void* s = ref;
    if (s != 0)
        releaseStr(s);
    igU32 size = 4;
    if (s != 0)
        size = ((strlen((const char*)s) + 4) & ~3) + 4;
    return size;
}

extern "C" igU32 fn_80069688(void* unused, void** out, CountedStr* cs, void* unused2,
                             igU8 flag) {
    igU32 count = (igU32)cs->count;
    if (flag) {
        if (lbl_80233394 == 0)
            fn_80045CE0();
        void** vt = *(void***)lbl_80233394;
        ((void (*)(void*, igU32*, int))vt[0xC4 / 4])(lbl_80233394, &count, 1);
    }
    igU32 result = 4;
    if ((igS32)count <= 0) {
        ensureTable();
        setSlot(out, fn_800468DC(lbl_802333A8, 0));
    } else {
        igU32 rem = count;
        char* p = cs->data;
        while (rem != 0 && *p != 0) {
            rem--;
            p++;
        }
        if (rem != 0) {
            ensureTable();
            setSlot(out, fn_800468DC(lbl_802333A8, cs->data));
        } else {
            char* buf = (char*)fn_8004B0E8(count + 1);
            memcpy(buf, cs->data, count);
            buf[count] = 0;
            ensureTable();
            setSlot(out, fn_800468DC(lbl_802333A8, buf));
            fn_8004B2E0(buf);
        }
        result = count + 4;
    }
    return result;
}

extern "C" int fn_800698E4(void* unused, void** src, char* buf, void* unused2,
                           igU8 flag) {
    char* start = buf;
    void* s = *src;
    if (s == 0) {
        *(igU32*)buf = 0;
        buf += 4;
    } else {
        igU32 block = (strlen((const char*)s) + 4) & ~3;
        *(igU32*)buf = block;
        if (flag) {
            if (lbl_80233394 == 0)
                fn_80045CE0();
            void** vt = *(void***)lbl_80233394;
            ((void (*)(void*, char*, int))vt[0xC4 / 4])(lbl_80233394, buf, 1);
        }
        buf += 4;
        strcpy(buf, (const char*)s);
        buf += block;
    }
    return (int)(buf - start);
}
