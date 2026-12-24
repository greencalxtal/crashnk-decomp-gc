// ig unit .text 0x8003757C-0x80038134: field registration of the class in
// lbl_80232EC0, two string setters, an object setter and the two load paths.
#include "ig/ig_twins.h"
#include "string.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) (*(void**)((igU8*)*(void**)(obj) + (off)))

extern "C" igMetaObject* lbl_80232EC0;
extern "C" char lbl_801F52E0[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void fn_80071A18(void* field, igS32 value);
extern "C" void fn_80069550(void* field, const char* name);
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void* fn_800575B0(void* pool);
extern "C" void* lbl_80233B28;
extern "C" void* lbl_80232A08;
extern "C" void* lbl_802333C8;
extern "C" void* lbl_80232AA0;
extern "C" void* lbl_80232AF8;
extern "C" void* lbl_80232A28;

extern "C" void* lbl_802333A8;
extern "C" void* fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" igS32 fn_80064508(const char* format, ...);
extern "C" char lbl_801F5748[];
extern "C" char lbl_801F579C[];
extern "C" char lbl_801F57A0[];
extern "C" igU8 lbl_80232F40;

extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_800440B8(void* pool);
extern "C" void* fn_8005A648(void* self, igU32 size);
extern "C" void fn_8005A814(void* self, void* block);
extern "C" igObject* fn_8002B8AC(void* dir, const char* name);
extern "C" void fn_800648F4(igObject** out, void* manager, const char* name);
extern "C" igObject* fn_8002BBB8(void* pool);
extern "C" void fn_8002BA40(void* dir, const char* name);
extern "C" void fn_800649A4(void* manager, void* dir);
extern "C" void fn_80057B94(void* object, const char* name);
extern "C" void fn_8005B9F8(void* list, void* value);

/* Gives the field a meta object default, resolving the class on first use. */
#define META_FIELD(INDEX, SLOT)                    \
    f = fn_80056674(meta, base + (INDEX));         \
    if (!SLOT)                                     \
        SLOT = fn_800575B0(lbl_802329D0->_34);     \
    FLD(void*, f, 0x38) = SLOT;                    \
    FLD(igU8, f, 0x34) = 1;

#define INT_FIELD(INDEX, VALUE)                    \
    f = fn_80056674(meta, base + (INDEX));         \
    FLD(igS32, f, 0x34) = (VALUE);

extern "C" void fn_8003757C() {
    igMetaObject* meta = lbl_80232EC0;
    void* f;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801F52E0 + 0x2C, 0x1F);
    fn_80071A18(fn_80056674(meta, base + 1), -1);
    fn_80071A18(fn_80056674(meta, base + 2), -1);
    fn_80071A18(fn_80056674(meta, base + 3), -1);
    fn_80071A18(fn_80056674(meta, base + 4), -1);
    f = fn_80056674(meta, base + 7);
    FLD(igU8, f, 0x26) = 0;
    META_FIELD(0x8, lbl_80233B28)
    META_FIELD(0x9, lbl_80233B28)
    META_FIELD(0xA, lbl_80233B28)
    META_FIELD(0xB, lbl_80233B28)
    META_FIELD(0xC, lbl_80233B28)
    META_FIELD(0xD, lbl_80233B28)
    META_FIELD(0xE, lbl_80232A08)
    META_FIELD(0xF, lbl_802333C8)
    META_FIELD(0x10, lbl_80232AA0)
    META_FIELD(0x11, lbl_80232AF8)
    META_FIELD(0x13, lbl_80232A28)
    FLD(igU8, f, 0x26) = 0;
    INT_FIELD(0x14, 0x20)
    f = fn_80056674(meta, base + 0x15);
    fn_80069550(f, 0);
    FLD(igU8, f, 0x38) = 0;
    FLD(igU8, f, 0x26) = 0;
    INT_FIELD(0x16, 0x20)
    INT_FIELD(0x17, 0x20)
    INT_FIELD(0x18, 0x10)
    INT_FIELD(0x19, 0x40)
    INT_FIELD(0x1A, 0x2004)
    FLD(igU8, f, 0x26) = 0;
    INT_FIELD(0x1B, 0x100)
    FLD(igU8, f, 0x26) = 0;
    f = fn_80056674(meta, base + 0x1C);
    fn_80045A94(f, -1);
    FLD(igU8, f, 0x26) = 0;
    INT_FIELD(0x1D, 0x100)
    FLD(igU8, f, 0x26) = 0;
    f = fn_80056674(meta, base + 0x1E);
    fn_80045A94(f, -1);
    FLD(igU8, f, 0x26) = 0;
    fn_80056738(meta, lbl_801F52E0 + 0x2F4, lbl_801F52E0 + 0x370, lbl_801F52E0 + 0x3EC, base);
}

/* Interns `text` in the shared string table and replaces the reference held in
 * `slot`. */
static inline void setString(char** slot, const char* text) {
    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    void* value = fn_800468DC(lbl_802333A8, text);
    if (*slot) {
        igStringHeader* header = (igStringHeader*)(*slot - 8);
        if (--header->count == 0)
            fn_8006BD54(header->block, header);
    }
    *slot = (char*)value;
}

extern "C" void fn_80037B14(void* self, void* source) {
    setString((char**)((igU8*)self + 0x28), FLD(const char*, source, 0xB4));
    ((void (*)(void*, igU32))VFN(self, 0x90))(self, FLD(igU32, source, 0x8C));
    if (!FLD(void*, self, 0x18) && !lbl_80232F40) {
        igS32 choice = fn_80064508(lbl_801F5748, FLD(char*, self, 0x20), FLD(char*, self, 0x28));
        if (choice != 1 && choice == 2)
            lbl_80232F40 = 1;
    }
}

extern "C" void fn_80037C28(void* self, const char* text) {
    setString((char**)((igU8*)self + 0x1C), text);
}

extern "C" void fn_80037CD0(void* self, igObject* value) {
    if (value)
        value->addRef();
    igObject* old = FLD(igObject*, self, 0x18);
    if (old)
        old->release();
    FLD(igObject*, self, 0x18) = value;
}

/* Reads the file named at +0x1C, retrying with the directory at +0x28
 * prefixed; returns whether an object was attached at +0x18. */
extern "C" igS32 fn_80037D40(void* self, igU32 arg) {
    igObject* dir = (igObject*)fn_800440B8(fn_8005A8B4(self));
    FLD(igU32, dir, 0x8C) = arg;
    ((void (*)(void*, const char*))VFN(dir, 0x68))(dir, FLD(const char*, self, 0x1C));
    if (FLD(igS32, dir, 8) == 0) {
        const char* prefix = FLD(const char*, self, 0x28);
        igU32 nameLength = strlen(FLD(const char*, self, 0x1C));
        igU32 prefixLength = strlen(prefix);
        char* path = (char*)fn_8005A648(self, prefixLength + (nameLength + strlen(lbl_801F579C) + 1));
        strcpy(path, FLD(const char*, self, 0x28));
        strcat(path, lbl_801F579C);
        strcat(path, FLD(const char*, self, 0x1C));
        ((void (*)(void*, const char*))VFN(dir, 0x68))(dir, path);
        fn_8005A814(self, path);
    }
    igObject* found = fn_8002B8AC(dir, FLD(const char*, self, 0x20));
    ((void (*)(void*, igObject*))VFN(self, 0x50))(self, found);
    if (!FLD(void*, self, 0x18)) {
        found = fn_8002B8AC(dir, lbl_801F57A0);
        ((void (*)(void*, igObject*))VFN(self, 0x50))(self, found);
    }
    igS32 attached = FLD(void*, self, 0x18) != 0;
    if (dir)
        dir->release();
    return attached;
}

typedef void (*LoadedFn)(void* self);

/* A counted reference held on the stack; `drop` releases without clearing. */
struct Ref {
    igObject* p;
    void drop() {
        if (p)
            p->release();
    }
};

extern "C" igS32 fn_80037EC0(void* self, LoadedFn loaded) {
    void* manager = *(void**)((igU8*)lbl_802329D0 + 0x40);
    Ref ref;
    {
        igObject* found;
        fn_800648F4(&found, manager, FLD(const char*, self, 0x1C));
        ref.p = found;
        if (ref.p)
            ref.p->addRef();
        if (found)
            found->release();
    }
    if (!ref.p) {
        void* pool = fn_8005A8B4(self);
        ref.drop();
        ref.p = fn_8002BBB8(pool);
        fn_8002BA40(ref.p, FLD(const char*, self, 0x1C));
        fn_800649A4(manager, ref.p);
    }
    igObject*& dir = ref.p;
    ((void (*)(void*, void*))VFN(dir, 0x58))(dir, self);
    if (!FLD(void*, self, 0x18))
        ((void (*)(void*, LoadedFn))VFN(self, 0x94))(self, loaded);
    if (!FLD(void*, self, 0x18) && loaded)
        loaded(self);
    if (FLD(void*, self, 0x18)) {
        igObject* node = (igObject*)fn_8005A4DC(self, 1);
        if (node)
            node->addRef();
        node->release(); /* retail: no null check */
        fn_80057B94(node, FLD(const char*, self, 0x20));
        FLD(igU32, node, 0x14) = 0;
        ((void (*)(void*, void*))VFN(node, 0x50))(node, FLD(void*, self, 0x18));
        FLD(igU32, node, 0x0C) = FLD(igU32, dir, 8);
        fn_8005B9F8(dir, node);
        if (node)
            node->release();
        if (dir)
            dir->release();
        return 1;
    }
    if (dir)
        dir->release();
    return 0;
}
