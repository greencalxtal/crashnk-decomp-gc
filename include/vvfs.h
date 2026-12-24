// VV core file-system device (vvFsDevice) shared declarations for the units in
// 0x13B6EC..0x13FB60. Names are local placeholders.
#ifndef VVFS_H
#define VVFS_H

#define I32(p, off) (*(int*)((char*)(p) + (off)))
#define U32(p, off) (*(unsigned int*)((char*)(p) + (off)))
#define STR(p, off) ((char*)(p) + (off))

typedef unsigned char u8;

// The device base class: heap at +0, vtable pointer at +4; vNN is the method at
// retail vtable offset 0xNN. Devices and files of other classes share it here.
struct VVFs {
    void* heap;  // 0x00
    virtual void v08(int flags);
    virtual void v0C();
    virtual u8 v10(const char* a, int b);
    virtual void* v14(const char* name, int flags);
    virtual int v18(void* file, void* buf, int size);
    virtual int v1C(void* file, const void* buf, int size);
    virtual void v20();
    virtual void v24();
    virtual void v28(void* file, int origin, int offset);
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38(void* file);
    virtual int v3C(void* file);
    virtual void v40();
    virtual int v44(void* file);
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68(const char* path);
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual int v90();
    virtual void v94();
    virtual void v98(void* dir);
    virtual void* v9C();
    virtual u8 vA0();
    virtual void vA4();
    virtual const char* vA8();
    virtual void vAC(const char* dir);
    virtual void vB0();
    virtual void vB4(const char* str);
    virtual const char* vB8();
    virtual void vBC(const char* str);
    virtual void vC0(const char* str);
    virtual const char* vC4();
    virtual const char* vC8();
    virtual u8 vCC(const char* name, char* out, int size, int a, int b);
    void* name;         // 0x08
    char paths[0x200];  // 0x0C
    char cwd[0x80];     // 0x20C
    char prefix[0x80];  // 0x28C
    char suffix[0x80];  // 0x30C
    char sep[2];        // 0x38C
    u8 busy;            // 0x38E
    int error;          // 0x390
};

extern "C" {
void fn_1_13BC68(void* self, int code);
void fn_1_13BB20(void* self, int index, int code, const char* name);
void fn_1_13C878(void* self, char* path);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13A3B0(char* dst, const char* src, int max, int n);
int fn_8003D81C(const char* a, const char* b);  // zero when equal
char* strcat(char* dst, const char* src);
char* strchr(const char* s, int c);
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strstr(const char* s, const char* sub);
unsigned long strlen(const char* s);
}

#endif
