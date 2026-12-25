// ig unit .text 0x8002FC48-0x80030594: field setup of a class, byte swapping of
// ELF structures and the object that loads an ELF file.
// Retail names unknown; functions keep their fn_ symbols.
#include "ig/ig_field_setup.h"

struct ElfShdr {
    igU32 name, type, flags, addr, offset, size;
};

class ElfSource {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual int read(void* buf, int size, int count); // +0x60
};

class ElfLoader {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual igResult close();                                       // +0x58
    virtual igResult readAt(igU32 offset, igU32 size, void** out);      // +0x5C

    igU32 refCount;       /* +0x04 */
    const char* path;   /* +0x08 */
    ElfSource* source;  /* +0x0C */
    igU8 ident[0x10];     /* +0x10: ELF header */
    igU16 e_type;
    igU16 e_machine;
    igU32 e_version;
    igU32 e_entry;
    igU32 e_phoff;
    igU32 e_shoff;        /* +0x30 */
    igU32 e_flags;
    igU16 e_ehsize;
    igU16 e_phentsize;
    igU16 e_phnum;
    igU16 e_shentsize;    /* +0x3E */
    igU16 e_shnum;        /* +0x40 */
    igU16 e_shstrndx;     /* +0x42 */
    igU32 strSize;        /* +0x44 */
    void* strings;      /* +0x48 */
    igU32 sectionCount;   /* +0x4C */
    void* sections;     /* +0x50 */
    igU32 _54;
    void* _58;
    igU32 _5C;
    void* _60;
};

extern "C" {
extern igMetaObject* lbl_80232C08;
extern char lbl_801F3920[];
extern char lbl_801F3AE0[];
extern char lbl_801F3B30[];
extern void* lbl_80233B00;
extern void* lbl_80232B08;
extern void* lbl_80233970;
extern void* lbl_80232F98;
extern void* lbl_80233AF0;
extern void* lbl_80232C40;
extern igResult lbl_802339D8;
extern igResult lbl_802339DC;

void fn_80045A94(void* field, igS32 value);
void fn_80031D30(void* field, const char* name);
void* fn_80054328(void* a, void* b, void* c, int n);
void* memset(void* dst, int value, unsigned long size);
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
void fn_8005F728(void* self);
igResult fn_8005F7FC(void* self, void* arg);
igResult fn_8005F970(void* self);
void fn_8005A814(void* self, void* block);
ElfShdr* fn_80030594(ElfLoader* self, igU32 index);
void* fn_8002FFB8();
}

/* Retail calls the small functions of this unit instead of inlining them. */
#pragma auto_inline off

static inline void setRef(igU8* f, void*& slot) {
    *(void**)(f + 0x38) = lazyMeta(slot);
}

static inline void setRange(igU8* f) {
    f[0x26] = 0;
    f[0x28] = 3;
    f[0x27] = 3;
}

extern "C" void fn_8002FC48() {
    igMetaObject* meta = lbl_80232C08;
    char* const data = lbl_801F3920;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x2C, 0xC);
    igU8* f = (igU8*)fn_80056674(meta, first);
    setRef(f, lbl_80233B00);
    f[0x34] = 1;
    f = (igU8*)fn_80056674(meta, first + 1);
    setRef(f, lbl_80232B08);
    f[0x34] = 1;
    f = (igU8*)fn_80056674(meta, first + 2);
    setRef(f, lbl_80232B08);
    f[0x34] = 1;
    f = (igU8*)fn_80056674(meta, first + 3);
    setRef(f, lbl_80233970);
    fn_80045A94(fn_80056674(meta, first + 4), -1);
    f = (igU8*)fn_80056674(meta, first + 5);
    fn_80031D30(f, data + 0x1BC);
    *(void* (**)())(f + 0x34) = fn_8002FFB8;
    f = (igU8*)fn_80056674(meta, first + 6);
    setRef(f, lbl_80232F98);
    setRange(f);
    f = (igU8*)fn_80056674(meta, first + 7);
    setRef(f, lbl_80233AF0);
    f[0x34] = 1;
    setRange(f);
    f = (igU8*)fn_80056674(meta, first + 8);
    setRef(f, lbl_80233AF0);
    f[0x34] = 1;
    setRange(f);
    f = (igU8*)fn_80056674(meta, first + 9);
    setRange(f);
    f = (igU8*)fn_80056674(meta, first + 10);
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, first + 11);
    setRange(f);
    fn_80056738(meta, data + 0x12C, data + 0x15C, data + 0x18C, first);
}

extern "C" void* fn_8002FFB8() {
    char* data = lbl_801F3AE0;
    if (lbl_80232C40 == 0)
        lbl_80232C40 = fn_80054328(data + 0x34, data + 0x24, data + 0x2C, 2);
    return lbl_80232C40;
}

extern "C" void fn_80030014(igU8* p) {
    union {
        igU8 b[2];
        igU16 h;
    } u;
    u.b[0] = p[1];
    u.b[1] = p[0];
    *(igU16*)p = u.h;
}

extern "C" void fn_80030038(igU8* p) {
    union {
        igU8 b[4];
        igU32 w;
    } u;
    u.b[0] = p[3];
    u.b[1] = p[2];
    u.b[2] = p[1];
    u.b[3] = p[0];
    *(igU32*)p = u.w;
}

extern "C" void fn_8003006C(igU8* header) {
    fn_80030014(header + 0x10);
    fn_80030014(header + 0x12);
    fn_80030038(header + 0x14);
    fn_80030038(header + 0x18);
    fn_80030038(header + 0x1C);
    fn_80030038(header + 0x20);
    fn_80030038(header + 0x24);
    fn_80030014(header + 0x28);
    fn_80030014(header + 0x2A);
    fn_80030014(header + 0x2C);
    fn_80030014(header + 0x2E);
    fn_80030014(header + 0x30);
    fn_80030014(header + 0x32);
}

extern "C" void fn_800300FC(igU8* p, int count) {
    while (count > 0) {
        fn_80030038(p);
        fn_80030038(p + 0x4);
        fn_80030038(p + 0x8);
        fn_80030038(p + 0xC);
        fn_80030038(p + 0x10);
        fn_80030038(p + 0x14);
        fn_80030038(p + 0x18);
        fn_80030038(p + 0x1C);
        fn_80030038(p + 0x20);
        fn_80030038(p + 0x24);
        p += 0x28;
        count--;
    }
}

extern "C" void fn_80030194(igU8* p, int count) {
    while (count > 0) {
        fn_80030038(p);
        fn_80030038(p + 0x4);
        fn_80030038(p + 0x8);
        fn_80030014(p + 0xE);
        p += 0x10;
        count--;
    }
}

extern "C" void fn_800301FC(ElfLoader* self) {
    fn_8005F728(self);
    memset(self->ident, 0, 0x34);
    self->strSize = 0;
    self->strings = 0;
    self->sectionCount = 0;
    self->sections = 0;
    self->_54 = 0;
    self->_58 = 0;
    self->_5C = 0;
    self->_60 = 0;
}

/* 1 when the file's EI_DATA byte matches the byte order of this machine. */
static inline bool hostOrder(ElfLoader* self) {
    return self->ident[5] == (lbl_801F3B30[0] == 0x12) + 1;
}

extern "C" igResult fn_8003025C(ElfLoader* self, void* arg) {
    char* const data = lbl_801F3B30;
    if (fn_8005F7FC(self, arg).value == lbl_802339DC.value)
        return lbl_802339DC;
    if (self->source->read(self->ident, 0x34, 1) != 1) {
        fn_8005E220(data + 0x4, self->path);
        fn_8005E4F8();
        self->close();
        return lbl_802339DC;
    }
    if (!hostOrder(self))
        fn_8003006C(self->ident);
    if (!(self->ident[0] == 0x7F && self->ident[1] == 'E' && self->ident[2] == 'L' &&
          self->ident[3] == 'F')) {
        fn_8005E220(data + 0x18, self->path);
        fn_8005E4F8();
        self->close();
        return lbl_802339DC;
    }
    if (self->e_shoff == 0) {
        fn_8005E220(data + 0x34, self->path);
        fn_8005E4F8();
        self->close();
        return lbl_802339DC;
    }
    if (self->readAt(self->e_shoff, self->e_shnum * self->e_shentsize, &self->sections).value ==
        lbl_802339DC.value)
        return lbl_802339DC;
    if (!hostOrder(self))
        fn_800300FC((igU8*)self->sections, self->e_shnum);
    self->sectionCount = self->e_shnum;
    if (self->e_shstrndx != 0) {
        ElfShdr* sh = fn_80030594(self, self->e_shstrndx);
        if (sh && sh->type == 3) {
            self->strSize = sh->size;
            if (self->readAt(sh->offset, sh->size, &self->strings).value == lbl_802339DC.value)
                return lbl_802339DC;
        }
    }
    return lbl_802339D8;
}

extern "C" igResult fn_80030504(ElfLoader* self) {
    if (self->sections)
        fn_8005A814(self, self->sections);
    if (self->strings)
        fn_8005A814(self, self->strings);
    if (self->_58)
        fn_8005A814(self, self->_58);
    if (self->_60)
        fn_8005A814(self, self->_60);
    return fn_8005F970(self);
}
