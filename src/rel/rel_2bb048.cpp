// REL unit .text 0x2BB048..0x2BB1A4 (carved from auto/tu_2bb048): qhull
// helper that runs the 6-word options record through fn_1_2ED308, then walks
// the global facet/node list at lbl_1_bss_673E0+0xA18, converts every element
// of each node's null-terminated array with fn_1_2DA8F8 and stores the results
// in a freshly allocated array of 3 * count words.  Returns 1 on success.
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct QNode {
    u8 pad0[0x1C];
    QNode *next;   // 0x1C
};

struct QElem {
    u8 pad0[8];
    void *f8;      // 0x08
};

extern "C" {
extern u8 lbl_1_bss_673E0[];
extern u32 lbl_1_rodata_1C488[6];
s32 fn_1_2ED308(s32 a, void *b, void *c, s32 d, u32 *e, s32 f, s32 g);
void fn_1_2DCC18();
void *fn_1_236CD0(u32 size, s32 align);
void *fn_1_2E030C(QNode *node);
s32 fn_1_2DA8F8(void *p);
void fn_1_2E7638(void **p);
void fn_1_2C91C4(s32 v);
void fn_1_2D49B0(s32 *a, s32 *b);
s32 fn_1_2BB048(void *a0, void *a1, s32 *out5, s32 **out6);
}

s32 fn_1_2BB048(void *a0, void *a1, s32 *out5, s32 **out6) {
    u32 local[6];
    QNode *node;
    s32 dead1;
    s32 dead2;
    s32 r;
    s32 i;
    s32 n;
    s32 total;
    void *arr;

    *out5 = 0;
    *out6 = 0;
    local[0] = lbl_1_rodata_1C488[0];
    local[1] = lbl_1_rodata_1C488[1];
    local[2] = lbl_1_rodata_1C488[2];
    local[3] = lbl_1_rodata_1C488[3];
    local[4] = lbl_1_rodata_1C488[4];
    local[5] = lbl_1_rodata_1C488[5];
    r = fn_1_2ED308(3, a0, a1, 0, local, 0, 0);
    if (r == 0) {
        fn_1_2DCC18();
        n = *(s32 *)(lbl_1_bss_673E0 + 0xA4C);
        *out5 = n;
        total = n * 3;
        *out6 = (s32 *)fn_1_236CD0(total * 4, 0x12);
        i = 0;
        node = *(QNode **)(lbl_1_bss_673E0 + 0xA18);
        while (node != 0 && node->next != 0) {
            arr = fn_1_2E030C(node);
            if (arr != 0) {
                QElem **p = (QElem **)((u8 *)arr + 4);
                while (*p != 0) {
                    s32 v = fn_1_2DA8F8((*p)->f8);
                    (*out6)[i++] = v;
                    p++;
                }
            }
            fn_1_2E7638(&arr);
            node = node->next;
        }
    }
    fn_1_2C91C4(0);
    fn_1_2D49B0(&dead1, &dead2);
    return r == 0;
}
