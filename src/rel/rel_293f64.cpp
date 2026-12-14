// REL unit .text 0x293F64..0x294064 (carved from auto/tu_293f64):
// fn_1_293F64 releases the +0x80 object through slot 2, stores the
// kind at +0x84, then for kind 0 stands down to a null +0x80 when
// +0xA4 is set or allocates the 8-byte stamped object (3CF0/369F8/
// 39288 chain), and for kind 1 allocates the 0x38 object and calls
// fn_1_2F30D4 on it.  EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_369F8[];
extern char lbl_1_data_39288[];
extern char lbl_1_data_3CF0[];

typedef void (*Slot2Fn)(void *self, s32 one);

extern "C" {
void fn_1_293F64(void *arg0, s32 arg1);
void *fn_1_236D64(unsigned int size, int align);
void fn_1_2F30D4(void *arg0);

void fn_1_293F64(void *arg0, s32 arg1) {
    void *obj = *(void **)((char *)arg0 + 0x80);
    if (obj != NULL) {
        ((Slot2Fn *)(*(void **)obj))[2](obj, 1);
    }
    *(s32 *)((char *)arg0 + 0x84) = arg1;
    switch (arg1) {
    case 0:
        if (*(u8 *)((char *)arg0 + 0xa4) != 0) {
            *(u8 *)((char *)arg0 + 0xa5) = 1;
            *(void **)((char *)arg0 + 0x80) = NULL;
            return;
        }
        {
            void *tmp = fn_1_236D64(8, 0xF);
            *(u32 *)((char *)tmp + 0x4) = 8;
            if (tmp != NULL) {
                *(void **)((char *)tmp + 0x0) = &lbl_1_data_3CF0;
                *(void **)((char *)tmp + 0x0) = &lbl_1_data_369F8;
                *(void **)((char *)tmp + 0x0) = &lbl_1_data_39288;
            }
            *(void **)((char *)arg0 + 0x80) = tmp;
            return;
        }
    case 1:
        {
            void *tmp = fn_1_236D64(0x38, 0xF);
            *(u32 *)((char *)tmp + 0x4) = 0x38;
            if (tmp != NULL) {
                fn_1_2F30D4(tmp);
            }
            *(void **)((char *)arg0 + 0x80) = tmp;
            return;
        }
    }
}
}
