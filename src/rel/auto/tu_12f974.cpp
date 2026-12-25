// REL unit .text 0x12F974..0x12FA68: loads hud/postrace_base.csv into the
// screen's key table.
#include "rel/postrace_dtor.h"

typedef unsigned char u8;

extern "C" {
void* fn_1_6EE4(void* g, char* name);
void fn_1_1340A0(u8* self);
s32 fn_1_1796E8(void* reader);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
void fn_1_1322A0(u8* self, const char* key, const char* value);
void fn_1_179630(void* reader, s32 flags);
extern void* lbl_1_bss_E78;
extern char lbl_1_data_176D0;
}

extern "C" void fn_1_12F974(void* self) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, &lbl_1_data_176D0);
    fn_1_1340A0(*(u8**)((char*)self + 4) + 0x5C);
    s32 rows = fn_1_1796E8(reader);
    for (s32 i = 0; i < rows; i++) {
        if (!fn_1_179E94(reader, i, 0)) {
            char key[0x40];
            char value[0x40];
            fn_1_179B38(reader, i, 0, key, 0x40);
            fn_1_179B38(reader, i, 1, value, 0x40);
            fn_1_1322A0(*(u8**)((char*)self + 4) + 0x5C, key, value);
        }
    }
    fn_1_179630(reader, -1);
    (*(Pool**)reader)->free_((Item*)reader);
}
