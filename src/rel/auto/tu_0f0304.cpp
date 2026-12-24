// main_rel unit .text 0xF0304-0xF0588: list count test (F0304) and a
// refcounted lookup into the shared name pool that returns an object through
// an out slot (F032C). Refcount at +4 (low 23 bits). Pooled strings have an
// 8-byte header before them: block ptr at -8, count at -4.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" u32 lbl_802333A8;
extern "C" void* lbl_1_bss_730;
extern "C" s32 lbl_80240A60;

extern "C" void fn_1_EFFB8(void* out, void* a, void* b, void* c);
extern "C" u32 fn_80046988(s32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, void* text);
extern "C" void fn_800590E4(void* p);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8005A8D8(void* out, void* a, void* b, s32 c);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void fn_80112E94(u32 a, void* b);

static void addRef(char* p) {
    if (p != 0) {
        *(s32*)(p + 4) = *(s32*)(p + 4) + 1;
    }
}

static void release(char* p) {
    if (p != 0) {
        s32 r = *(s32*)(p + 4) - 1;
        *(s32*)(p + 4) = r;
        if ((r & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" s32 fn_1_F0304(char* self) {
    char* list = *(char**)(self + 0x1C);
    s32 count = list ? *(s32*)(list + 8) : 0;
    return count > 0;
}

extern "C" void fn_1_F032C(char** out, u32 arg1, char* arg2, u32 arg3, s32 arg4) {
    char* spC;
    char* sp14 = arg2;
    char* sp10;
    char* sp8;
    char* sp18;
    char* var;

    addRef(sp14);
    if (arg3 == 0) {
        sp10 = 0;
    } else {
        if (lbl_802333A8 == 0) {
            u32 mem = fn_80046988(0x10);
            if (mem != 0) {
                mem = (u32)fn_8004679C((void*)mem);
            }
            lbl_802333A8 = mem;
        }
        sp10 = (char*)fn_800468DC((void*)lbl_802333A8, (void*)arg3);
    }
    fn_1_EFFB8(&spC, &sp14, &sp10, (void*)arg4);

    release(spC);
    if (sp10 != 0) {
        s32 r = *(s32*)(sp10 - 4) - 1;
        *(s32*)(sp10 - 4) = r;
        if (r == 0) {
            fn_8006BD54(*(void**)(sp10 - 8), sp10 - 8);
        }
    }
    release(sp14);

    if (spC == 0) {
        *out = 0;
    } else {
        fn_8005A8D8(&sp8, spC, *(void**)((char*)lbl_1_bss_730 + 0x70), 0);
        var = sp8;
        if (!(var != 0 && fn_8005A5AC(var, (void*)lbl_80240A60) != 0)) {
            var = 0;
        }
        sp18 = var;
        addRef(sp18);
        release(sp8);
        if (arg1 != 0) {
            fn_80112E94(arg1, sp18);
        }
        *out = sp18;
        addRef(*out);
        release(sp18);
    }
}
