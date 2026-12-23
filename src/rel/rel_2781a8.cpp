// REL unit .text 0x2781A8..0x2782F8: ordered-map
// insert: allocates a 0x18 node (fn_1_236CD0(0x18,0xE)),
// copies the s64 key at arg4 to node+0x10, links it
// under arg1 (left +0 when arg2 set, right +4 when
// clear) preserving the node+8 LSB, bumps the map
// count at +0, rebalances via fn_1_23B41C(node,
// *(map+4)), and stores the node at map+8 when arg3
// is set. The length_error guard at map size > -2
// follows the vector-insert pattern.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1AA38[];
extern char lbl_1_rodata_1AAC0[];

struct Guard {
    void* vt;
    char* str;
};

extern "C" {
void* fn_1_2781A8(void* map, void* parent, u8 goLeft, u8 leftmost,
                  void* key);
void* fn_1_236CD0(u32 size, int align);
void fn_1_23B41C(void* node, void* root);
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_800081C4(char* msg, Guard* g, void* dtor);
extern void fn_1_2588C4(void*);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
}

extern "C" void* fn_1_2781A8(void* map_, void* parent, u8 goLeft,
                             u8 leftmost, void* key_) {
    char* map = (char*)map_;
    char* key = (char*)key_;
    char* node;
    if ((u32)*(s32*)map > 0xFFFFFFFEu) {
        Guard g;
        char* buf;
        g.vt = lbl_1_data_35578;
        g.vt = lbl_1_data_35568;
        buf = (char*)fn_80006D70((u32)strlen(lbl_1_rodata_1AAC0) + 1);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, lbl_1_rodata_1AAC0);
        g.vt = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1AA38, &g, (void*)fn_1_2588C4);
    }
    node = (char*)fn_1_236CD0(0x18, 0xE);
    if (node + 0x10 != 0) {
        *(void**)(node + 0x14) = *(void**)(key + 4);
        *(void**)(node + 0x10) = *(void**)key;
    }
    *(void**)(node + 4) = 0;
    *(void**)node = 0;
    *(void**)(node + 8) =
        (void*)((u32)parent | (*(u32*)(node + 8) & 1));
    if (goLeft != 0) {
        *(void**)parent = node;
    } else {
        *(void**)((char*)parent + 4) = node;
    }
    *(s32*)map = *(s32*)map + 1;
    fn_1_23B41C(node, *(void**)(map + 4));
    if (leftmost != 0) {
        *(void**)(map + 8) = node;
    }
    return node;
}
