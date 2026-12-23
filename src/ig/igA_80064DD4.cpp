// Only .text 0x80064DD4..0x80064E74; the neighbours live in other units.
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

extern "C" void fn_800649C8(ObjA* self, void* arg1, void* arg2);

extern "C" igObject* fn_80064B80(ObjA* self);

extern "C" void fn_80064CCC(ObjA* self);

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

extern "C" igObject* fn_80064E74(ObjB* self, void* arg1);

extern "C" igObject* fn_800650FC(ObjB* self, void* arg1);

extern "C" igObject* fn_800653F0(ObjB* self, ObjB* inst);
