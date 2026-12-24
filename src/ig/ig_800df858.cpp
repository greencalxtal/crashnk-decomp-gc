// ig unit .text 0x800DF858-0x800DFFD4: the visual context's "reset state"
// (fn_800DF858): puts every state group selected by `mask` back to its
// default through the virtual setters of the context, and a byte setter.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#pragma auto_inline off

struct Vec4 {
    igF32 x, y, z, w;
    Vec4(igF32 a, igF32 b, igF32 c, igF32 d) { x = a; y = b; z = c; w = d; }
};

struct Color {
    igU32 rgba;
    Color(igU32 c) : rgba(0) { rgba = c; }
};

// Only the slots called here have a known signature.
class ContextView {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01C(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034();
    virtual void v038(); virtual void v03C(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054();
    virtual void v058(); virtual void v05C(); virtual void v060(); virtual void v064();
    virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07C(); virtual void v080(); virtual void v084();
    virtual igS32 v088(igS32 capability);
    virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098();
    virtual void v09C(); virtual void v0A0(); virtual void v0A4(); virtual void v0A8();
    virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8();
    virtual void v0BC(); virtual void v0C0(); virtual void v0C4(); virtual void v0C8();
    virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8();
    virtual void v0DC(); virtual void v0E0(); virtual void v0E4(); virtual void v0E8();
    virtual void v0EC(); virtual void v0F0();
    virtual void v0F4(const Vec4& v);
    virtual void v0F8(); virtual void v0FC(); virtual void v100();
    virtual void v104(const Color& c);
    virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114();
    virtual void v118();
    virtual void v11C(igS32 a);
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12C();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14C();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C();
    virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16C();
    virtual void v170(); virtual void v174();
    virtual void v178(igF32 a);
    virtual void v17C();
    virtual void v180(igS32 a);
    virtual void v184();
    virtual void v188(const Vec4& v);
    virtual void v18C();
    virtual void v190(const Vec4& v);
    virtual void v194();
    virtual void v198(const Vec4& v);
    virtual void v19C();
    virtual void v1A0(const Vec4& v);
    virtual void v1A4();
    virtual void v1A8(igS32 a);
    virtual void v1AC(); virtual void v1B0();
    virtual void v1B4(igS32 a);
    virtual void v1B8();
    virtual void v1BC(const Vec4& v);
    virtual void v1C0();
    virtual void v1C4(igS32 unit, igS32 a);
    virtual void v1C8(); virtual void v1CC(); virtual void v1D0(); virtual void v1D4();
    virtual void v1D8(); virtual void v1DC(); virtual void v1E0(); virtual void v1E4();
    virtual void v1E8(); virtual void v1EC(); virtual void v1F0(); virtual void v1F4();
    virtual void v1F8(); virtual void v1FC(); virtual void v200(); virtual void v204();
    virtual void v208(); virtual void v20C(); virtual void v210(); virtual void v214();
    virtual void v218(); virtual void v21C(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22C(); virtual void v230();
    virtual void v234(igS32 a);
    virtual void v238(); virtual void v23C();
    virtual void v240(igS32 unit, igS32 a);
    virtual void v244();
    virtual void v248(igS32 unit, igS32 a, igS32 b);
    virtual void v24C();
    virtual void v250(igS32 a);
    virtual void v254(); virtual void v258(); virtual void v25C(); virtual void v260();
    virtual void v264();
    virtual void v268(igS32 a, igS32 b);
    virtual void v26C(igS32 a);
    virtual void v270();
    virtual void v274(igS32 a);
    virtual void v278();
    virtual void v27C(igS32 a);
    virtual void v280();
    virtual void v284(igS32 a, igS32 b, igS32 c);
    virtual void v288();
    virtual void v28C(igS32 a);
    virtual void v290();
    virtual void v294(igS32 a);
    virtual void v298(); virtual void v29C(); virtual void v2A0(); virtual void v2A4();
    virtual void v2A8(); virtual void v2AC(); virtual void v2B0();
    virtual void v2B4(const Vec4& v);
    virtual void v2B8(); virtual void v2BC(); virtual void v2C0();
    virtual void v2C4(igF32 a);
    virtual void v2C8();
    virtual void v2CC(igS32 a);
    virtual void v2D0(); virtual void v2D4(); virtual void v2D8(); virtual void v2DC();
    virtual void v2E0(); virtual void v2E4();
    virtual void v2E8(igS32 a);
    virtual void v2EC(); virtual void v2F0(); virtual void v2F4(); virtual void v2F8();
    virtual void v2FC(); virtual void v300(); virtual void v304(); virtual void v308();
    virtual void v30C(); virtual void v310(); virtual void v314(); virtual void v318();
    virtual void v31C(); virtual void v320(); virtual void v324(); virtual void v328();
    virtual void v32C(); virtual void v330();
    virtual void v334(igS32 unit, igS32 a);
    virtual void v338();
    virtual void v33C(igS32 a);
    virtual void v340(); virtual void v344(); virtual void v348(); virtual void v34C();
    virtual void v350();
    virtual void v354(igS32 a);
    virtual void v358();
    virtual void v35C(igS32 a);
    virtual void v360();
    virtual void v364(igF32 a);
    virtual void v368();
    virtual void v36C(igS32 a);
    virtual void v370();
    virtual void v374(igS32 r, igS32 g, igS32 b, igS32 a);
    virtual void v378();
    virtual void v37C(igU32 mode);
    virtual void v380();
    virtual void v384(igU8 enable);
    virtual void v388();
    virtual void v38C(igU32 mode);
    virtual void v390();
    virtual void v394(igS32 a);
    virtual void v398();
    virtual void v39C(igS32 a);
    virtual void v3A0();
    virtual void v3A4(igS32 a);
    virtual void v3A8();
    virtual void v3AC(igU32 mode);
    virtual void v3B0();
    virtual void v3B4(igS32 a);
    virtual void v3B8();
    virtual void v3BC(igF32 a);
    virtual void v3C0();
    virtual void v3C4(igS32 a);
    virtual void v3C8();
    virtual void v3CC(const Vec4& v);
    virtual void v3D0();
    virtual void v3D4(igF32 a);
    virtual void v3D8();
    virtual void v3DC(igF32 a);
    virtual void v3E0(); virtual void v3E4(); virtual void v3E8(); virtual void v3EC();
    virtual void v3F0(); virtual void v3F4(); virtual void v3F8(); virtual void v3FC();
    virtual void v400();
    virtual void v404(igS32 a, igS32 i);
};

struct ResetStrings {
    igU8 _00[0x30];
    char shadingMode[0xC];  // 0x30
    char cullEnable[0xC];   // 0x3C
    char cullMode[0xC];     // 0x48
    char fillMode[0xC];     // 0x54
};

extern "C" {
extern char lbl_80211D30[];
extern const igF32 lbl_801E7470;  // 0
extern const igF32 lbl_801E7488;  // 1
extern const igF32 lbl_801E748C;  // 1000
void fn_8013FEF8(void* config, igS32 section, char* name, void* out, igU32 value, igS32 flag);
void fn_8013FF58(void* config, igS32 section, char* name, void* out, igU8 value, igS32 flag);

void fn_800DF858(ContextView* self, igU32 mask) {
    ResetStrings* names = (ResetStrings*)lbl_80211D30;
    void* config = lbl_802329D0->_38;

    if (mask & 0x1) {
        self->v11C(0);
        self->v1B4(0);
        self->v1BC(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7470));
    }
    if (mask & 0x2) {
        self->v0F4(Vec4(lbl_801E7488, lbl_801E7488, lbl_801E7488, lbl_801E7488));
        self->v178(lbl_801E7470);
        self->v188(Vec4(lbl_801E7488, lbl_801E7488, lbl_801E7488, lbl_801E7488));
        self->v190(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7488));
        self->v198(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7488));
        self->v1A0(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7488));
        self->v1A8(1);
        self->v180(0);
    }
    if (mask & 0x4) {
        igS32 units = self->v088(8);
        if (units > 0x200)
            units = 1;
        units = units > 16 ? 16 : units;
        units = units < 1 ? 1 : units;
        for (igS32 i = 0; i < units; i++) {
            self->v1C4(i, 0);
            self->v240(i, 1);
            self->v248(i, 0, 0);
            self->v334(i, 0);
        }
    }
    if (mask & 0x8) {
        self->v250(0);
        self->v268(4, 5);
    }
    if (mask & 0x80) {
        self->v26C(0);
        self->v274(0);
        self->v27C(7);
        self->v28C(-1);
        self->v294(-1);
        self->v284(0, 0, 0);
    }
    if (mask & 0x10) {
        self->v3B4(0);
        self->v3BC(lbl_801E7470);
        self->v3C4(2);
        self->v3CC(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7488));
        self->v3D4(lbl_801E7488);
        self->v3DC(lbl_801E748C);
    }
    if (mask & 0x20) {
        igU32 shading;
        fn_8013FEF8(config, 4, names->shadingMode, &shading, 1, 1);
        self->v104(Color(0xFFFFFFFF));
        self->v2B4(Vec4(lbl_801E7470, lbl_801E7470, lbl_801E7470, lbl_801E7488));
        self->v2C4(lbl_801E7488);
        self->v2CC(0);
        self->v33C(0);
        self->v36C(1);
        self->v374(1, 1, 1, 1);
        self->v37C(shading);
    }
    if (mask & 0x40) {
        igU8 cullEnable;
        igU32 cullMode;
        igU32 fillMode;
        fn_8013FF58(config, 4, names->cullEnable, &cullEnable, 0, 1);
        fn_8013FEF8(config, 4, names->cullMode, &cullMode, 0, 1);
        fn_8013FEF8(config, 4, names->fillMode, &fillMode, 0, 1);
        self->v354(0);
        self->v35C(6);
        self->v364(lbl_801E7470);
        self->v384(cullEnable);
        self->v38C(cullMode);
        self->v394(1);
        self->v39C(3);
        self->v3A4(1);
        self->v3AC(fillMode);
        self->v234(0);
        self->v2E8(0);
        self->v404(0, 0);
        for (igS32 i = 1; i < 16; i++)
            self->v404(0, i);
    }
}

void fn_800DFFCC(igU8* self, igU8 value) {
    self[0x130] = value;
}
}
