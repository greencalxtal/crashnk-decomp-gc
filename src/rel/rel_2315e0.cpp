// REL unit .text 0x2315E0..0x2321F8: fn_1_2315E0 walks self's record
// table applying name-selected values (arg2/arg3 word lists) through
// vtable slot 0x38; fn_1_2317B4/231854 forward to the +0x64 object's
// +0x14 sub-object; fn_1_23188C removes arg1's items from the +0x74
// list, fn_1_2319E4 adds missing ones (with fn_1_231E50 inserts);
// fn_1_2319B8/231B3C forward with +0x94; fn_1_231B68 builds a 0x2B0
// object from lbl_68C00 defaults and registers its name;
// fn_1_231E0C conditionally frees through fn_1_236F64; fn_1_231E50
// is the 8-byte vector insert.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

struct Vec8 {
    u32 cap;        // +0x00
    u32 size;       // +0x04
    u32* begin;     // +0x08
};

extern float lbl_1_bss_68C00[];
extern char lbl_1_bss_68C70[];
extern char lbl_1_data_33DD8[];
extern char __files[];

extern "C" {
void fn_1_2315E0(void* self, u32 key, void* arg2, void* arg3, void* arg4);
void fn_1_2317B4(void* self, int flag, void* a, void* b);
s32 fn_1_231854(void* self);
void fn_1_23188C(void* self, void* arg1);
void fn_1_2319B8(void* self, void* arg1);
void fn_1_2319E4(void* self, void* arg1);
void fn_1_231B3C(void* self, void* arg1);
void* fn_1_231B68(void* self, char* name, void* arg2, f32* arg3, f32 f1, f32 f2);
void* fn_1_231E0C(void* self, s16 arg1);
void fn_1_231E50(Vec8* v, u32* pos, u32 n, u32* value);
void* fn_1_253160(void* self, void* arg);
s32 fn_8003D900(const char* a, const char* b, int n);
u32 strlen(const char* s);
char* strcpy(char* dst, const char* src);
int fprintf(void* fp, const char* fmt, ...);
void abort();
void fn_1_27B294(void* a, void* b, void* c);
void fn_1_27B2B8(void* a, void* b, void* c);
s32 fn_1_27B2DC(void* a);
void fn_1_27B13C(void* a, void* b);
void fn_1_27B0C8(void* a, void* b);
void* fn_1_97CE0(void* p);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_236A84(void* listObj, s32 n, int elem);
void fn_1_236F64(void* p, u32 a, u32 b);
void fn_1_23C72C(void* a, void* b, void* c, void* d);
void fn_1_23C880(void* a, void* b);
void fn_1_2F2114(f32* out, char* data, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5,
                 f32 a6, f32 a7, f32 a8, f32 a9, f32 a10, f32 a11, f32 a12);
void* fn_1_236D64(int size, int align, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5,
                  f32 a6, f32 a7, f32 a8, f32 a9, f32 a10, f32 a11);
void* fn_1_28F4A8(void* obj);
void fn_1_290C98(void* obj, f32 f);
void fn_1_2919C0(void* obj, void* local);
void fn_1_2921D8(void* obj, void* value);
void* fn_1_236CD0(u32 size, int align);
void fn_1_2321F8(Vec8* v, int flag);
}

static inline s32 findRecord(char* self, u32 key) {
    s32 count = *(s32*)(self + 0x6C);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(u32*)(*(char**)(self + 0x68) + off) == key) {
            return i;
        }
        i++;
        off += 0x10;
        count--;
    }
    return -1;
}

static inline s32 findInWordList(char* list, void* key) {
    s32 count = *(s32*)(list + 0x20);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(void**)(*(char**)(list + 0x1C) + off) == key) {
            return i;
        }
        i++;
        off += 4;
        count--;
    }
    return -1;
}

extern "C" void fn_1_2315E0(void* self_, u32 key, void* arg2_, void* arg3_,
                             void* arg4) {
    char* self = (char*)self_;
    s32 idx = findRecord(self, key);
    if (idx == -1) {
        return;
    }
    s32 entryOff = idx * 0x10;
    void* probeBase = *(void**)(*(char**)(*(char**)(*(char**)(self + 0x68) + entryOff) + 0x20) + 0xF8);
    s32 i = 0;
    for (;;) {
        char* entryNow = *(char**)(self + 0x68) + entryOff;
        if (i >= *(s32*)(entryNow + 0xC)) {
            break;
        }
        s32 idx2 = findRecord(self, key);
        void* item = 0;
        if (idx2 != -1 && i >= 0) {
            char* entry2 = *(char**)(self + 0x68) + idx2 * 0x10;
            if (i < *(s32*)(entry2 + 0xC)) {
                char* table = *(char**)(*(char**)(self + 0x64) + 0x10);
                item = *(void**)(*(char**)(table + 0x28) + (i + *(s32*)(entry2 + 8)) * 4);
            }
        }
        char* foundObj = (char*)fn_1_253160(probeBase, item);
        s32 k = 0;
        s32 koff = 0;
        while (k < *(s32*)(foundObj + 0xF8)) {
            char* elem = *(char**)(*(char**)(foundObj + 0xFC) + koff);
            void* elemName = *(void**)(elem + 0x14);
            void* val = arg4;
            s32 mOff = 0;
            for (;;) {
                char* namePtr = *(char**)((char*)arg2_ + mOff);
                if (namePtr == 0) {
                    break;
                }
                u32 len = strlen(namePtr);
                if (fn_8003D900((const char*)elemName, namePtr, (int)len) == 0) {
                    val = *(void**)((char*)arg3_ + mOff);
                    break;
                }
                mOff += 4;
            }
            void* target = ((void* (**)(void*))*(void**)elem)[0x38 / 4](elem);
            *(void**)((char*)target + 0x1D0) = val;
            k++;
            koff += 4;
        }
        i++;
    }
}

extern "C" void fn_1_2317B4(void* self_, int flag, void* a, void* b) {
    char* self = (char*)self_;
    if (*(void**)(self + 0x64) == 0) {
        return;
    }
    if (flag != 0) {
        fn_1_27B294(*(void**)(*(char**)(self + 0x64) + 0x14), a, b);
        fn_1_27B294(*(void**)(*(char**)(self + 0x64) + 0x14), b, a);
    } else {
        fn_1_27B2B8(*(void**)(*(char**)(self + 0x64) + 0x14), a, b);
        fn_1_27B2B8(*(void**)(*(char**)(self + 0x64) + 0x14), b, a);
    }
}

extern "C" s32 fn_1_231854(void* self_) {
    char* self = (char*)self_;
    char* obj = *(char**)(self + 0x64);
    if (obj == 0) {
        return 0;
    }
    return fn_1_27B2DC(*(void**)(obj + 0x14));
}

extern "C" void fn_1_23188C(void* self_, void* arg1_) {
    char* self = (char*)self_;
    char* arg1 = (char*)arg1_;
    fn_1_27B13C(*(void**)(*(char**)(self + 0x64) + 0x14), arg1_);
    char* list = *(char**)(self + 0x74);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(arg1 + 0x28C)) {
        char* item = *(char**)(*(char**)(arg1 + 0x290) + off);
        s32 idx = findInWordList(list, item);
        s32 count = *(s32*)(list + 0x20);
        if (idx >= 0 && idx < count) {
            char* key = list != 0 ? list + 8 : (char*)0;
            char* p = *(char**)(item + 0x10);
            while (p < *(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8) {
                if (*(void**)p == key) {
                    p = (char*)fn_1_97CE0(item + 8);
                } else {
                    p += 8;
                }
            }
            s32 newCount = *(s32*)(list + 0x20) - 1;
            *(s32*)(list + 0x20) = newCount;
            *(void**)(*(char**)(list + 0x1C) + idx * 4) =
                *(void**)(*(char**)(list + 0x1C) + newCount * 4);
        }
        i++;
        off += 4;
    }
}

extern "C" void fn_1_2319B8(void* self_, void* arg1_) {
    char* self = (char*)self_;
    char* arg1 = (char*)arg1_;
    fn_1_27B13C(*(void**)(*(char**)(self + 0x64) + 0x14), *(void**)(arg1 + 0x94));
}

extern "C" void fn_1_2319E4(void* self_, void* arg1_) {
    char* self = (char*)self_;
    char* arg1 = (char*)arg1_;
    char* list = *(char**)(self + 0x74);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(arg1 + 0x28C)) {
        char* item = *(char**)(*(char**)(arg1 + 0x290) + off);
        s32 idx = findInWordList(list, item);
        if (idx == -1) {
            char* key = list != 0 ? list + 8 : (char*)0;
            if (fn_1_2A6C20(item, key) == 0) {
                u32 local[2];
                local[0] = (u32)key;
                local[1] = 0;
                fn_1_231E50((Vec8*)(item + 8),
                            (u32*)(*(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8), 1,
                            local);
            }
            s32 count = *(s32*)(list + 0x20);
            if (count == (s32)(*(u32*)(list + 0x24) & 0x7FFFFFFF)) {
                s32 grow = count != 0 ? count * 2 : 1;
                fn_1_236A84(list + 0x1C, grow, 4);
            }
            s32 oldCount = *(s32*)(list + 0x20);
            *(s32*)(list + 0x20) = oldCount + 1;
            *(void**)(*(char**)(list + 0x1C) + oldCount * 4) = item;
        }
        i++;
        off += 4;
    }
    fn_1_27B0C8(*(void**)(*(char**)(self + 0x64) + 0x14), arg1_);
}

extern "C" void fn_1_231B3C(void* self_, void* arg1_) {
    char* self = (char*)self_;
    char* arg1 = (char*)arg1_;
    fn_1_27B0C8(*(void**)(*(char**)(self + 0x64) + 0x14), *(void**)(arg1 + 0x94));
}

struct BigLocal {
    s32 f0;         // sp+0x50
    f32 f4;         // sp+0x54
    u8 pad[8];      // sp+0x58
    f32 vec[15];    // sp+0x60
    f32 pad2;       // sp+0x9C
    f32 f50;        // sp+0xA0
};

extern "C" void* fn_1_231B68(void* self_, char* name, void* arg2, f32* arg3,
                                f32 farg1, f32 farg2) {
    char* self = (char*)self_;
    f32 out[9];
    fn_1_2F2114(out, lbl_1_bss_68C70, farg1, lbl_1_bss_68C00[10], lbl_1_bss_68C00[9],
                lbl_1_bss_68C00[8], lbl_1_bss_68C00[7], lbl_1_bss_68C00[6],
                lbl_1_bss_68C00[5], lbl_1_bss_68C00[4], lbl_1_bss_68C00[3],
                lbl_1_bss_68C00[2], lbl_1_bss_68C00[1], lbl_1_bss_68C00[0]);
    BigLocal local;
    local.f0 = 1;
    local.f4 = farg1;
    for (int i = 0; i < 9; i++) {
        local.vec[i] = out[i];
    }
    local.vec[9] = arg3[0];
    local.vec[10] = arg3[1];
    local.vec[11] = arg3[2];
    local.vec[12] = arg3[0];
    local.vec[13] = arg3[1];
    local.vec[14] = arg3[2];
    local.f50 = farg2;
    void* obj = fn_1_236D64(0x2B0, 8, out[7], out[6], out[5], out[4], out[3], out[2],
                            out[1], out[0], arg3[2], arg3[1], arg3[0]);
    *(s32*)((char*)obj + 4) = 0x2B0;
    void* obj2 = obj;
    if (obj != 0) {
        obj2 = fn_1_28F4A8(obj);
    }
    fn_1_290C98(obj2, farg2);
    fn_1_2919C0(obj2, &local);
    if (*(void**)(self + 0x20) != 0) {
        fn_1_2921D8(obj2, *(void**)(self + 0x20));
    }
    fn_1_23C72C(*(void**)(self + 0x64), obj2, arg2, lbl_1_bss_68C70);
    void* nameObj = ((void* (**)(void*, u32))*(void**)*(void**)self)[0x1C / 4](
        *(void**)self, (u32)strlen(name) + 1);
    if (nameObj == 0) {
        fn_1_23C880(*(void**)(self + 0x64), obj2);
        if (obj2 != 0) {
            ((void (**)(void*, int))*(void**)obj2)[8 / 4](obj2, 1);
        }
        return 0;
    }
    strcpy((char*)nameObj, name);
    s32 count = *(s32*)(self + 0x6C);
    s32 newCount = count + 1;
    u32 cap = *(u32*)(self + 0x70) & 0x7FFFFFFF;
    if (cap < (u32)newCount) {
        fn_1_236A84(self + 0x68, newCount * 2, 0x10);
    }
    *(s32*)(self + 0x6C) = newCount;
    char* entry = *(char**)(self + 0x68) + count * 0x10;
    *(void**)(entry + 0) = nameObj;
    *(u8*)(entry + 4) = 1;
    *(s32*)(entry + 8) = *(s32*)(*(char**)(*(char**)(self + 0x64) + 0x10) + 0x24) - 1;
    *(s32*)(entry + 0xC) = 1;
    return *(void**)(entry + 0);
}

extern "C" void* fn_1_231E0C(void* self_, s16 arg1) {
    if (self_ != 0 && arg1 > 0) {
        fn_1_236F64(self_, 6, 0x12);
    }
    return self_;
}

extern "C" void fn_1_231E50(Vec8* v, u32* pos, u32 n, u32* value) {
    if (n == 0) {
        return;
    }
    if (n > 0x1FFFFFFF || v->size > 0x1FFFFFFF - n) {
        fprintf((void*)((char*)__files + 0xA0), lbl_1_data_33DD8, __files);
        abort();
    }
    if (v->size + n > v->cap) {
        Vec8 tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = v->cap != 0 ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x10000000) {
                newcap *= 2;
            } else {
                newcap = 0x1FFFFFFF;
            }
        }
        tmp.begin = (u32*)fn_1_236CD0(newcap * 8, 0xE);
        tmp.cap = newcap;
        u32* last = v->begin + v->size * 2;
        u32* src = v->begin;
        while (src < pos) {
            u32 w0 = src[0];
            u32 w1 = src[1];
            tmp.begin[tmp.size * 2] = w0;
            tmp.begin[tmp.size * 2 + 1] = w1;
            src += 2;
            tmp.size++;
        }
        u32 left = n;
        while (left != 0) {
            tmp.begin[tmp.size * 2] = value[0];
            tmp.begin[tmp.size * 2 + 1] = value[1];
            left--;
            tmp.size++;
        }
        while (src < last) {
            u32 w0 = src[0];
            u32 w1 = src[1];
            tmp.begin[tmp.size * 2] = w0;
            tmp.begin[tmp.size * 2 + 1] = w1;
            src += 2;
            tmp.size++;
        }
        u32 c = v->cap;
        u32 s = v->size;
        u32* b = v->begin;
        v->cap = tmp.cap;
        v->size = tmp.size;
        v->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        fn_1_2321F8(&tmp, -1);
    } else {
        u32* end = v->begin + v->size * 2;
        u32 after = (u32)(end - pos) / 2;
        u32 left = n;
        u32* val = value;
        if (left > after) {
            u32* dst = end;
            while (left > after) {
                dst[0] = value[0];
                dst[1] = value[1];
                dst += 2;
                left--;
                v->size++;
            }
            u32* src = pos;
            while (src < end) {
                dst[0] = src[0];
                dst[1] = src[1];
                src += 2;
                dst += 2;
                v->size++;
            }
        } else {
            u32* dst = end;
            u32* src = end - n * 2;
            while (src < end) {
                dst[0] = src[0];
                dst[1] = src[1];
                src += 2;
                dst += 2;
                v->size++;
            }
            u32* shiftend = pos + (after - n) * 2;
            u32* dst2 = end;
            if (shiftend <= val && val < end) {
                val = val + n * 2;
            }
            while (shiftend > pos) {
                shiftend -= 2;
                dst2 -= 2;
                dst2[0] = shiftend[0];
                dst2[1] = shiftend[1];
            }
        }
        u32* d = pos;
        while (left != 0) {
            d[0] = val[0];
            d[1] = val[1];
            left--;
            d += 2;
        }
    }
}
