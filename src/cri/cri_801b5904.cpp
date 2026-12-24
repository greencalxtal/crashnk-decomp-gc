// CRI MPS/GC decoder entry points (.text 0x801B5904..0x801B5B34): error state
// reset, search for the next picture and the picture decode call. Surrounding
// range: CRI middleware (docs/CENSUS.md). Flags: cflags_engine in
// configure.py (GC/2.7). `self` is reached by fixed byte offsets.

struct ErrState {
    int w[5];
};
struct Geometry { // reference planes, output buffer and result pointer
    int w[12];
};
struct PicInfo {
    int w[20];
};

extern "C" {
extern ErrState lbl_8027DE38;

int fn_801B57D4(void* self, int code);
int fn_801B7C28(void* self);
int fn_801B6274(void* stream);
int fn_801B5F78(void* stream, int mode, int n);
int fn_801B5FE4(void* self, void* stream);
void fn_801DE588(unsigned int* p);
void fn_801DE554(unsigned int* p);
void fn_801BD6D8(void);
void fn_801B045C(void);
int fn_801CB2DC(void* self, void* stream, void* pic);
void fn_801BD704(void* self);
void fn_801BD700(void* self);
void fn_801B3C80(void* self);
void fn_801B3C60(void* self);

// Retail fn_801B5904: clear the global error state. The caller
// (cri_801b7d3c.cpp) passes an argument it ignores.
void fn_801B5904(void*) {
    lbl_8027DE38.w[0] = 0;
    lbl_8027DE38.w[1] = 0;
    lbl_8027DE38.w[2] = 0;
    lbl_8027DE38.w[3] = 0;
    lbl_8027DE38.w[4] = 0;
}

// Retail fn_801B5924: skip 4 bytes at a time to the next picture, group,
// sequence or sequence end code; error 0xFF030305 when the stream runs out.
int fn_801B5924(void* handle, void* stream) {
    char* s = (char*)handle;
    int err;
    if (fn_801B7C28(s) != 0) return fn_801B57D4(0, (int)0xFF03020A);
    err = (int)0xFF030305;
    do {
        int type = fn_801B6274(stream);
        if (type == 0) break;
        if (type & 0xCC) {
            err = 0;
            break;
        }
    } while (fn_801B5F78(stream, 1, 4) == 4);
    return fn_801B57D4(s, err);
}

// Retail fn_801B59CC: decode one picture. `pic` starts with the planes and
// buffers copied to self+0x234; word 9 points at the 0x50-byte picture info to
// fill, words 10 and 11 receive the advance of the counters at +0x22C/+0x230.
int fn_801B59CC(void* handle, void* stream, int* pic) {
    char* s = (char*)handle;
    unsigned int saved[8];
    int start0, start1, ret;
    if (fn_801B7C28(s) != 0) return fn_801B57D4(0, (int)0xFF030209);
    fn_801DE588(saved);
    fn_801BD6D8();
    fn_801B045C();
    if (*(int*)(s + 0x12D4) == 2) return fn_801CB2DC(s, stream, pic);
    start0 = *(int*)(s + 0x22C);
    start1 = *(int*)(s + 0x230);
    *(Geometry*)(s + 0x234) = *(Geometry*)pic;
    fn_801BD704(s);
    fn_801B3C80(s);
    fn_801B3C60(s);
    ret = fn_801B5FE4(s, stream);
    fn_801BD700(s);
    *(PicInfo*)pic[9] = *(PicInfo*)(s + 0x1D0);
    pic[10] = *(int*)(s + 0x22C) - start0;
    pic[11] = *(int*)(s + 0x230) - start1;
    fn_801DE554(saved);
    return ret;
}
}
