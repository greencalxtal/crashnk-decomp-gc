// REL unit .text 0x1EDA18..0x1EDB38: hide/show of an object that owns a
// renderer node at +0xC (flag 0x200 of its word at +0xE4).
extern "C" {
void fn_800A66FC(void* p);
extern const float lbl_1_rodata_173D8;
}

#define PTR(p, off) (*(char**)((char*)(p) + (off)))
#define WORD(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define VCALL(p, off, type) (*(type*)(*(char**)(p) + (off)))

typedef void (*VPtr)(void*, void*);
typedef void (*VInt)(void*, int);
typedef void (*VFloat)(void*, float);

extern "C" void fn_1_1EDA18(char* self) {
    WORD(PTR(self, 0xC), 0xE4) &= ~0x200;
    fn_800A66FC(PTR(self, 0x68));
}

extern "C" void fn_1_1EDA4C(char* self) {
    WORD(PTR(self, 0xC), 0xE4) |= 0x200;
}

extern "C" void fn_1_1EDA60(char* self) {
    VCALL(PTR(self, 0xC), 0x64, VPtr)(PTR(self, 0xC), PTR(self, 0x8));
    WORD(PTR(self, 0xC), 0xE4) |= 0x200;
    PTR(self, 0xC)[0x18] = 1;
    self[0x10] = 1;
    VCALL(PTR(self, 0x38), 0x74, VInt)(PTR(self, 0x38), 4);
    VCALL(PTR(self, 0x38), 0x78, VFloat)(PTR(self, 0x38), lbl_1_rodata_173D8);
    VCALL(PTR(self, 0x3C), 0x74, VInt)(PTR(self, 0x3C), 1);
    WORD(PTR(PTR(self, 0xC), 0x44), 0xC) &= ~4;
    VCALL(PTR(self, 0x8), 0x11C, VInt)(PTR(self, 0x8), 0);
}
