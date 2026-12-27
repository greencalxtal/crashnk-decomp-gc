// ig unit .text 0x80030594-0x800313F0: section and symbol access of the ELF
// loader (ig_8002fc48.cpp), symbol table load, demangling and the debug dumps.
// Retail names unknown; functions keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"
#include "string.h"

struct ElfShdr {
    igU32 name, type, flags, addr, offset, size, link, info, addralign, entsize;
};

struct ElfSym {
    igU32 name, value, size;
    igU8 info, other;
    igU16 shndx;
};

struct ElfNameEntry {
    igS32 value;
    const char* name;
};

/* Receiver of the function symbols. */
class ElfSymTable {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void add(const char* name, igU32 value, igU32 size, igS32 flags); // +0x68
};

class ElfLoader {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual igResult close();                                                  // +0x58
    virtual igResult readAt(igU32 offset, igU32 size, void** out);             // +0x5C
    virtual igResult loadSymbols();                                            // +0x60
    virtual void v23();
    virtual igResult demangle(const char* name, char* out, igS32 max, igS32 flags); // +0x68

    igU32 refCount;       /* +0x04 */
    const char* path;     /* +0x08 */
    void* source;         /* +0x0C */
    igU8 ident[0x10];     /* +0x10: ELF header */
    igU16 e_type;
    igU16 e_machine;
    igU32 e_version;
    igU32 e_entry;
    igU32 e_phoff;
    igU32 e_shoff;
    igU32 e_flags;
    igU16 e_ehsize;
    igU16 e_phentsize;
    igU16 e_phnum;
    igU16 e_shentsize;    /* +0x3E */
    igU16 e_shnum;
    igU16 e_shstrndx;
    igU32 strSize;        /* +0x44 */
    char* strings;        /* +0x48 */
    igS32 sectionCount;   /* +0x4C */
    igU8* sections;       /* +0x50 */
    igU32 symStrSize;     /* +0x54 */
    void* symStrings;     /* +0x58 */
    igS32 symCount;       /* +0x5C */
    void* symbols;        /* +0x60 */
};

extern "C" {
extern char lbl_801F3B30[];
extern char lbl_801F3BC4[];
extern char lbl_801F3BD8[];
extern char lbl_801F3D84[];
extern char lbl_801F404C[];
extern char lbl_801F4398[];
extern igResult lbl_802339D8;
extern igResult lbl_802339DC;

void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
void fn_80030194(igU8* p, int count);
void fn_8006DB04(void* self, igS32 count);
void fn_8006DB0C(void* self, igS32 size);
void fn_8006DB14(void* self, igU32 start, igU32 end);
void fn_8006DB78(void* self);
int sprintf(char*, const char*, ...);
char* strstr(const char*, const char*);

ElfShdr* fn_80030594(ElfLoader* self, igS32 index);
igS32 fn_800305CC(ElfLoader* self, igS32 type, igS32 n);
ElfSym* fn_8003064C(ElfLoader* self, igS32 index);
const char* fn_80030D24(igS32 value, const ElfNameEntry* table);
void fn_800310CC(ElfLoader* self, igS32 index, ElfShdr* sh);
void fn_8003129C(ElfLoader* self, igS32 index, ElfSym* sym);
}

/* Retail calls the small functions of this unit instead of inlining them. */
#pragma auto_inline off

extern "C" ElfShdr* fn_80030594(ElfLoader* self, igS32 index) {
    if (self->sections && index >= 0 && index <= self->sectionCount)
        return (ElfShdr*)(self->sections + index * self->e_shentsize);
    return 0;
}

extern "C" igS32 fn_800305CC(ElfLoader* self, igS32 type, igS32 n) {
    for (igS32 i = 0; i < self->sectionCount; i++) {
        if ((igS32)fn_80030594(self, i)->type == type) {
            if (n-- == 0)
                return i;
        }
    }
    return -1;
}

extern "C" ElfSym* fn_8003064C(ElfLoader* self, igS32 index) {
    if (self->symbols && index >= 0 && index <= self->symCount)
        return (ElfSym*)self->symbols + index;
    return 0;
}

/* A string table section other than the section name one. */
#define IS_SYM_STRINGS(sh) ((sh) && (sh)->type == 3 && (sh)->size != self->strSize)

extern "C" igResult fn_80030680(ElfLoader* self) {
    char* const data = lbl_801F3B30;
    igS32 index = fn_800305CC(self, 2, 0);
    if (index == -1) {
        fn_8005E220(data + 0x50, self->path);
        fn_8005E4F8();
        self->close();
        return lbl_802339DC;
    }
    ElfShdr* symtab = fn_80030594(self, index);
    ElfShdr* prev = fn_80030594(self, index - 1);
    ElfShdr* next = fn_80030594(self, index + 1);
    ElfShdr* next2 = fn_80030594(self, index + 2);
    if (IS_SYM_STRINGS(next)) {
        self->symStrSize = next->size;
        if (self->readAt(next->offset, next->size, &self->symStrings).value == lbl_802339DC.value)
            return lbl_802339DC;
    } else if (IS_SYM_STRINGS(prev)) {
        self->symStrSize = prev->size;
        if (self->readAt(prev->offset, prev->size, &self->symStrings).value == lbl_802339DC.value)
            return lbl_802339DC;
    } else if (IS_SYM_STRINGS(next2)) {
        self->symStrSize = next2->size;
        if (self->readAt(next2->offset, next2->size, &self->symStrings).value == lbl_802339DC.value)
            return lbl_802339DC;
    } else {
        fn_8005E220(data + 0x6C, self->path);
        fn_8005E4F8();
        self->close();
        return lbl_802339DC;
    }
    self->symCount = symtab->size >> 4;
    if (self->readAt(symtab->offset, symtab->size, &self->symbols).value == lbl_802339DC.value)
        return lbl_802339DC;
    if (self->ident[5] != (lbl_801F3B30[0] == 0x12) + 1)
        fn_80030194((igU8*)self->symbols, self->symCount);
    return lbl_802339D8;
}

extern "C" igResult fn_80030960(ElfLoader* self, ElfSymTable* table, igU8 funcsOnly) {
    igU32 lowest = 0xFFFFFFFF;
    igU32 highest = 0;
    igS32 count = 0;
    igS32 i;
    if (self->symCount == 0) {
        if (self->loadSymbols().value == lbl_802339DC.value)
            return lbl_802339DC;
    }
    if (self->symCount == 0) {
        fn_8005E220(lbl_801F3BC4, self->path);
        fn_8005E4F8();
        return lbl_802339DC;
    }
    if (!funcsOnly)
        count = self->symCount;
    for (i = 0; i < self->symCount; i++) {
        ElfSym* sym = fn_8003064C(self, i);
        igU32 addr = sym->value;
        if (addr != 0 && addr != 0xFFFFFFFF) {
            if (funcsOnly) {
                if ((sym->info >> 4) != 1 || (sym->info & 0xF) != 2)
                    continue;
                count++;
            }
            if (addr < lowest)
                lowest = addr;
            if (addr > highest)
                highest = addr;
        }
    }
    fn_8006DB04(table, count);
    fn_8006DB0C(table, count * 4);
    fn_8006DB14(table, lowest & ~0x3FF, (highest & ~0x3FF) + 0x400);
    fn_8006DB78(table);
    for (i = 0; i < self->symCount; i++) {
        ElfSym* sym = fn_8003064C(self, i);
        if (funcsOnly) {
            if ((sym->info >> 4) != 1 || (sym->info & 0xF) != 2)
                continue;
        }
        char name[0x100];
        self->demangle((char*)self->symStrings + sym->name, name, 0xFF, 0);
        table->add(name, sym->value, sym->size, 0);
    }
    return lbl_802339D8;
}

/* "name__Q<n><len><part>..." gives "part::...::name". */
extern "C" igResult fn_80030B8C(ElfLoader* self, const char* name, char* out, igS32 max) {
    const char* p = strstr(name, lbl_801F3BD8);
    igS32 len;
    if (p) {
        len = p - name;
    } else {
        len = strlen(name);
        if (len > max - 1)
            len = max - 1;
        strncpy(out, name, len);
        out[len] = 0;
        return lbl_802339D8;
    }
    if (p[2] == 'Q') {
        igS32 n = p[3] - '0';
        if (n >= 1 && n <= 9) {
            const char* s = p + 4;
            while (n-- != 0) {
                igS32 part = 0;
                while (*s >= '0' && *s <= '9') {
                    part = *s + part * 10 - '0';
                    s++;
                }
                igS32 copy = part;
                if (copy > max - 1)
                    copy = max - 1;
                strncpy(out, s, copy);
                max -= copy;
                out[copy] = 0;
                s += part;
                out += copy;
                if (max > 2) {
                    max -= 2;
                    out[0] = ':';
                    out[1] = ':';
                    out += 2;
                }
            }
        }
    }
    if (len > max - 1)
        len = max - 1;
    strncpy(out, name, len);
    out[len] = 0;
    return lbl_802339D8;
}

extern "C" const char* fn_80030D24(igS32 value, const ElfNameEntry* table) {
    while (table->name) {
        if (table->value == value)
            return table->name;
        table++;
    }
    return lbl_801F3D84;
}

extern "C" char* fn_80030D58(igU32 flags, const ElfNameEntry* table, char* out) {
    char* const data = lbl_801F3B30;
    out[0] = 0;
    for (igS32 i = 0; i < 32; i++) {
        if (flags & (1 << i)) {
            const char* name = fn_80030D24(flags & (1 << i), table);
            if (*name) {
                const char* sep = out[0] ? data + 0x254 : data + 0x258;
                sprintf(out + strlen(out), data + 0x25C, sep, name);
            }
        }
    }
    return out;
}

#define LINE(off, value)                \
    fn_8005E220(data + (off), (value)); \
    fn_8005E4F8()
#define TABLE(off) ((const ElfNameEntry*)(data + (off)))

extern "C" void fn_80030E10(ElfLoader* self) {
    char* const data = lbl_801F3B30;
    fn_8005E220(data + 0x264);
    fn_8005E4F8();
    fn_8005E220(data + 0x278);
    fn_8005E4F8();
    LINE(0x298, self->ident[0]);
    LINE(0x2B8, self->ident[1]);
    LINE(0x2D8, self->ident[2]);
    LINE(0x2F8, self->ident[3]);
    LINE(0x318, fn_80030D24(self->ident[4], TABLE(0xD4)));
    LINE(0x334, fn_80030D24(self->ident[5], TABLE(0x118)));
    LINE(0x350, self->ident[6]);
    fn_8005E220(data + 0x36C);
    fn_8005E4F8();
    LINE(0x384, fn_80030D24(self->e_type, TABLE(0x178)));
    LINE(0x3A0, fn_80030D24(self->e_machine, TABLE(0x204)));
    LINE(0x3BC, self->e_version);
    LINE(0x3D8, self->e_entry);
    LINE(0x3F8, self->e_phoff);
    LINE(0x418, self->e_shoff);
    LINE(0x438, self->e_flags);
    LINE(0x458, self->e_ehsize);
    LINE(0x478, self->e_phentsize);
    LINE(0x498, self->e_phnum);
    LINE(0x4B8, self->e_shentsize);
    LINE(0x4D8, self->e_shnum);
    LINE(0x4F8, self->e_shstrndx);
    fn_8005E220(data + 0x518);
    fn_8005E4F8();
}

extern "C" void fn_80031048(ElfLoader* self) {
    fn_8005E220(lbl_801F404C, self->sectionCount, self->sectionCount);
    fn_8005E4F8();
    for (igS32 i = 0; i < self->sectionCount; i++)
        fn_800310CC(self, i, fn_80030594(self, i));
}

extern "C" void fn_800310CC(ElfLoader* self, igS32 index, ElfShdr* sh) {
    char* const data = lbl_801F3B30;
    char flagNames[0x80];
    fn_8005E220(data + 0x6E8, index);
    fn_8005E4F8();
    fn_8005E220(data + 0x704, sh->name, self->strings + sh->name);
    fn_8005E4F8();
    LINE(0x728, fn_80030D24(sh->type, TABLE(0x600)));
    fn_8005E220(data + 0x744, sh->flags, fn_80030D58(sh->flags, TABLE(0x6C0), flagNames));
    fn_8005E4F8();
    LINE(0x76C, sh->addr);
    LINE(0x790, sh->offset);
    LINE(0x7B4, sh->size);
    LINE(0x7D8, sh->link);
    LINE(0x7FC, sh->info);
    LINE(0x820, sh->addralign);
    LINE(0x844, sh->entsize);
    fn_8005E220(data + 0x518);
    fn_8005E4F8();
}

extern "C" void fn_80031218(ElfLoader* self) {
    fn_8005E220(lbl_801F4398, self->symCount, self->symCount);
    fn_8005E4F8();
    for (igS32 i = 0; i < self->symCount; i++)
        fn_8003129C(self, i, fn_8003064C(self, i));
}

extern "C" void fn_8003129C(ElfLoader* self, igS32 index, ElfSym* sym) {
    char* const data = lbl_801F3B30;
    ElfShdr* sh = fn_80030594(self, sym->shndx);
    const char* section;
    if (sh)
        section = self->strings + sh->name;
    else
        section = data + 0x254;
    LINE(0x984, index);
    fn_8005E220(data + 0x998, sym->name, (char*)self->symStrings + sym->name);
    fn_8005E4F8();
    LINE(0x9BC, sym->value);
    LINE(0x9E0, sym->size);
    LINE(0xA04, sym->info);
    LINE(0xA28, fn_80030D24(sym->info >> 4, TABLE(0x8C0)));
    LINE(0xA4C, fn_80030D24(sym->info & 0xF, TABLE(0x944)));
    LINE(0xA70, sym->other);
    fn_8005E220(data + 0xA94, sym->shndx, section);
    fn_8005E4F8();
    fn_8005E220(data + 0x518);
    fn_8005E4F8();
}
