// REL unit .text 0x11510..0x11974 (was auto/tu_011510): three functions of the
// boot / track-loading code.
//   fn_1_11510 (108 B): clear the flag at +0x10 of self, then call slot 0x2C of
//     the object at +0x18 of the holder in lbl_1_bss_60990.
//   fn_1_1157C (960 B): format a name (fn_1_13A2DC), resolve the track entry
//     through one of two lookups, and insert the result into the container
//     of self->+0x20 with fn_1_1193C as the sort comparator.
//   fn_1_1193C (56 B): compare two objects by their key at +0x30.
//
// Refcounts: a field at +4 is a count; "release" subtracts one and calls
// fn_800590E4 when the low 23 bits reach zero (the usual ig release shape).
//
// Arguments read from the retail disassembly (build/GCNE7D/main_rel/asm/auto/
// tu_011510.s):
//   - fn_800451FC gets one argument (lbl_1_bss_730->+0x80). The retail r4 holds
//     the upper half of the lis for lbl_1_bss_730 at that point; the callee
//     takes one argument, so nothing is passed in r4 here.
//   - fn_1_13A2DC gets 4 arguments: buffer, 0x100, format, arg1. r7 only holds
//     the lis temp for the data base.
//   - the r27 null path at 0x117A4 reads 0x14 of a null pointer when
//     fn_8005A5AC rejects it; kept as written, as the retail does.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern char* lbl_1_bss_60990;
extern char* lbl_1_bss_730;
extern char* lbl_1_bss_E78;
extern char* lbl_1_bss_5C6A4;
extern char* lbl_1_bss_49868;
extern char lbl_1_data_20B8[];
extern char* lbl_802329D4;
extern void* lbl_802336C4;
extern char* lbl_802413B0;
extern char* lbl_8023EBE8;

void fn_1_13AE44(void** holder, s32 n);
void fn_1_13A2DC(char* buf, s32 size, char* fmt, ...);
void* fn_1_6EE4(char* mgr, char* name);
void fn_1_10E4C(char* self);
void fn_1_11A5C(char** out, char* holder);
void* fn_800451FC(void* x);
void fn_8002878C(void* x, s32 n, void* arr);
void* fn_80064E74(char* obj, char* name, char** slot);
void fn_80065520(char* reg, char* name);
void* fn_8005BF04(void* table, void* key, char* name);
u8 fn_8005A5AC(void* obj, void* key);
void fn_8011302C(void** out, void* obj, s32 flag);
s32 fn_800289FC(void* container, void** key, s32 (*cmp)(void**, void**));
void fn_800286D8(void* container, s32 index, s32 count, void** value);
void fn_800590E4(void* obj);

s32 fn_1_1193C(void** a, void** b);

void fn_1_11510(char* self) {
    char** r31;
    if (*(u32*)(self + 0x10) != 0) {
        *(u32*)(self + 0x10) = 0;
    }
    r31 = *(char***)(lbl_1_bss_60990 + 0x18);
    fn_1_13AE44((void**)r31, -1);
    {
        char* obj = *r31;
        void* vt = *(void**)obj;
        void (*vf)(void*, void*) = (void (*)(void*, void*))((void**)vt)[11];
        vf(obj, r31);
    }
}

void* fn_1_1157C(char* self, s32 arg1, s32 arg2, u8 arg3) {
    void* sp8;
    char* spC;
    char* sp10;
    char* sp14;
    char name[0x100];
    char* r28;
    char* r26;
    char* r27;
    char* r29;

    char* d = lbl_1_data_20B8;

    fn_1_13A2DC(name, 0x100, d + 0xE4, arg1);
    if (arg3 != 0) {
        r28 = (char*)fn_1_6EE4(lbl_1_bss_E78, name);
    } else {
        char* r27t;
        char* r5v;
        s32 n;
        char** arr;
        s32 i;

        *(u8*)(lbl_802329D4 + 0x30) = 1;
        r27t = (char*)fn_80064E74(lbl_802329D4, name, &lbl_802329D4);
        r28 = (char*)fn_800451FC(*(void**)(lbl_1_bss_730 + 0x80));
        r5v = *(char**)(r27t + 0x1C);
        n = *(s32*)(r5v + 0x8);
        arr = *(char***)(r5v + 0x10);
        for (i = 0; i < n; i++) {
            char* e = arr[i];
            if (e != 0) {
                *(s32*)(e + 4) += 1;
            }
        }
        fn_8002878C(r28, n, arr);
        fn_80065520(lbl_802329D4, name);
    }

    r26 = 0;
    r27 = 0;
    if (r28 != 0) {
        r26 = (char*)fn_8005BF04(r28, lbl_802336C4, d + 0xF0);
        r27 = (char*)fn_8005BF04(r28, lbl_802336C4, d + 0x100);
    }

    {
        char* sel = 0;
        if (r26 != 0 && fn_8005A5AC(r26, lbl_1_bss_5C6A4) != 0) {
            sel = r26;
        }
        fn_1_11A5C(&sp10, sel);
    }
    r29 = *(char**)(*(char**)(sp10 + 0x10));
    if (r29 != 0 && fn_8005A5AC(r29, lbl_1_bss_49868) != 0) {
        /* keep r29 */
    } else {
        r29 = 0;
    }
    sp14 = r29;
    if (r29 != 0) {
        *(s32*)(r29 + 4) += 1;
    }
    if (sp10 != 0) {
        s32 c = *(s32*)(sp10 + 4) - 1;
        *(s32*)(sp10 + 4) = c;
        if ((c & 0x7FFFFF) == 0) {
            fn_800590E4(sp10);
        }
    }

    if (r27 != 0) {
        char* r29b;
        if (!(r27 != 0 && fn_8005A5AC(r27, lbl_802413B0) != 0)) {
            r27 = 0;
        }
        r29b = *(char**)(r27 + 0x14);
        if (r29b != 0 && fn_8005A5AC(r29b, lbl_8023EBE8) != 0) {
            /* keep r29b */
        } else {
            r29b = 0;
        }
        if (r29b != 0) {
            char* t26 = *(char**)(r27 + 0x14);
            char* t3;
            if (t26 != 0) {
                *(s32*)(t26 + 4) += 1;
            }
            t3 = *(char**)(sp14 + 0x38);
            if (t3 != 0) {
                s32 c = *(s32*)(t3 + 4) - 1;
                *(s32*)(t3 + 4) = c;
                if ((c & 0x7FFFFF) == 0) {
                    fn_800590E4(t3);
                }
            }
            *(char**)(sp14 + 0x38) = t26;
            fn_8011302C((void**)&spC, t26, 0);
            if (spC != 0) {
                s32 c = *(s32*)(spC + 4) - 1;
                *(s32*)(spC + 4) = c;
                if ((c & 0x7FFFFF) == 0) {
                    fn_800590E4(spC);
                }
            }
        }
    }

    {
        s32 c = *(s32*)((char*)r28 + 4) - 1;
        *(s32*)((char*)r28 + 4) = c;
        if ((c & 0x7FFFFF) == 0) {
            fn_800590E4(r28);
        }
    }

    *(s32*)(sp14 + 4) += 1;
    *(s32*)(sp14 + 0x30) = arg2;
    if (*(char**)(self + 0x20) == 0) {
        fn_1_10E4C(self);
    }
    {
        char* o20 = *(char**)(self + 0x20);
        char* c20 = *(char**)(o20 + 0x20);
        sp8 = sp14;
        if (sp14 != 0) {
            *(s32*)(sp14 + 4) += 1;
        }
        {
            s32 idx = fn_800289FC(c20, &sp8, fn_1_1193C);
            fn_800286D8(c20, idx, 1, &sp8);
        }
    }
    if (sp14 != 0) {
        s32 c = *(s32*)(sp14 + 4) - 1;
        *(s32*)(sp14 + 4) = c;
        if ((c & 0x7FFFFF) == 0) {
            fn_800590E4(sp14);
        }
    }
    return sp14;
}

s32 fn_1_1193C(void** a, void** b) {
    s32 ka = *(s32*)((char*)*a + 0x30);
    s32 kb = *(s32*)((char*)*b + 0x30);
    if (ka < kb) {
        return -1;
    }
    return ka > kb;
}
}
