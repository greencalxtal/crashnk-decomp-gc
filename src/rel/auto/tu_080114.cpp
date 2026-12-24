// REL unit .text 0x80114..0x801E8: ghost unlock check and flag reset.

#include "rel/progress_state.h"

struct Ghosts {
    u8 pad0[0x1C];
    u8 x1C;
};

extern "C" {
extern void* lbl_1_bss_53058;
extern char lbl_1_data_EC04[]; // "GhostNTropy"
extern char lbl_1_data_EC10[]; // "GhostRealVelo"
u8 fn_1_87758(void* a, char* name);
void fn_1_87878(void* a);
void fn_1_1D4984(void* a);

void fn_1_80114(Self* self, char* name) {
    if (fn_1_87758(self->x38, name)) {
        if (strncmp(lbl_1_data_EC04, name, 11) == 0 || strncmp(lbl_1_data_EC10, name, 13) == 0) {
            fn_1_1D4984(lbl_1_bss_53058);
        }
    }
    fn_1_87878(self->x38);
}

u8 fn_1_801A8(Self* self) {
    fn_1_87878(self->x38);
    u8 old = ((Ghosts*)self->x38)->x1C;
    ((Ghosts*)self->x38)->x1C = 0;
    return old;
}
}
