// REL unit .text 0x26B3C..0x26BF4 (inside auto/tu_0269ac): builds a find
// cursor over a container (self->0 from a->4) and walks it while the next
// element is above the current one, stopping at the first element whose mask
// intersects, whose kind equals, or at the end.

extern "C" {
void fn_1_26994(int* out, char* container);
void fn_1_269A0(int* out, char* container);

void fn_1_26B3C(char* self, char* a, int mask, char kind) {
    *(char**)self = *(char**)(a + 4);
    *(int*)(self + 4) = 0;
    *(int*)(self + 8) = mask;
    *(char*)(self + 0xC) = kind;
    int it;
    fn_1_26994(&it, *(char**)self);
    *(int*)(self + 4) = it;
    while (1) {
        int next;
        fn_1_269A0(&next, *(char**)self);
        int cur = *(int*)(self + 4);
        if (!(next > cur))
            break;
        char* node = (char*)cur;
        char* info = *(char**)(node + 8);
        if (mask == -1)
            break;
        if (mask & *(int*)(info + 0xC))
            break;
        if (kind == *(char*)(info + 8))
            break;
        *(int*)(self + 4) = *(int*)node;
    }
}
}
