// ig unit .text 0x800316EC-0x80031938: meta field init of a class and three
// accessors of an element array.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

class Allocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void copy(void* dst, igS32 size); // +0xC4
};

class ElementArray {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void setCount(igS32 count); // +0x80
};

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_800320B0();
extern void* lbl_80232C48;
extern Allocator* lbl_80232C84;
extern char lbl_801F4668[];
}

#pragma opt_propagation off
extern "C" void fn_800316EC() {
    FLD(igU8, lbl_80232C48, 0x19) = 0;
    char* base = lbl_801F4668;
    void* meta = lbl_80232C48;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0xC, 9);
    igU8* f = (igU8*)fn_80056674(meta, n);
    FLD(igU16, f, 0x14) = 0x34;
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 1);
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 2);
    FLD(igU16, f, 0x14) = 4;
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 3);
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 4);
    FLD(igU16, f, 0x14) = 4;
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 5);
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 6);
    FLD(igU16, f, 0x14) = 4;
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 7);
    f[0x26] = 0;
    f = (igU8*)fn_80056674(meta, n + 8);
    FLD(igU16, f, 0x14) = 4;
    f[0x26] = 0;
    fn_80056738(meta, base + 0xE0, base + 0x104, base + 0x128, n);
}
#pragma opt_propagation reset

extern "C" void fn_8003184C(void* self, void* dst, igS32 count) {
    igS32 elementSize = FLD(igS32, self, 0x38);
    if (!lbl_80232C84)
        fn_800320B0();
    lbl_80232C84->copy(dst, count * elementSize);
}

extern "C" igU32 fn_800318BC(void* self) {
    return (FLD(igU32, self, 0x38) & 0x3FFF) << 2;
}

extern "C" void fn_800318C8(void* self, void* value) {
    ((ElementArray*)self)->setCount(0);
    void** data = FLD(void**, self, 0x20);
    for (igS32 i = 0; i < FLD(igS32, self, 0x38); i++)
        data[i] = value;
}
