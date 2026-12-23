// REL unit .text 0x23AD94..0x23AE4C: unlinks the node at *arg1
// when it is the head at arg0+8 (following the +4 node's *0
// chain to its tail, or the +8 masked-link chain to its
// fixpoint), then releases the node through fn_1_23AEB0 and
// fn_1_236D24 and decrements the count at arg0+0.

typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_23AD94(void* arg0, void** arg1);
void fn_1_23AEB0(void* node, void* arg);
void fn_1_236D24(void* p);
}

extern "C" void fn_1_23AD94(void* arg0_, void** arg1) {
    char* arg0 = (char*)arg0_;
    void* node = *arg1;
    if (node == *(void**)(arg0 + 8)) {
        void* next = *(void**)((char*)node + 4);
        if (next != 0) {
            void* cur = next;
            for (;;) {
                void* nxt = *(void**)cur;
                if (nxt == 0) {
                    break;
                }
                cur = nxt;
            }
            *arg1 = cur;
        } else {
            for (;;) {
                void* cur = *arg1;
                char* masked = (char*)((u32)*(void**)((char*)cur + 8) & 0xFFFFFFFEu);
                if ((void*)cur == *(void**)masked) {
                    *arg1 = masked;
                    break;
                }
                *arg1 = masked;
            }
        }
        *(void**)(arg0 + 8) = *arg1;
    }
    fn_1_23AEB0(node, *(void**)(arg0 + 4));
    fn_1_236D24(node);
    *(s32*)(arg0 + 0) = *(s32*)(arg0 + 0) - 1;
}
