// ig unit .text 0x80133ADC-0x80133E00

typedef unsigned char u8;
typedef signed long s32;

struct Sub {
    u8 pad00[8];
    s32 count;    // +0x08
    s32 capacity; // +0x0C
    void* items;  // +0x10
};
struct Obj {
    u8 pad00[8];
    Sub* sub08;
    Sub* sub0C;
    Sub* sub10;
    u8 pad14[0x38 - 0x14];
    Sub* sub38;
    u8 pad3C[0x48 - 0x3C];
    u8 flags;     // +0x48
};
struct Entry8 {
    s32 f0;
    s32 f4;
};
struct Vec3 {
    float x, y, z;
    void set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};
struct Vec4 {
    float x, y, z, w;
    void set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

extern "C" void fn_800282F4(void* vec, s32 n, s32 elem);
extern "C" void fn_800284A4(void* vec, s32 index, s32 elem);
extern "C" const float lbl_801E7ED8;

extern "C" void fn_80133ADC(Obj* obj, s32 arg1) {
    fn_800284A4(obj->sub38, arg1, 8);
    if ((obj->flags & 1) != 0) {
        fn_800284A4(obj->sub08, arg1, 0xC);
    }
    if ((obj->flags & 2) != 0 || (obj->flags & 4) != 0) {
        fn_800284A4(obj->sub0C, arg1, 0x10);
    }
    if ((obj->flags & 8) != 0) {
        fn_800284A4(obj->sub10, arg1, 0xC);
    }
}

static inline void clampCount(Sub* sub, s32 arg1, s32 elemSize) {
    if (arg1 >= 0) {
        if (arg1 <= sub->capacity) {
            sub->count = arg1;
        } else {
            fn_800282F4(sub, arg1, elemSize);
        }
    }
}

extern "C" void fn_80133B78(Obj* obj, s32 arg1) {
    clampCount(obj->sub38, arg1, 8);
    if ((obj->flags & 1) != 0) {
        clampCount(obj->sub08, arg1, 0xC);
    }
    if ((obj->flags & 2) != 0 || (obj->flags & 4) != 0) {
        clampCount(obj->sub0C, arg1, 0x10);
    }
    if ((obj->flags & 8) != 0) {
        clampCount(obj->sub10, arg1, 0xC);
    }
}

extern "C" void fn_80133C80(Obj* obj, s32 arg1, s32 arg2, s32 arg3) {
    Sub* sub = obj->sub38;
    s32 count = sub->count;
    if (count != 0 && arg1 >= 0 && arg1 < count) {
        Entry8* entry = (Entry8*)sub->items + arg1;
        entry->f4 = arg3;
        entry->f0 = arg2;
    }
}

extern "C" void fn_80133CB8(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 1) != 0) {
        Sub* sub = obj->sub08;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec3* entry = (Vec3*)sub->items + arg1;
            entry->set(arg2->x, arg2->y, arg2->z);
        }
    }
}

extern "C" void fn_80133D0C(Obj* obj, s32 arg1, Vec4* arg2) {
    if ((obj->flags & 2) != 0) {
        Sub* sub = obj->sub0C;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec4* entry = (Vec4*)sub->items + arg1;
            entry->x = arg2->x;
            entry->y = arg2->y;
            entry->z = arg2->z;
            entry->w = arg2->w;
        }
    }
}

extern "C" void fn_80133D68(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 4) != 0) {
        Vec4* entry = (Vec4*)obj->sub0C->items + arg1;
        entry->set(arg2->x, arg2->y, arg2->z, lbl_801E7ED8);
    }
}

extern "C" void fn_80133DAC(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 8) != 0) {
        Sub* sub = obj->sub10;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec3* entry = (Vec3*)sub->items + arg1;
            entry->set(arg2->x, arg2->y, arg2->z);
        }
    }
}
