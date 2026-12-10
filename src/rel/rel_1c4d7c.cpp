// REL unit .text 0x1C4D7C..0x1C4E18 (auto/tu_1c4d7c).
// Releases every element of the container at self+0x1C: the count is at
// object+8, fn_8011302C(&item, self, count-1-i) fetches each one, and its
// reference count at item+4 is decremented; when the low 23 bits are zero the
// element is freed. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_1c4d7c.s.
extern "C" {
void fn_8011302C(void** out, void* self, int index);
void fn_800590E4(void* item);

void fn_1_1C4D7C(void* self) {
    void* object = *(void**)((char*)self + 0x1C);
    int count = object != 0 ? *(int*)((char*)object + 8) : 0;
    int i;

    for (i = 0; i < count; i++) {
        void* item = 0;
        fn_8011302C(&item, self, count - i - 1);
        if (item != 0) {
            int* ref = (int*)((char*)item + 4);
            *ref -= 1;
            if ((*ref & 0x7FFFFF) == 0) {
                fn_800590E4(item);
            }
        }
    }
}
}
