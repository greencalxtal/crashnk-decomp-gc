// REL unit .text 0x4E2E4..0x4E37C (inside auto/tu_04e0e8): intrusive list
// splice: takes the node at the list end, unlinks it, relinks it at the head
// with the given value and bumps the list count.

extern "C" void fn_1_4E2E4(char* self, int value) {
    char* list = *(char**)(*(char**)(self + 4) + 4);
    char* node = *(char**)(list + 0xC);
    *(char**)(list + 0xC) = *(char**)(node);
    char* t = *(char**)(list + 0xC);
    *(char**)(t + 4) = *(char**)(node + 4);
    t = *(char**)(list + 0xC);
    *(char**)(*(char**)(t + 4)) = t;
    *(int*)(node + 8) = value;
    *(char**)(node) = *(char**)(list + 8);
    *(char**)(node + 4) = *(char**)(*(char**)(list + 8) + 4);
    *(char**)(*(char**)(*(char**)(list + 8) + 4)) = node;
    *(char**)(*(char**)(list + 8) + 4) = node;
    *(char**)(list + 8) = node;
    *(int*)(list + 0x14) = *(int*)(list + 0x14) + 1;
}
