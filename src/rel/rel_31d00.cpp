// main_rel unit .text 0x31D00-0x31D3C
// fn_1_31D00 (0x3C): init of a 0x10-byte node. Word 0 = argument, word 4 is
// written three times (the label addresses; the last one wins), byte 8 = 7,
// word 0xC = 0.
#include "dolphin/types.h"

extern char lbl_1_data_35B8;
extern char lbl_1_data_35C8;
extern char lbl_1_data_3828;

struct Node31D00 {
    s32 f00;
    void* f04;
    u8 f08;
    u8 pad09[3];
    s32 f0c;
};

extern "C" void* fn_1_31D00(Node31D00* self, s32 arg) {
    self->f00 = arg;
    self->f04 = &lbl_1_data_35B8;
    self->f04 = &lbl_1_data_35C8;
    self->f08 = 7;
    self->f0c = 0;
    self->f04 = &lbl_1_data_3828;
    return self;
}
