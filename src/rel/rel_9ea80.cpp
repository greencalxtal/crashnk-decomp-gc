// REL unit .text 0x9EA80..0x9EB40: two accessors on a container with an
// element count at +0x2C and per-element id (+0x94) / value (+0x98) fields.

extern "C" {
struct Elem {
    char pad[0x94];
    unsigned f94;
    int f98;
};
struct Cont {
    char pad[0x2C];
    int count;  // 0x2C
};
Elem* fn_1_235C98(Cont* c, int i);
void fn_1_235AC0(Cont* c, int i);
int fn_1_235D3C(void* arg0, void* arg1);

// removes the first element whose id (+0x94) equals id
void fn_1_9EA80(Cont* c, unsigned id) {
    int n = c->count;
    for (int i = 0; i < n; i++) {
        if (id == fn_1_235C98(c, i)->f94) {
            fn_1_235AC0(c, i);
            return;
        }
    }
}

void fn_1_9EAF4(Cont* c, int a2, int v) {
    int i = fn_1_235D3C(c, (void*)a2);
    fn_1_235C98(c, i)->f98 = v;
}
}
