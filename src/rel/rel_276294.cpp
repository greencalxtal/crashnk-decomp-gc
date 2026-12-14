// REL unit .text 0x276294..0x27647C: map-with-free-list
// element lookup/insert for 0x18-byte elements.
// fn_1_277164 finds the node for key (arg2) in the map
// at arg0+0x30; a hit returns data[key]*0x18 element
// with *flag=1. On a miss (*flag=0): when count at
// +0x28 is below capacity +0x40, pop a free index
// from +0x1C (growing the +8 list via fn_1_277900 and
// refilling +0x14 via fn_1_2783EC when empty), insert
// the key node via fn_1_277074, stamp the element,
// and append its +0x14 slot via fn_1_277A6C. When
// full, recycle the slot from fn_1_278514, erase its
// old node via fn_1_2782F8 and reuse it.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void* fn_1_276294(void* arg0, s8* flag, void* key);
void fn_1_277164(void** out, void* map, void* key);
void* fn_1_277074(void* map, void* key);
void fn_1_277900(void* list, u32 count);
void fn_1_277A6C(void* vec, void* pos, s32 n, void** value,
                 void* spare);
void fn_1_2782F8(void* self, void** ref);
void fn_1_278398(void* vec, void* pos);
void fn_1_2783EC(void* vec, s32* value);
void* fn_1_278514(void* vec);
}

extern "C" void* fn_1_276294(void* arg0_, s8* flag, void* key) {
    char* arg0 = (char*)arg0_;
    char* node;
    fn_1_277164((void**)&node, arg0 + 0x30, key);
    if (node != arg0 + 0x34) {
        char* elem = *(char**)(arg0 + 0x10) +
                     *(s32*)(node + 0x18) * 0x18;
        *(void**)(elem + 0x14) = *(void**)(arg0 + 0x44);
        *flag = 1;
        return elem;
    }
    *flag = 0;
    if (*(u32*)(arg0 + 0x28) < *(u32*)(arg0 + 0x40)) {
        void* keyCopy[2];
        keyCopy[0] = *(void**)((char*)key + 0);
        keyCopy[1] = *(void**)((char*)key + 4);
        (void)keyCopy;
        if (*(u32*)(arg0 + 0x18) == 0) {
            s32 oldCap = *(s32*)(arg0 + 0xC);
            s32 newCap = oldCap * 2;
            s32 i;
            fn_1_277900(arg0 + 8, newCap);
            for (i = oldCap; i < newCap; i++) {
                fn_1_2783EC(arg0 + 0x14, &i);
            }
        }
        {
            void* idxPtr = *(void**)(arg0 + 0x1C);
            s32 idx = *(s32*)idxPtr;
            char* elem;
            char* slotPtr;
            fn_1_278398(arg0 + 0x14, idxPtr);
            *(void**)((char*)fn_1_277074(arg0 + 0x30, key) + 8) =
                (void*)idx;
            elem = *(char**)(arg0 + 0x10) + idx * 0x18;
            *(void**)(elem + 0x14) = *(void**)(arg0 + 0x44);
            slotPtr = elem + 0x14;
            fn_1_277A6C(arg0 + 0x24,
                        *(char**)(arg0 + 0x2C) +
                            *(s32*)(arg0 + 0x28) * 0x18,
                        1, (void**)&slotPtr,
                        *(void**)(arg0 + 0x10));
            return elem;
        }
    }
    {
        char* recycled = (char*)fn_1_278514(arg0 + 0x24);
        char* oldNode;
        void* ref;
        fn_1_277164((void**)&oldNode, arg0 + 0x30, recycled + 8);
        ref = oldNode;
        fn_1_2782F8(arg0 + 0x30, &ref);
        *(void**)((char*)fn_1_277074(arg0 + 0x30, key) + 8) =
            *(void**)(recycled + 0x10);
        *(void**)(recycled + 0xC) =
            *(void**)((char*)key + 4);
        *(void**)(recycled + 8) =
            *(void**)((char*)key + 0);
        *(void**)*(void**)recycled = *(void**)(arg0 + 0x44);
        return *(char**)(arg0 + 0x10) +
               *(s32*)(recycled + 0x10) * 0x18;
    }
}
