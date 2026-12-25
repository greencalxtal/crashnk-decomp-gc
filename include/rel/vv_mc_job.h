#ifndef REL_VV_MC_JOB_H
#define REL_VV_MC_JOB_H

// Memory-card job chain: each job has a run method and replaces the owner's
// current job (owner+0x10) with the next step.

typedef signed short s16;
typedef signed long s32;
typedef unsigned char u8;
typedef unsigned long u32;

struct McJob;

struct McObj {                  // object with its vtable at +4
    u32 f0;
    void** vt;
};

struct McAllocator {           // vtable at +0, alloc at offset 0x1C
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual McJob* alloc(u32 size);
};

struct McFs : McObj {
    u8 pad8[0xC];
    u8 f14, f15, f16, f17, f18;
    u8 pad19[3];
    McObj* dev;                 // 0x1C
    u32 f20, f24, f28, f2c, f30, f34;
    u8 pad38[0xC];
    char* f44;                  // 0x44 entry table, 0x28 bytes each
    u32 f48;
};

struct McOwner {
    u32 f0, f4;
    McFs* fs;                   // 0x08
    u32 fC;
    void* job;                  // 0x10
};

struct McJob {
    void** alloc;               // 0x00 allocator, vtable at +0
    void* vt;                   // 0x04
    McOwner* owner;             // 0x08
    u32 fC;
    void* f10;                  // 0x10
    void* f14;                  // 0x14
};

#define MC_VF(o, off, ret, args) ((ret(*) args)(o)->vt[(off) / 4])

extern "C" {
extern char lbl_1_data_1C844;
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C900;
extern char lbl_1_data_1C914;
extern char lbl_1_data_1C928;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1CA30;
extern char lbl_1_data_1CA44;
extern char lbl_1_data_1CA58;
extern char lbl_1_data_1CA6C;
extern char lbl_1_data_1CA80;
void fn_1_14582C(McJob* self, u32 err);
void fn_1_1458E8(McJob* self, u32 err);
}

inline McJob* McAlloc(McJob* self, u32 size) {
    return ((McAllocator*)self->alloc)->alloc(size);
}

// job whose class derives directly from the base job
inline McJob* McNewJob(McJob* self, void* vt) {
    void** alloc = self->alloc;
    McOwner* owner = self->owner;
    McJob* n = McAlloc(self, 0x10);
    if (n != 0) {
        n->alloc = alloc;
        n->vt = &lbl_1_data_1C858;
        n->owner = owner;
        n->fC = 0;
        n->vt = vt;
    }
    return n;
}

// job with one intermediate class (lbl_1_data_1C844)
inline McJob* McNewJob2(McJob* self, void* vt) {
    void** alloc = self->alloc;
    McOwner* owner = self->owner;
    McJob* n = McAlloc(self, 0x10);
    if (n != 0) {
        n->alloc = alloc;
        n->vt = &lbl_1_data_1C858;
        n->owner = owner;
        n->fC = 0;
        n->vt = &lbl_1_data_1C844;
        n->vt = vt;
    }
    return n;
}

// runs a, then b on success or c on failure
inline McJob* McNewBranch(McJob* self, McJob* ok, McJob* fail) {
    void** alloc = self->alloc;
    McOwner* owner = self->owner;
    McJob* n = McAlloc(self, 0x18);
    if (n != 0) {
        n->alloc = alloc;
        n->vt = &lbl_1_data_1C858;
        n->owner = owner;
        n->fC = 0;
        n->vt = &lbl_1_data_1C844;
        n->vt = &lbl_1_data_1C93C;
        n->f10 = ok;
        n->f14 = fail;
    }
    return n;
}

#endif
