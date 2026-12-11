// REL unit .text 0x13AE44..0x13AEC4 (inside auto/tu_13ae44): deleting
// destructor of a list owner: walks self->4, destroys each node's object and
// releases the node through vtable slot 0x2C, then deletes self when flag > 0.

extern "C" {
void fn_1_13A6D8(void*);
void fn_80006E00(void*);

char* fn_1_13AE44(char* self, short flag) {
    if (self != 0) {
        char* node = *(char**)(self + 4);
        while (node != 0) {
            fn_1_13A6D8(*(void**)node);
            char* next = *(char**)(node + 4);
            void* owner = *(void**)self;
            (*(void (**)(void*, char*))(*(char**)owner + 0x2C))(owner, node);
            node = next;
        }
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
