// REL unit .text 0x7F84C..0x7FEC0: awards the events of the finished race.
// RunList is fn_1_7F734 (table variant), inlined by retail.

#include "rel/progress_state.h"

extern "C" {
char* fn_1_81E1C(Self* self, char* list, char* out, s32 size);
int strcmp(const char* a, const char* b);
u8 fn_1_866AC(void* table, char* name);
u8 fn_1_8170C(Self* self, s32 a);
s32 fn_1_81964(Self* self);
s32 fn_1_7FF50(Self* self, s32 kind);
}

static inline bool RunList(Self* self, char* list, char* strings) {
    bool result = false;
    char name[0x40];
    while (list) {
        list = fn_1_81E1C(self, list, name, 0x40);
        if (strcmp(name, strings + 0xE4) == 0 || name[0] == 0) {
            return 0;
        }
        result = fn_1_866AC(self->x14, name) || result;
    }
    return result;
}

extern "C" bool fn_1_7F84C(Self* self) {
    char* strings = lbl_1_data_EA78;
    if (self->x1B4[0]) {
        RunList(self, self->x1B4, strings);
        self->x1B4[0] = 0;
    }
    if (!fn_1_8170C(self, lbl_1_bss_28B0->x17C)) {
        if (self->x1F8) {
            if (self->xB4 || lbl_1_bss_28B0->x184 == 6) {
                fn_1_866AC(self->x14, strings + 0xE8); // "ShortVeloChallenge"
            } else {
                self->xB4 = 1;
                fn_1_866AC(self->x14, strings + 0xFC); // "VeloChallenge"
            }
            return 1;
        }
        return 0;
    }
    s32 index = fn_1_81964(self);
    if (index != -1 && self->x1F8) {
        s32 a = fn_1_7FF50(self, 4);
        s32 b = fn_1_7FF50(self, 3);
        a = a + fn_1_7FF50(self, 5);
        a = b + a;
        s32 c = fn_1_7FF50(self, 5);
        s32 wins = c + fn_1_7FF50(self, 4);
        self->x1F8 = 0;
        if (!self->x1F9) {
            fn_1_866AC(self->x14, strings + 0x10C); // "VeloLoss"
        } else if (wins == 13) {
            fn_1_866AC(self->x14, strings + 0x118); // "VeloWinBonus"
            self->xB5 = 1;
        } else if (a == 13) {
            fn_1_866AC(self->x14, strings + 0x128); // "VeloWinComplete"
            self->xB5 = 1;
        } else {
            fn_1_866AC(self->x14, strings + 0x138); // "VeloWinNotComplete"
        }
    }
    if (index != -1 && self->x188 != 0) {
        switch (self->x188) {
        case 2:
            switch (self->xB1) {
            case 0:
                break;
            case 1:
                return RunList(self, strings + 0x14C, strings); // "EarthBossWin"
            case 2:
                return RunList(self, strings + 0x15C, strings); // "BarinBossWin"
            case 3:
                return RunList(self, strings + 0x16C, strings); // "FenomBossWin"
            case 4:
                return RunList(self, strings + 0x17C, strings); // "TekneeBossWin"
            }
            break;
        case 1:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            return RunList(self, self->x34->table[index].x20, strings);
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            return RunList(self, self->x34->table[index].x28, strings);
        case 3:
        case 4:
        case 5:
            return RunList(self, self->x34->table[index].x24, strings);
        }
    }
    return 0;
}
