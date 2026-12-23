#ifndef REL_VV_SMOKE_GEN_H
#define REL_VV_SMOKE_GEN_H

// vvSmokeGenSimple2 object layout (REL .text 0x2038BC..0x205430).
// Names are placeholders: only offsets and call targets are verified.
#include "rel/vv_smoke.h"

// Scene graph object: only the vtable slots used here are named.
struct Node {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void set58(int a);             // 0x58
    virtual void v5C(); virtual void v60();
    virtual void set64(int a, int b);      // 0x64
    virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void set74(int a);             // 0x74
    virtual void set78(int a);             // 0x78
    virtual void v7C();
    virtual void update80();               // 0x80
    virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90();
    virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0();
    virtual u32 sizeA4(u8* p);   // 0xA4
    virtual u8* allocA8(u32 count);        // 0xA8
    u32 rc;       // 0x04
    float x8;     // 0x08 (bounding sphere of the object made by fn_800ACECC)
    float xC;
    float x10;
    float x14;
    u8 pad18[0x20 - 0x18];
    void* children;    // 0x20
};

// Owning handle: assignment takes a reference and drops the old one.
struct NodeRef {
    Node* p;
    NodeRef() {}
    NodeRef(Node* n) : p(n) {}
    ~NodeRef() { release(); }
    void release() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
    void operator=(const NodeRef& o) {
        Node* n = o.p;
        if (n) n->rc = n->rc + 1;
        release();
        p = n;
    }
};

struct NodeList {
    u8 pad0[8];
    s32 count;     // 0x08
    s32 capacity;  // 0x0C
    void** data;   // 0x10
};

struct SmokeArgs {
    Node* parent;    // 0x00
    Node* reuse;     // 0x04
    u32 mode;        // 0x08
    u8 bC;
    u8 bD;
    u8 bE;
};

// The generator object, addressed by offset (its vtable is Node's).
struct SmokeObj {
    u8 pad0[0x0C];
    NodeRef bounds;      // 0x0C
    u8 pad10[0x20 - 0x10];
    u8 swapData;         // 0x20
    u8 pad21[3];
    u32 count;           // 0x24
    u8* particles;       // 0x28, 0x4C bytes each
    u8* records;         // 0x2C, 0x34 bytes each
    u32 recordCount;     // 0x30
    Node* owner;         // 0x34
};

#endif
