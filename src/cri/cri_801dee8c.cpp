// cri unit .text 0x801DEE8C-0x801DF160: stream link state (mwPlyLinkStm),
// two small accessors and the SFD stream attach/detach path (fn_801DEF8C).
// Player fields are reached at their retail byte offsets (I32AT/U8AT).

#pragma optimize_for_size off

#define I32AT(base, off) (*(int*)((char*)(base) + (off)))
#define U8AT(base, off) (*((unsigned char*)(base) + (off)))

extern "C" {
void fn_801DF184(const char* fmt, ...);
int fn_801E3D28(void* self);
int fn_801E2BCC(void);
int fn_801CE3F4(int);
void fn_801E3178(void* self, int v);
void fn_801E2EB4(void* self);
void fn_801A96F8(int h);
void fn_801A94E8(int h);
int fn_801A958C(void* self);
void fn_801A963C(int h);
int fn_801A9A48(int h, int v);
void fn_801A946C(int h, int v);
void MWSFCRE_SetSupplySj(void*);
}

extern const char lbl_801EC520[];
extern const char lbl_801EC54C[];

// set the link state byte at 0x70; an error flag is raised at 0x71 when
// a 0 link follows a 1 state
extern "C" void mwPlyLinkStm(void* self, int v) {
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520);
        return;
    }
    if (U8AT(self, 0x70) == 1 && v == 0) {
        U8AT(self, 0x71) = 1;
    }
    if ((signed char)U8AT(self, 0x70) == 0 && v == 1) {
        if (fn_801CE3F4(I32AT(self, 0x40)) != 0) {
            fn_801DF184(lbl_801EC54C);
        }
    }
    U8AT(self, 0x70) = (unsigned char)v;
}

// release the handle at 0x4C when it is set
extern "C" void fn_801DEF34(void* self) {
    int h = I32AT(self, 0x4c);
    if (h != 0) {
        fn_801A94E8(h);
    }
}

// 1 when the state query returns 3, else 0
extern "C" int fn_801DEF60(void* self) {
    return fn_801A958C(self) == 3;
}

// attach stream v to the player at self: validates the handle at each step,
// logs an error per failed check and then (re)starts the stream
extern "C" void fn_801DEF8C(void* self, int v) {
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520 + 0x204);
        return;
    }
    if (v == 0) {
        fn_801DF184(lbl_801EC520 + 0x234);
        return;
    }
    fn_801A963C(I32AT(self, 0x4c));

    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520 + 0x260);
    } else if (v == 0) {
        fn_801DF184(lbl_801EC520 + 0x290);
    } else if (fn_801A9A48(I32AT(self, 0x4c), v) < 0) {
        I32AT(self, 0x08) = 4;
        fn_801DF184(lbl_801EC520 + 0x2bc, v);
    } else {
        I32AT(self, 0x74) = I32AT(self, 0x74) + 1;
    }

    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520 + 0x140);
    } else {
        fn_801A946C(I32AT(self, 0x4c), 1);
    }

    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520 + 0x16c);
        return;
    }

    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC520);
    } else {
        if ((signed char)U8AT(self, 0x70) == 0 && fn_801CE3F4(I32AT(self, 0x40)) != 0) {
            fn_801DF184(lbl_801EC520 + 0x2c);
        }
        U8AT(self, 0x70) = 1;
    }

    fn_801E3178(self, I32AT(self, 0x12c));
    fn_801E2EB4(self);
    fn_801A96F8(I32AT(self, 0x4c));
    {
        void* obj = (void*)(unsigned long)I32AT(self, 0x128);
        if (obj != 0) {
            // vtable slot 5 (offset 0x14) of the object at 0x128
            void** vt = *(void***)obj;
            ((void (*)(void*))vt[5])(obj);
        }
    }
    MWSFCRE_SetSupplySj(self);
}
