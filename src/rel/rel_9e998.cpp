// REL unit .text 0x9E998..0x9EA7C: event handler; for event type 6 looks up a
// name through fn_1_231510 and dispatches on the id at +0x98 of the target.
// r3 (first argument) is unused.

extern "C" {
int strncmp(const char*, const char*, unsigned);
char* fn_1_231510(void* table, int id);
void fn_1_8196C(void* a, char* name);
void fn_1_80B14(void* a);
void fn_1_CBBD4(unsigned id, int arg, int same, int first);

extern char lbl_1_data_FE60[];
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_1ED2C;

struct Target {
    char pad[0x94];
    int f94;
    unsigned f98;
};
struct Src {
    int f0;
    int pad;
    Target* f8;
};
struct Ev {
    char pad[0x24];
    int type;  // 0x24
    char pad2[0x38 - 0x28];
    int f38;
};

void fn_1_9E998(int, Src* src, Ev* ev) {
    char* d = lbl_1_data_FE60;
    if (ev->type == 6) {
        int arg = ev->f38;
        int first = src->f0 == 0 ? 1 : 0;
        char* name = fn_1_231510(lbl_1_bss_60E68, src->f8->f94);
        int same = strncmp(name, d + 0xE8, 14) == 0 ? 1 : 0;
        unsigned id = src->f8->f98;
        if (id == *(unsigned*)(d + 0xD0)) {
            fn_1_8196C(lbl_1_bss_1ED2C, name);
        } else if (id == *(unsigned*)(d + 0xE4)) {
            if ((unsigned char)first)
                fn_1_80B14(lbl_1_bss_1ED2C);
        } else {
            fn_1_CBBD4(id, arg, same, first);
        }
    }
}
}
