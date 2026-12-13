// REL unit .text 0x1C9874..0x1C99F4 (from tu_1c9874).
//
// fn_1_1C9874(arg0): tmp = fn_1_8D8C(0x10); if tmp: *(tmp+8) =
//   0x47444943; *(tmp+0xC) = 0; var = fn_8005BF04(arg0,
//   *lbl_802336C4, "Scene Graph" (&lbl_1_data_26510) -- exactly three
//   arguments, r6 at the call is a leftover lis; if var == 0 or
//   fn_8005A5AC(var, *lbl_802413B0) == 0: var = 0; sp8 = var;
//   if var: addref var; var2 = *(sp8+0x14) (no null check on sp8 in
//   retail -- reloads sp8 from the stack slot); if var2 == 0 or
//   fn_8005A5AC(var2, *lbl_80240A60) == 0: var2 = 0; if var2: addref
//   var2; release *(tmp+0xC); *(tmp+0xC) = var2; release sp8; return
//   tmp. Tail (always): release arg0 unconditionally (refs-- with no
//   null check); return tmp (or the null from fn_1_8D8C).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Tmp {
    char pad0[8];
    u32 f8;        // 0x08
    RefObj* fC;    // 0x0C
};

struct Var {
    u32 pad0;
    u32 refs;      // 0x04
    char pad8[0xC];
    void* f14;     // 0x14
};

extern "C" {
extern void* lbl_802336C4;
extern void* lbl_802413B0;
extern void* lbl_80240A60;
extern char lbl_1_data_26510[];
void* fn_1_8D8C(s32 size);
void* fn_8005BF04(void* self, void* field, const char* name);
u8 fn_8005A5AC(void* a, void* b);
void fn_800590E4(void* p);
}

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void* fn_1_1C9874(RefObj* arg0) {
    Tmp* tmp = (Tmp*)fn_1_8D8C(0x10);
    void* result;

    if (tmp != 0) {
        Var* var;
        Var* var2;
        void* sp8;

        tmp->f8 = 0x47444943;
        tmp->fC = 0;
        var = (Var*)fn_8005BF04(arg0, lbl_802336C4, lbl_1_data_26510);
        if (var == 0 || fn_8005A5AC(var, lbl_802413B0) == 0) {
            var = 0;
        }
        sp8 = var;
        refAdd((RefObj*)var);
        var2 = (Var*)((Var*)sp8)->f14;
        if (var2 == 0 || fn_8005A5AC(var2, lbl_80240A60) == 0) {
            var2 = 0;
        }
        refAdd((RefObj*)var2);
        refRelease(tmp->fC);
        tmp->fC = (RefObj*)var2;
        refRelease((RefObj*)sp8);
        result = tmp;
    } else {
        result = 0;
    }
    arg0->refs = arg0->refs - 1;
    if ((arg0->refs & 0x7FFFFF) == 0) {
        fn_800590E4(arg0);
    }
    return result;
}
