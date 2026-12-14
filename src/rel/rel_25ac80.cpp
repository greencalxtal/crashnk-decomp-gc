// REL unit .text 0x25AC80..0x25ADA4: fn_1_25AC80 calls
// slot +0x24 on self when its fourth argument (r6) is 1,
// then slot +0xC and fn_1_2A6B1C(self,1) when
// *(self+0x24) is null; always returns null.
// fn_1_25ACF4 is a find-or-insert over the tree at
// arg0+4 (key at node+0xC, children at +0/+4): descends
// recording the last node with key <= *arg1, returns
// found+0xC on an exact key match, otherwise inserts
// through fn_1_25AFD4(arg0,prev,flag5,flag6,&tmp) with
// tmp = {*arg1, lbl_1_data_358E4} and returns arg0+0xC.

typedef signed int s32;

extern s32 lbl_1_data_358E4;

typedef void* (*SlotRetFn)(void* self);

extern "C" {
void* fn_1_25AC80(void* self, void* arg1, void* arg2, s32 arg3);
void* fn_1_25ACF4(void* arg0, s32* keyPtr);
void fn_1_2A6B1C(void* self, int one);
void fn_1_25AFD4(void* self, void* node, s32 flag5, s32 flag6, void* tmp);
}

extern "C" void* fn_1_25AC80(void* self, void* arg1, void* arg2, s32 arg3) {
    (void)arg1;
    (void)arg2;
    if (arg3 == 1) {
        ((SlotRetFn*)(*(char**)self))[9](self);
        if (*(void**)((char*)self + 0x24) == 0) {
            ((SlotRetFn*)(*(char**)self))[3](self);
            fn_1_2A6B1C(self, 1);
        }
    }
    return 0;
}

extern "C" void* fn_1_25ACF4(void* arg0_, s32* keyPtr) {
    char* arg0 = (char*)arg0_;
    s32 key = *keyPtr;
    char* prev = arg0 + 4;
    char* found = 0;
    s32 flag5 = 1;
    s32 flag6 = 1;
    char* node = *(char**)(arg0 + 4);
    while (node != 0) {
        s32 nodeKey = *(s32*)(node + 0xC);
        prev = node;
        if (key >= nodeKey) {
            found = node;
            node = *(char**)(node + 4);
            flag5 = 0;
            flag6 = 0;
        } else {
            node = *(char**)(node + 0);
            flag5 = 1;
        }
    }
    if (found != 0 && *(s32*)(found + 0xC) >= key) {
        return found + 0xC;
    }
    s32 tmp[2];
    tmp[0] = key;
    tmp[1] = lbl_1_data_358E4;
    fn_1_25AFD4(arg0_, prev, flag5, flag6, tmp);
    return arg0 + 0xC;
}
