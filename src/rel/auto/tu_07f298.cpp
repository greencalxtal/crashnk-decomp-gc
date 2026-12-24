// REL unit .text 0x7F298..0x7F828: destroy, start and finish of the progression
// state object, and the ';' separated event list runner (fn_1_7F734).

#include "rel/progress_state.h"

extern "C" {
extern void* lbl_1_bss_E78;
extern char lbl_1_data_EB38[]; // "gameprogression/percentcomplete.csv"
extern char lbl_1_data_EB5C[]; // "0"

Self* fn_1_84C98(void* p, s16 flags);
void fn_1_84550(void* p, s16 flags);
void fn_1_841BC(void* p, s16 flags);
void fn_80006E00(void* p);
void fn_1_8394C(void* p, void* arg);
void fn_1_84D04(void* p, void* arg);
void fn_1_84220(void* p, void* arg);
void fn_1_85204(void* p, void* arg);
void fn_1_85CB0(void* p, void* arg);
void fn_1_862F0(void* p, void* arg);
void fn_1_8947C(void* p, void* arg);
void fn_1_8989C(void* p, void* arg);
void fn_1_89D4C(void* p, void* arg);
void fn_1_8A030(void* p, void* arg);
void fn_1_8A3A0(void* p, void* arg);
void fn_1_8A61C(void* p, void* arg);
void fn_1_87114(void* p, void* arg);
void fn_1_869CC(void* p, void* arg);
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void fn_1_839A0(void* p);
void fn_1_84EE0(void* p);
void fn_1_842BC(void* p);
void fn_1_8526C(void* p);
void fn_1_85E48(void* p);
void fn_1_86344(void* p);
void fn_1_894E4(void* p);
void fn_1_89910(void* p);
void fn_1_89DC0(void* p);
void fn_1_8A0A4(void* p);
void fn_1_8A414(void* p);
void fn_1_8A6C8(void* p);
void fn_1_873B0(void* p);
void fn_1_86A40(void* p);
void* fn_1_6EE4(void* g, char* name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
void fn_1_845EC(void* p, void* arg);
s32 fn_1_84E04(void* p, s32 a, s32 b, void* progress);
char* fn_1_81E1C(Self* self, char* list, char* out, s32 size);
int strcmp(const char* a, const char* b);
u8 fn_1_866AC(void* table, char* name);
u8 fn_1_85D18(void* a, char* s, s32 b);

Self* fn_1_7F298(Self* self, s16 flags) {
    if (self) {
        ((Sub*)self->x3C)->release();
        ((Sub*)self->x38)->release();
        ((Sub*)self->x30)->release();
        ((Sub*)self->x34)->release();
        ((Sub*)self->x24)->release();
        ((Sub*)self->x28)->release();
        ((Sub*)self->x2C)->release();
        ((Sub*)self->x20)->release();
        ((Sub*)self->x1C)->release();
        ((Sub*)self->x10)->release();
        ((Sub*)self->x14)->release();
        ((Sub*)self->x18)->release();
        fn_1_84C98(self->xC, -1);
        self->heap->free(self->xC);
        fn_1_84550(self->x8, -1);
        self->heap->free(self->x8);
        fn_1_841BC(self->x4, -1);
        self->heap->free(self->x4);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

void fn_1_7F440(Self* self, void* arg) {
    fn_1_8394C(self->x34, arg);
    fn_1_84D04(self->xC, arg);
    fn_1_84220(self->x4, arg);
    fn_1_85204(self->x10, arg);
    fn_1_85CB0(self->x18, arg);
    fn_1_862F0(self->x14, arg);
    fn_1_8947C(self->x1C, arg);
    fn_1_8989C(self->x20, arg);
    fn_1_89D4C(self->x24, arg);
    fn_1_8A030(self->x28, arg);
    fn_1_8A3A0(self->x2C, arg);
    fn_1_8A61C(self->x30, arg);
    fn_1_87114(self->x38, arg);
    fn_1_869CC(self->x3C, arg);
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_EB38, arg, 0, 0, 0, 0, 0, 0);
}

void fn_1_7F550(Self* self) {
    fn_1_839A0(self->x34);
    fn_1_84EE0(self->xC);
    fn_1_842BC(self->x4);
    fn_1_8526C(self->x10);
    fn_1_85E48(self->x18);
    fn_1_86344(self->x14);
    fn_1_894E4(self->x1C);
    fn_1_89910(self->x20);
    fn_1_89DC0(self->x24);
    fn_1_8A0A4(self->x28);
    fn_1_8A414(self->x2C);
    fn_1_8A6C8(self->x30);
    fn_1_873B0(self->x38);
    fn_1_86A40(self->x3C);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_EB38);
    s32 rows = fn_1_179780(reader, 0, 0);
    self->x1DC = fn_1_1798B0(reader, 1, 1);
    self->x1E0 = fn_1_1798B0(reader, 2, 1);
    self->x1E4 = fn_1_1798B0(reader, 3, 1);
    self->x1F0 = fn_1_1798B0(reader, 4, 1);
    self->x1E8 = fn_1_1798B0(reader, 5, 1);
    self->x1EC = fn_1_1798B0(reader, 6, 1);
    if (rows < 2) {
        self->x1F4 = 99;
    } else {
        self->x1F4 = fn_1_179780(reader, 7, 1);
    }
    fn_1_179630(reader, -1);
    (*(Heap**)reader)->free(reader);
    fn_1_845EC(self->x8, self->x34->xC);
}

s32 fn_1_7F6F0(Self* self, s32 a, s32 b, s32 c) {
    switch (b) {
    case 0:
        return fn_1_84E04(self->xC, a, c, self->x8);
    default:
        return 1;
    }
}

bool fn_1_7F734(Self* self, char* list, u8 table) {
    char name[0x40];
    bool result = false;
    while (list) {
        list = fn_1_81E1C(self, list, name, 0x40);
        if (strcmp(name, lbl_1_data_EB5C) == 0 || name[0] == 0) {
            return 0;
        }
        if (table) {
            result = fn_1_866AC(self->x14, name) || result;
        } else {
            result = fn_1_85D18(self->x18, name, 0) || result;
        }
    }
    return result;
}
}
