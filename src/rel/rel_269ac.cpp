// REL unit .text 0x269AC..0x26A64 (inside auto/tu_0269ac): erases the entry of
// the self->4 container that the cursor a selects (mask/kind walk), unlinks it
// from the doubly linked list and decrements self->0x14.

extern "C" {
void fn_1_26994(int* out, char* container);
void fn_1_269A0(int* out, char* container);

void fn_1_269AC(char* self, char* a) {
    char* saved4 = *(char**)(a + 4);
    *(int*)(a + 4) = *(int*)(*(char**)(a + 4));
    while (1) {
        int next;
        fn_1_269A0(&next, *(char**)a);
        int cur = *(int*)(a + 4);
        if (next == cur)
            break;
        char* node = (char*)cur;
        char* info = *(char**)(node + 8);
        if (*(int*)(a + 8) == -1)
            break;
        if (*(int*)(a + 8) & *(int*)(info + 0xC))
            break;
        if (*(char*)(a + 0xC) == *(char*)(info + 8))
            break;
        *(int*)(a + 4) = *(int*)node;
    }
    char* list = *(char**)(self + 4);
    char* key = *(char**)(saved4 + 8);
    int it;
    fn_1_26994(&it, list);
    char* node = (char*)it;
    while (1) {
        int end;
        fn_1_269A0(&end, list);
        if (node == (char*)end)
            break;
        if (*(char**)(node + 8) == key) {
            int nxt;
            fn_1_269A0(&nxt, list);
            if (node == (char*)nxt)
                continue;
            char* prev = *(char**)(list + 8);
            char* cur = node;
            node = *(char**)(node + 0);
            if (cur == prev)
                *(char**)(list + 8) = node;
            *(char**)(*(char**)(cur + 0) + 4) = *(char**)(cur + 4);
            *(char**)(*(char**)(cur + 4) + 0) = *(char**)(cur + 0);
            *(char**)(cur + 0) = *(char**)(list + 0xC);
            *(char**)(cur + 4) = *(char**)(*(char**)(list + 0xC) + 4);
            *(char**)(*(char**)(*(char**)(list + 0xC) + 4) + 0) = cur;
            *(char**)(*(char**)(list + 0xC) + 4) = cur;
            *(char**)(list + 0xC) = cur;
            *(int*)(list + 0x14) = *(int*)(list + 0x14) - 1;
            continue;
        }
        node = *(char**)(node + 0);
    }
}
}
