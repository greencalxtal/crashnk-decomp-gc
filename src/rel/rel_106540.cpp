// REL unit .text 0x106540..0x106A44 (game audio): sound entry constructor.

#include "rel/sound_entry.h"

SoundEntry* fn_1_106540(SoundEntry* self, Heap* heap, void* table, s32 row, u8 is3d, u8 checkName) {
    char text[0x20];
    SoundStrings* data = &lbl_1_data_15D50;

    self->heap = heap;
    fn_1_179B38(table, row, 0, self->name, 0x20);
    fn_1_179B38(table, row, 1, text, 0x20);
    if (strcmp(text, data->type1) == 0) {
        self->mode = 1;
    } else if (strcmp(text, data->type2) == 0) {
        self->mode = 2;
    } else if (strcmp(text, data->type3) == 0) {
        self->mode = 3;
    } else {
        self->mode = 0;
    }

    if (checkName && strncmp(self->name, data->prefix, 7) == 0) {
        s32 len = strlen(self->name) - 1;
        if ((strncmp(self->name, lbl_1_data_5120[0], len) != 0 &&
             strncmp(self->name, lbl_1_data_5120[1], len) != 0 &&
             strncmp(self->name, lbl_1_data_5120[2], len) != 0) ||
            (lbl_1_bss_730->unkA70 != 0 &&
             (strncmp(self->name, data->name1, len) == 0 || strncmp(self->name, data->name2, len) == 0))) {
            self->mode = 3;
        }
    }

    self->fixedPan = is3d;
    s32 count = fn_1_179780(table, row, 2);
    fn_1_179B38(table, row, 4, text, 0x20);
    fn_1_1038D8(text, &self->pitchBase);
    fn_1_179B38(table, row, 5, text, 0x20);
    fn_1_1038D8(text, &self->volBase);

    u32 columnB = 7;
    s32 column3d = 0;
    s32 column = 8;
    if (is3d) {
        self->minDist = fn_1_1798B0(table, row, 8);
        self->maxDist = fn_1_1798B0(table, row, 9);
        self->params[0] = fn_1_1798B0(table, row, 10);
        self->params[1] = fn_1_1798B0(table, row, 11);
        self->params[2] = fn_1_1798B0(table, row, 12);
        column3d = 13;
        column = 14;
    }
    self->surroundScale = fn_1_1798B0(table, row, column + 1);

    bool audible = lbl_1_rodata_15E68 != self->surroundScale;
    u8 surround = lbl_1_bss_43CDC->surround;
    if ((!surround || audible) && self->mode != 3) {
        self->voices[0] = new (self->heap->alloc(sizeof(Voice))) Voice(self->heap);
        fn_1_10829C(self->voices[0], table, row, 3, surround ? 0 : is3d, self->mode == 2, column3d, 6, columnB,
                    column);
    } else {
        count = 0;
    }

    s32 i;
    for (i = 1; i < count; i++) {
        self->voices[i] = new (self->heap->alloc(sizeof(Voice))) Voice(*self->voices[0]);
    }
    for (i = count; i < 12; i++) {
        self->voices[i] = 0;
    }
    return self;
}
