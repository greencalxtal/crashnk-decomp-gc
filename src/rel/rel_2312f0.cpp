// REL unit .text 0x2312F0..0x23147C: finds key in self's record
// table at +0x68; if the record's +4 byte is set, resolves its
// item through the +0x64 object's +0x10 table and returns it when
// name matches the record's +0 word (strcmp when flag is set,
// fn_8003D81C otherwise); else walks the record's item range,
// probing each through fn_1_253160, and returns the first whose
// +0x14 word matches name the same way.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
int strcmp(const char* a, const char* b);
s32 fn_8003D81C(void* name, void* value);
void* fn_1_253160(void* self, void* arg);
}

extern "C" void* fn_1_2312F0(void* arg0_, u32 arg1, void* arg2, u8 arg3) {
    char* arg0 = (char*)arg0_;
    s32 idx = -1;
    s32 count = *(s32*)(arg0 + 0x6C);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(u32*)(*(char**)(arg0 + 0x68) + off) == arg1) {
            idx = i;
            break;
        }
        i++;
        off += 0x10;
        count--;
    }
    if (idx == -1) {
        return 0;
    }
    char* entry = *(char**)(arg0 + 0x68) + idx * 0x10;
    if (*(u8*)(entry + 4) != 0) {
        char* table = *(char**)(*(char**)(arg0 + 0x64) + 0x10);
        void* item = *(void**)(*(char**)(table + 0x28) + *(s32*)(entry + 8) * 4);
        if (arg3 != 0) {
            if (strcmp((const char*)arg2, (const char*)*(void**)(entry + 0)) == 0) {
                return item;
            }
        } else {
            if (fn_8003D81C(arg2, *(void**)(entry + 0)) == 0) {
                return item;
            }
        }
        return 0;
    }
    void* entry0 = *(void**)(entry + 0);
    s32 j = 0;
    for (;;) {
        char* e = *(char**)(arg0 + 0x68) + idx * 0x10;
        if (j >= *(s32*)(e + 0xC)) {
            return 0;
        }
        char* table10 = *(char**)(*(char**)(arg0 + 0x64) + 0x10);
        void* item = *(void**)(*(char**)(table10 + 0x28) + (j + *(s32*)(e + 8)) * 4);
        void* probeArg = *(void**)(*(char**)(*(char*)entry0 + 0x20) + 0xF8);
        char* found = (char*)fn_1_253160(probeArg, item);
        if (*(u32*)(found + 0x14) != 0) {
            if (arg3 != 0) {
                if (strcmp((const char*)arg2, (const char*)*(void**)(found + 0x14)) == 0) {
                    return item;
                }
            } else {
                if (fn_8003D81C(arg2, *(void**)(found + 0x14)) == 0) {
                    return item;
                }
            }
        }
        j++;
    }
}
