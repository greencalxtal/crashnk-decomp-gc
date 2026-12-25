// igGamecubeFile field registration (0x8003BD0C) and the three directory
// listings: files, folders, everything. .text 0x8003BD0C-0x8003C2BC.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

struct DVDDir {
    igU32 entryNum;
    igU32 location;
    igU32 next;
};
struct DVDDirEntry {
    igU32 entryNum;
    igS32 isDir;
    char* name;
};

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
void* fn_800575B0(void* pool);
void fn_80021798();
igMetaObject* fn_800399CC();
extern void* lbl_80233000;
extern void* lbl_80233030;
extern void* lbl_80232A44;
extern char lbl_801F6340[];

igS32 DVDOpenDir(const char* path, DVDDir* dir);
igS32 DVDReadDir(DVDDir* dir, DVDDirEntry* entry);
igS32 DVDCloseDir(DVDDir* dir);
void* fn_8005A8B4(void* self);
igObject* fn_8006C650(void* pool);
void fn_800296AC(void* list, struct Text* text);
void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
extern void* lbl_802333A8;
}

struct Table {
    char _00[0x18];
    void* creators[8];
    char _38[0x84 - 0x38];
    char* names[8];
    void* slots[8];
    igU32 offsets[1];
};

extern "C" void fn_8003BD0C() {
    void* meta = lbl_80233000;
    Table* table = (Table*)lbl_801F6340;
    igS32 index = fn_80056B18(meta);
    void* f;

    fn_800566BC(meta, table->creators, 8);
    f = fn_80056674(meta, index);
    FLD(igU16, f, 0x14) = 0x3C;
    f = fn_80056674(meta, index + 5);
    if (!lbl_80232A44)
        fn_80021798();
    FLD(void*, f, 0x3C) = lbl_80232A44;
    FLD(igU8, f, 0x35) = 1;
    FLD(igU8, f, 0x40) = 1;
    FLD(igU8, f, 0x41) = 1;
    f = fn_80056674(meta, index + 6);
    if (!lbl_80233030)
        lbl_80233030 = fn_800575B0(lbl_802329D0->_34);
    FLD(void*, f, 0x38) = lbl_80233030;
    FLD(igU8, f, 0x34) = 1;
    fn_80056738(meta, table->names, table->slots, table->offsets, index);
    FLD(void*, lbl_80233000, 0x40) = (void*)fn_800399CC;
}

struct Folder : igObject {
    igStringRef path;  // +0x08
};

static inline char* intern(const char* text) {
    if (!text)
        return 0;
    if (!lbl_802333A8) {
        void* pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

struct Text {
    char* _p;
    Text(char* text) : _p(text) {}
    ~Text() {
        if (_p) {
            igStringHeader* h = (igStringHeader*)(_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

// Takes over the reference a new object is born with.
struct NewList {
    igObject* _p;
    NewList(igObject* list) : _p(list) {}
    ~NewList() {
        if (_p)
            _p->release();
    }
};

extern "C" igRef<igObject> fn_8003BE48(Folder* self) {
    DVDDir dir;
    DVDDirEntry entry;
    if (!DVDOpenDir(self->path._p, &dir))
        return 0;
    NewList list(fn_8006C650(fn_8005A8B4(self)));
    while (DVDReadDir(&dir, &entry)) {
        if (!entry.isDir) {
            Text name(intern(entry.name));
            fn_800296AC(list._p, &name);
        }
    }
    DVDCloseDir(&dir);
    return list._p;
}

extern "C" igRef<igObject> fn_8003BFC8(Folder* self) {
    DVDDir dir;
    DVDDirEntry entry;
    if (!DVDOpenDir(self->path._p, &dir))
        return 0;
    NewList list(fn_8006C650(fn_8005A8B4(self)));
    while (DVDReadDir(&dir, &entry)) {
        if (entry.isDir) {
            Text name(intern(entry.name));
            fn_800296AC(list._p, &name);
        }
    }
    DVDCloseDir(&dir);
    return list._p;
}

extern "C" igRef<igObject> fn_8003C148(Folder* self) {
    DVDDir dir;
    DVDDirEntry entry;
    if (!DVDOpenDir(self->path._p, &dir))
        return 0;
    NewList list(fn_8006C650(fn_8005A8B4(self)));
    while (DVDReadDir(&dir, &entry)) {
        Text name(intern(entry.name));
        fn_800296AC(list._p, &name);
    }
    DVDCloseDir(&dir);
    return list._p;
}
