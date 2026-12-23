// REL unit .text 0x22D004..0x22D0A0: index of the named entry in a holder's
// list (-1 if absent). Names are placeholders; offsets come from retail.

extern "C" {
int strcmp(const char* a, const char* b);
extern char* lbl_801FC674; // empty-string fallback
}

struct Named {
    char pad0[8];
    char* name; // 0x08
};
struct NamedList {
    char pad0[8];
    int count; // 0x08
    char pad0C[4];
    Named** data; // 0x10
};
struct Holder {
    char pad0[0x14];
    NamedList* list; // 0x14
};

extern "C" int fn_1_22D004(Holder* self, const char* name) {
    for (int i = 0; i < self->list->count; i++) {
        Named* e = self->list->data[i];
        if (e) {
            const char* s = e->name;
            if (!s) s = lbl_801FC674;
            if (strcmp(s, name) == 0) return i;
        }
    }
    return -1;
}
