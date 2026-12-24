// cri unit .text 0x801CC888-0x801CCA44
// CRI player: typed queries through fn_801DA100 (stream 3).

extern "C" {
int fn_801D862C(void* self, int k);
int fn_801DA100(void* self, int a, int b, int c, int d);
}

static inline int query(void* self, int code, int arg) {
    int v = fn_801DA100(self, 3, code, arg, 0);
    int r = 0;
    if (v != 0) r = v;
    return r;
}

extern "C" int fn_801CC888(void* self, int arg) {
    if (fn_801D862C(self, 6) == 0) return 0;
    return query(self, 8, arg);
}

extern "C" int fn_801CC900(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    return query(self, 7, 0);
}

extern "C" int fn_801CC96C(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    return query(self, 6, 0);
}

extern "C" int fn_801CC9D8(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    return query(self, 5, 0);
}
