// Engine unit .text 0x800649C8..0x80065510: one engine resource/instance
// manager (7 functions). fn_800649C8 wires two factories into fields
// 0x28/0x2C and appends its third argument to the 0x2C container;
// fn_80064B80 lazily creates the object at +8, interns its +0x14 string and
// flushes the log stream; fn_80064CCC/fn_80064DD4 tear the instance down;
// fn_80064E74/fn_800650FC clone the meta object at +0x34 into a new instance
// and register it; fn_800653F0 names it through the "%s/%s" callback.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_802333A8;
extern void* lbl_80233C80;
extern char __files[];
extern char lbl_801E6660[];
extern char lbl_801FBBFC[];

int fflush(void*);
int sprintf(char*, const char*, ...);
igU32 strlen(const char*);

void* fn_8005A8B4(void* self);
void* fn_8006B250(void* pool);
void* fn_8002642C(void* pool);
void* fn_8002BBB8(void* pool);
void* fn_8006AF4C(void* pool);
void fn_8006A5D0(void* handle, void* arg);
void fn_8005B9F8(void* a, void* b);
void fn_800282F4(void* self, igS32 count, igS32 elemSize);
void fn_800649A4(void* self, void* obj, ...);
void fn_80058A5C(void* self);
void fn_8005FF30(void* obj);
void* fn_800440B8(void* meta);
void* fn_80046988(igU32 size);
void* fn_8004679C();
void* fn_800468DC(void* table, void* key, ...);
void fn_8006BD54(void* block, void* header);
void fn_800648F4(void** out, void* self, void* arg);
}

// The class of fn_800649C8 / fn_80064CCC / fn_80064DD4 / fn_80064B80: an
// igObject with reference-counted members at 0x08, 0x1C, 0x20, 0x28 and a
// container at 0x2C, two interned strings at 0x10/0x14 and a flag at 0x18.
struct List : igContainer {
    void* items;  // 0x10
};

struct ObjA : igObject {
    void* _08;        // 0x08
    igU8 _0C[4];
    char* str10;      // 0x10
    char* str14;      // 0x14
    igU8 flag18;      // 0x18
    igU8 _19[3];
    igObject* o1C;    // 0x1C
    igObject* o20;    // 0x20
    igU8 _24[4];
    igObject* o28;    // 0x28
    List* c2C;        // 0x2C
};

// The class of fn_80064E74 / fn_800650FC / fn_800653F0: the instance created
// from the meta object at +0x34, with byte flags at 0x2C/0x2D and 0xFD.
struct ObjB : igObject {
    igU8 _08[8];
    char* str10;      // 0x10
    char* str14;      // 0x14
    igU8 flag18;      // 0x18
    igU8 _19[3];
    igObject* o1C;    // 0x1C
    igObject* o20;    // 0x20
    igU8 b24;         // 0x24
    igU8 _25[7];
    igU8 b2C;         // 0x2C
    igU8 b2D;         // 0x2D
    igU8 _2E[2];
    igS32 idx30;      // 0x30 (word here, byte in the descriptor)
    igObject* o34;    // 0x34
    igObject* o38;    // 0x38
    igObject* o3C;    // 0x3C
    igU8 b40;         // 0x40
    igU8 _41[3];
    igU32 w44;        // 0x44
    igU8 _48[0x90 - 0x48];
    igU32 w90;        // 0x90
    igU8 _94[0xFD - 0x94];
    igU8 bFD;         // 0xFD
    igU8 _FE[2];
    igObject* o100;   // 0x100
    igObject* o104;   // 0x104
    igObject* o108;   // 0x108
};

static inline void releaseStr(char* s) {
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// dst = src with a fresh reference on dst (retail: addref src, release dst).
template <class T>
static inline void setRef(T*& dst, T* src) {
    if (src) {
        src->addRef();
        if (dst)
            dst->release();
        dst = src;
    }
}

extern "C" void fn_800649C8(ObjA* self, void* arg1, void* arg2) {
    if (!self->o28) {
        void* pool = fn_8005A8B4(self);
        igObject* tmp = (igObject*)fn_8006B250(pool);
        if (tmp)
            tmp->addRef();
        if (self->o28)
            self->o28->release();
        self->o28 = tmp;
        if (tmp)
            tmp->release();

        pool = fn_8005A8B4(self);
        igObject* tmp2 = (igObject*)fn_8002642C(pool);
        if (tmp2)
            tmp2->addRef();
        if (self->c2C)
            self->c2C->release();
        self->c2C = (List*)tmp2;
        if (tmp2)
            tmp2->release();
    }
    void* h = fn_8006AF4C(fn_8005A8B4(self));
    fn_8006A5D0(h, arg1);
    fn_8005B9F8(self->o28, h);
    List* list = self->c2C;
    igS32 n = list->_08;
    if (n < list->_0C)
        list->_08 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    ((void**)list->items)[n] = arg2;
    if (h)
        ((igObject*)h)->release();
}

extern "C" igObject* fn_80064B80(ObjA* self) {
    if (!self->_08) {
        void* pool = fn_8005A8B4(self);
        igObject* tmp = (igObject*)fn_8002BBB8(pool);
        if (tmp)
            tmp->addRef();
        if (self->_08)
            ((igObject*)self->_08)->release();
        self->_08 = tmp;
        if (tmp)
            tmp->release();

        ObjA* o = (ObjA*)self->_08;
        if (!lbl_802333A8) {
            void* p = fn_80046988(0x10);
            if (p)
                p = fn_8004679C();
            lbl_802333A8 = (igU32)p;
        }
        char* s = (char*)fn_800468DC((void*)lbl_802333A8, lbl_801E6660, &lbl_802333A8);
        releaseStr(o->str14);
        o->str14 = s;
        fn_800649A4(self, self->_08);
    }
    fflush(__files + 0x50);
    return (igObject*)self->_08;
}

extern "C" void fn_80064CCC(ObjA* self) {
    if (self->flag18) {
        self->flag18 = 0;
        void* spC;
        void* sp8;
        void* a = self->o1C;
        ((void (*)(void*, void*, igS32, igS32))((void**)*(void**)a)[23])(&spC, a, 0, 1);
        void* g = lbl_80233C80;
        void* r = ((void* (*)(void*))((void**)*(void**)g)[20])(g);
        ((void (*)(void*, void*, void*))((void**)*(void**)r)[21])(&sp8, r, self->o20);
        fn_8005FF30(self->o1C);
        if (self->o1C) {
            self->o1C->release();
            self->o1C = 0;
        }
        if (self->o20) {
            self->o20->release();
            self->o20 = 0;
        }
    }
}

#pragma dont_inline on
extern "C" void fn_80064DD4(ObjA* self) {
    if (self->flag18 == 1)
        fn_80064CCC(self);
    if (self->o28) {
        self->o28->release();
        self->o28 = 0;
    }
    if (self->c2C) {
        self->c2C->release();
        self->c2C = 0;
    }
    fn_80058A5C(self);
}

#pragma dont_inline off
extern "C" igObject* fn_800653F0(ObjB* self, ObjB* inst);

extern "C" igObject* fn_80064E74(ObjB* self, void* arg1) {
    igObject* found;
    fn_800648F4((void**)&found, self, arg1);
    if (found)
        found->release();
    if (found) {
        ((ObjB*)found)->idx30++;
        return found;
    }
    ObjB* inst = (ObjB*)fn_800440B8(self->o34);
    inst->b24 = self->b40;
    inst->w90 = self->w44;
    setRef(inst->o100, self->o34);
    setRef(inst->o104, self->o38);
    setRef(inst->o108, self->o3C);
    if (self->flag18 == 1)
        inst->bFD = (igU8)self->idx30;
    inst->b2D = 0;
    inst->b2C = 1;
    if (!lbl_802333A8) {
        void* p = fn_80046988(0x10);
        if (p)
            p = fn_8004679C();
        lbl_802333A8 = (igU32)p;
    }
    char* s = (char*)fn_800468DC((void*)lbl_802333A8, arg1);
    releaseStr(inst->str14);
    inst->str14 = s;
    inst->o20 = self;
    igS32 idx = inst->idx30;
    inst->idx30 = idx + 1;
    fn_800649A4(self, inst, idx);
    igObject* ret = fn_800653F0(self, inst);
    if (inst)
        inst->release();
    return ret;
}

extern "C" igObject* fn_800650FC(ObjB* self, void* arg1) {
    igObject* found;
    fn_800648F4((void**)&found, self, arg1);
    if (found)
        found->release();
    if (found) {
        ((ObjB*)found)->idx30++;
        return found;
    }
    ObjB* inst = (ObjB*)fn_800440B8(self->o34);
    inst->b24 = self->b40;
    inst->w90 = self->w44;
    setRef(inst->o100, self->o34);
    setRef(inst->o104, self->o38);
    setRef(inst->o108, self->o3C);
    if (self->flag18 == 1)
        inst->bFD = (igU8)self->idx30;
    inst->b2D = 0;
    inst->b2C = 1;
    if (!lbl_802333A8) {
        void* p = fn_80046988(0x10);
        if (p)
            p = fn_8004679C();
        lbl_802333A8 = (igU32)p;
    }
    char* s = (char*)fn_800468DC((void*)lbl_802333A8, arg1);
    releaseStr(inst->str14);
    inst->str14 = s;
    inst->o20 = self;
    igS32 idx = inst->idx30;
    inst->idx30 = idx + 1;
    fn_800649A4(self, inst, idx);
    if (self->flag18 == 0) {
        igObject* ret = fn_800653F0(self, inst);
        if (inst)
            inst->release();
        return ret;
    }
    inst->idx30++;
    void* sp8;
    void* a = self->o1C;
    ((void (*)(void*, void*, void*, igS32))((void**)*(void**)a)[23])(&sp8, a, inst, 1);
    if (inst)
        inst->release();
    return inst;
}

extern "C" igObject* fn_800653F0(ObjB* self, ObjB* inst) {
    if (!inst)
        return 0;
    char buf[0x818];
    igU8 ok = 0;
    if (self->str10 && strlen(self->str10)) {
        sprintf(buf, lbl_801FBBFC, self->str10, inst->str14);
        ok = ((igS32 (*)(void*, void*))((void**)*(void**)inst)[26])(inst, buf) > 0;
    }
    if (!ok && self->str14 && strlen(self->str14)) {
        sprintf(buf, lbl_801FBBFC, self->str14, inst->str14);
        ok = ((igS32 (*)(void*, void*))((void**)*(void**)inst)[26])(inst, buf) > 0;
    }
    if (!ok)
        ((igS32 (*)(void*, void*))((void**)*(void**)inst)[26])(inst, inst->str14);
    return inst;
}
