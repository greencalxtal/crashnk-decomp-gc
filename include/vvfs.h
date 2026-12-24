// VV core file-system device (vvFsDevice) shared declarations for the units in
// 0x13B6EC..0x13FB60. The vtable pointer sits at +4, so VF(o, off, ...) is the
// method at retail offset off. Names are local placeholders.
#ifndef VVFS_H
#define VVFS_H

#define VF(o, off, type) ((type)(*(void***)((char*)(o) + 4))[(off) / 4])
#define I32(p, off) (*(int*)((char*)(p) + (off)))
#define U32(p, off) (*(unsigned int*)((char*)(p) + (off)))
#define STR(p, off) ((char*)(p) + (off))

typedef unsigned char u8;

typedef u8 (*ResolveFn)(void*, const char*, char*, int, int, int);
typedef void* (*OpenFn)(void*, const char*, int);
typedef void (*CloseFn)(void*, void*);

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
