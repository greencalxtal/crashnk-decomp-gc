// REL unit .text 0x1EDA18..0x1EDB38: hide/show of an object that owns a
// renderer node at +0xC (flag 0x200 of its word at +0xE4).
extern "C" {
void fn_800A66FC(void* p);
extern const float lbl_1_rodata_173D8;
}

#define PTR(p, off) (*(char**)((char*)(p) + (off)))
#define WORD(p, off) (*(unsigned long*)((char*)(p) + (off)))
// Only the vtable offsets of the called methods are known.
struct Obj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void m64(void* arg);
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void m74(int arg);
    virtual void m78(float arg);
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void m11C(int arg);
};

#define OBJ(p, off) (*(Obj**)((char*)(p) + (off)))

extern "C" void fn_1_1EDA18(char* self) {
    WORD(PTR(self, 0xC), 0xE4) &= ~0x200;
    fn_800A66FC(PTR(self, 0x68));
}

extern "C" void fn_1_1EDA4C(char* self) {
    WORD(PTR(self, 0xC), 0xE4) |= 0x200;
}

extern "C" void fn_1_1EDA60(char* self) {
    OBJ(self, 0xC)->m64(PTR(self, 0x8));
    WORD(PTR(self, 0xC), 0xE4) |= 0x200;
    PTR(self, 0xC)[0x18] = 1;
    self[0x10] = 1;
    OBJ(self, 0x38)->m74(4);
    OBJ(self, 0x38)->m78(lbl_1_rodata_173D8);
    OBJ(self, 0x3C)->m74(1);
    WORD(PTR(PTR(self, 0xC), 0x44), 0xC) &= ~4;
    OBJ(self, 0x8)->m11C(0);
}
