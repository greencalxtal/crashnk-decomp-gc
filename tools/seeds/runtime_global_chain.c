/* MSL global destructor chain runtime (CodeWarrior).
 * Seed for the mwcc version sweep: __destroy_global_chain + __register_global_object,
 * retail at .text:0x80006AE0..0x80006B40. */

typedef struct __global_destructor_chain {
    struct __global_destructor_chain* next;
    void* destructor;
    void* object;
} __global_destructor_chain;

__global_destructor_chain* __global_destructor_chain_table;

void __destroy_global_chain(void) {
    while (__global_destructor_chain_table != 0) {
        __global_destructor_chain* p = __global_destructor_chain_table;
        __global_destructor_chain_table = p->next;
        ((void (*)(void*, int))p->destructor)(p->object, -1);
    }
}

void __register_global_object(void* object, void* destructor, void* chain) {
    __global_destructor_chain* p = (__global_destructor_chain*)chain;
    p->next = __global_destructor_chain_table;
    p->destructor = destructor;
    p->object = object;
    __global_destructor_chain_table = p;
}
