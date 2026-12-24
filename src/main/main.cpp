// main.cpp (name from the retail OSPanic strings): boot loader of main.rel,
// DOL .text 0x80005980..0x80006474. Sets up video, shows the legal splash,
// loads and links the overlay module and runs it.
//
// Texts are in the encoding of the ROM font (octal escapes for accents).

#include <dolphin/dvd.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>

#define SCREEN_LINES 5
#define LANGUAGES 6

// Filled by fn_80006474 (ig/ig_80006474.cpp).
struct BmpInfo {
    u32 pixelOffset;   // 0x00
    u32 width;         // 0x04
    u32 height;        // 0x08
    u16 bitCount;      // 0x0C
    u16 pad;           // 0x0E
    u32 compression;   // 0x10
    u32 unk14;         // 0x14
    u32 paletteOffset; // 0x18
};

// The SDK header stops at version 2 of the module format.
struct OverlayHeader {
    OSModuleHeader header;
    u32 fixSize;           // 0x48: end of the part that must stay loaded
};

extern "C" {
s32 fn_80006474(BmpInfo* info, const void* file);
s32 fn_80006548(const BmpInfo* info, const void* file, void* out);
BOOL fn_8017E1D0(void* font);                       // OSInitFont
const char* fn_8017E2B0(const char* text, void** image, s32* x, s32* y, s32* width); // OSGetFontTexture
BOOL OSLinkFixed(OSModuleInfo* module, void* bss);
BOOL fn_80180584(void);                             // reset switch state
void fn_80194BD0(u32 a, u32 b, u32 c);
void fn_8019502C(s32 a);
void fn_80195560(void);
void fn_80194C6C(void);

void* lbl_80297520;          // extra heap: base
u32 lbl_80297524;            // extra heap: size
OSFontHeader* lbl_80297528;  // ROM font
void* lbl_8029752C[2];       // external frame buffers
volatile u32 lbl_80297534;            // frame buffer to draw next

void fn_80005980(void);
void fn_80005CCC(DVDCommandBlock* block);
void fn_800060D0(void);
int main(int argc, char** argv);
}

// Resource names; no code refers to this table.
const char* lbl_801EDCA8[15] = {
    "UI",
    "Font",
    "Track",
    "Kart",
    "Char",
    "InGameItem",
    "HUD",
    "AudioControl",
    "AudioData",
    "Core",
    "IGTemp",
    "Base",
    "Game",
    "Temp",
    "Debug",
};

static const char* coverOpenText[LANGUAGES][SCREEN_LINES] = {
    {
        "The Disc Cover is open. If you",
        "want to continue the game,",
        "please close the Disc Cover.",
        "",
        "",
    },
    {
        "Le couvercle est ouvert. Pour",
        "continuer \340 jouer, veuillez",
        "fermer le couvercle.",
        "",
        "",
    },
    {
        "Der Disc-Deckel ist ge\366ffnet.",
        "Bitte den Disc-Deckel",
        "schlie\337en, um mit dem Spiel",
        "fortzufahren.",
        "",
    },
    {
        "Il coperchio disco \350 aperto. Se",
        "vuoi proseguire nel gioco, chiudi",
        "il coperchio disco.",
        "",
        "",
    },
    {
        "De disc-deksel is open. Sluit",
        "de disc-deksel als je verder",
        "wilt spelen.",
        "",
        "",
    },
    {
        "La tapa est\341 abierta. Si",
        "quieres seguir jugando,",
        "debes cerrar la tapa.",
        "",
        "",
    },
};

static const char* noDiskText[LANGUAGES][SCREEN_LINES] = {
    {
        "Please insert the",
        "Crash Nitro Kart Game Disc.",
        "",
        "",
        "",
    },
    {
        "Veuillez ins\351rer le disque :",
        "Crash Nitro Kart",
        "",
        "",
        "",
    },
    {
        "Bitte leg die CRASH NITRO KART",
        "Game Disc ein.",
        "",
        "",
        "",
    },
    {
        "Inserisci il disco di gioco",
        "Crash Nitro Kart. ",
        "",
        "",
        "",
    },
    {
        "Plaats de spel-disc met",
        "Crash Nitro Kart.",
        "",
        "",
        "",
    },
    {
        "Inserta el disco del juego",
        "Crash Nitro Karts.",
        "",
        "",
        "",
    },
};

static const char* retryText[LANGUAGES][SCREEN_LINES] = {
    {
        "The Game Disc could not be",
        "read. Please read the Nintendo",
        "GameCube Instruction Booklet",
        "for more information.",
        "",
    },
    {
        "La lecture du disque a \351chou\351.",
        "Veuillez vous r\351f\351rer au manuel",
        "d'instructions Nintendo",
        "GameCube pour de plus amples",
        "informations.",
    },
    {
        "Diese Game Disc kann nicht",
        "gelesen werden. Bitte lies",
        "die Bedienungsanleitung, um",
        "weitere Informationen zu",
        "erhalten.",
    },
    {
        "Impossibile leggere il disco",
        "di gioco. Consulta il manuale",
        "d'istruzioni del NINTENDO",
        "GAMECUBE per ulteriori",
        "indicazioni.",
    },
    {
        "De spel-disc kon niet worden",
        "gelezen. Lees de handleiding",
        "van de Nintendo GameCube voor",
        "meer informatie.",
        "",
    },
    {
        "No se puede leer el disco.",
        "Consulta el manual de",
        "instrucciones de NINTENDO",
        "GAMECUBE para obtener m\341s",
        "informaci\363n.",
    },
};

static const char* fatalText[LANGUAGES][SCREEN_LINES] = {
    {
        "An error has occurred. Turn the",
        "power off and refer to the",
        "Nintendo GameCube Instruction",
        "Booklet for further",
        "instructions.",
    },
    {
        "Une erreur est survenue.",
        "Eteignez la console et",
        "r\351f\351rez-vous au manuel",
        "d'instructions Nintendo GameCube",
        "pour de plus amples informations.",
    },
    {
        "Ein Fehler ist aufgetreten.",
        "Bitte schalte den NINTENDO",
        "GAMECUBE aus und lies die",
        "Bedienungsanleitung um weitere",
        "Informationen zu erhalten.",
    },
    {
        "Si \350 verificato un errore.",
        "Spegni (OFF) e controlla il",
        "manuale d'istruzioni del",
        "NINTENDO GAMECUBE per",
        "ulteriori indicazioni.",
    },
    {
        "Er is een fout opgetreden. Zet",
        "de Nintendo GameCube uit en",
        "raadpleeg de handleiding van de",
        "Nintendo GameCube voor nadere",
        "instructies.",
    },
    {
        "Se ha producido un error. Apaga",
        "la consola y consulta el manual",
        "de instrucciones de NINTENDO",
        "GAMECUBE para obtener m\341s",
        "informaci\363n.",
    },
};

// Video, GX and ROM font setup.
void fn_80005980(void) {
    GXRenderModeObj* rmode;
    switch (VIGetTvFormat()) {
    case VI_NTSC:
    default:
        rmode = &GXNtsc480IntDf;
        break;
    case VI_PAL:
        rmode = &GXPal528IntDf;
        break;
    case VI_EURGB60:
        rmode = &GXEurgb60Hz480IntDf;
        break;
    case VI_MPAL:
        rmode = &GXMpal480IntDf;
        break;
    }

    u32 fbSize = ((u16)(rmode->fbWidth + 15) & ~15) * rmode->xfbHeight * 2;
    lbl_8029752C[0] = OSAllocFromArenaHi(fbSize, 32);
    lbl_8029752C[1] = OSAllocFromArenaHi(fbSize, 32);
    lbl_80297534 = 1;

    VIConfigure(rmode);
    GXInit(OSAllocFromArenaHi(0x40000, 32), 0x40000);
    GXSetViewport(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    u32 xfbHeight = GXSetDispCopyYScale(GXGetYScaleFactor(rmode->efbHeight, rmode->xfbHeight));
    GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyDst(rmode->fbWidth, xfbHeight);
    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, GX_TRUE, rmode->vfilter);
    GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    GXSetDispCopyGamma(GX_GM_1_0);
    GXColor black = {0, 0, 0, 0};
    GXSetCopyClear(black, 0xFFFFFF);
    GXCopyDisp(lbl_8029752C[lbl_80297534], GX_TRUE);
    VISetBlack(TRUE);
    VISetNextFrameBuffer(lbl_8029752C[lbl_80297534]);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();

    if (OSGetFontEncode() == 1) {
        lbl_80297528 = (OSFontHeader*)OSAllocFromArenaHi(0x120F00, 32);
    } else {
        lbl_80297528 = (OSFontHeader*)OSAllocFromArenaHi(0x20120, 32);
    }
    fn_8017E1D0(lbl_80297528);

    Mtx44 proj;
    Mtx view;
    C_MTXOrtho(proj, 0.0f, rmode->efbHeight, 0.0f, rmode->fbWidth, 0.0f, -100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
}

// Waits for a DVD command. While the drive needs attention it draws the
// message for the drive state in the console language, and a reset button press
// and release resets the console.
void fn_80005CCC(DVDCommandBlock* block) {
    s32 lang;  // retail leaves it unset for a language outside 0..5
    switch (OSGetLanguage()) {
    case 0: lang = 0; break;
    case 1: lang = 2; break;
    case 2: lang = 1; break;
    case 3: lang = 5; break;
    case 4: lang = 3; break;
    case 5: lang = 4; break;
    }

    const char** fatal = fatalText[lang];
    const char** noDisk = noDiskText[lang];
    const char** coverOpen = coverOpenText[lang];
    const char** retry = retryText[lang];
    u8 resetHeld = false;
    u8 blanked = true;

    for (;;) {
        if (DVDGetCommandBlockStatus(block) == DVD_STATE_END) break;

        const char** message;
        u32 pressed = (u8)(fn_80180584() != 0);
        if (pressed) resetHeld = true;

        switch (DVDGetDriveStatus()) {
        case DVD_STATE_FATAL_ERROR:
            message = fatal;
            resetHeld = false;
            break;
        case DVD_STATE_NO_DISK:
            message = noDisk;
            break;
        case DVD_STATE_COVER_OPEN:
            message = coverOpen;
            break;
        case DVD_STATE_WRONG_DISK:
            message = noDisk;
            break;
        case DVD_STATE_RETRY:
            message = retry;
            break;
        default:
            message = 0;
            break;
        }

        if (resetHeld && !pressed) {
            GXAbortFrame();
            VISetBlack(TRUE);
            VIFlush();
            VIWaitForRetrace();
            OSResetSystem(DVDCheckDisk() ? FALSE : TRUE, 0, FALSE);
        }

        if (!message) continue;

        GXInvalidateVtxCache();
        GXInvalidateTexAll();
        for (int line = 0; line < SCREEN_LINES; line++) {
            const char* text = message[line];
            s16 y = line * 25 + 150;
            int advance = 0;
            while (*text) {
                s32 width, texY, texX;
                void* image;
                GXTexObj tex;
                Mtx scale;
                text = fn_8017E2B0(text, &image, &texX, &texY, &width);
                GXInitTexObj(&tex, image, lbl_80297528->sheetWidth, lbl_80297528->sheetHeight,
                             (GXTexFmt)lbl_80297528->sheetFormat, GX_CLAMP, GX_CLAMP, GX_FALSE);
                GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                GXLoadTexObj(&tex, GX_TEXMAP0);
                PSMTXScale(scale, 1.0f / lbl_80297528->sheetWidth, 1.0f / lbl_80297528->sheetHeight, 1.0f);
                GXLoadTexMtxImm(scale, GX_TEXMTX0, GX_MTX2x4);
                GXSetNumTexGens(1);
                GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);

                s16 x = advance + 100;
                int cellW = lbl_80297528->cellWidth;
                int cellH = lbl_80297528->cellHeight;
                s16 x2 = x + cellW;
                s16 y2 = y + cellH;
                int u = texX;
                int v = texY;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3s16(x, y, 0);
                GXTexCoord2s16(u, v);
                GXPosition3s16(x2, y, 0);
                GXTexCoord2s16(u + cellW, v);
                GXPosition3s16(x2, y2, 0);
                GXTexCoord2s16(u + cellW, v + cellH);
                GXPosition3s16(x, y2, 0);
                GXTexCoord2s16(u, v + cellH);
                GXEnd();
                advance += width;
            }
        }

        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        GXSetColorUpdate(GX_TRUE);
        GXCopyDisp(lbl_8029752C[lbl_80297534], GX_TRUE);
        GXDrawDone();
        VISetNextFrameBuffer(lbl_8029752C[lbl_80297534]);
        if (blanked) {
            VISetBlack(FALSE);
            blanked = false;
        }
        VIFlush();
        VIWaitForRetrace();
        lbl_80297534 ^= 1;
    }
}

// Shows the legal screen (legaleng.bmp, or the PAL variant) for one second.
#pragma dont_inline on  // retail calls it from main
void fn_800060D0(void) {
    char path[128];
    DVDFileInfo file;
    BmpInfo info;

    strcpy(path, "legal");
    strcat(path, "eng");
    switch (VIGetTvFormat()) {
    case VI_PAL:
        strcat(path, "p.bmp");
        break;
    case VI_NTSC:
    default:
        strcat(path, ".bmp");
        break;
    }

    if (DVDOpen(path, &file)) {
        u32 size = OSRoundUp32B(file.length);
        void* bmp = OSAllocFromArenaHi(size, 32);
        if (DVDReadAsyncPrio(&file, bmp, size, 0, NULL, 2)) {
            fn_80005CCC(&file.cb);
            DCStoreRange(bmp, size);
            if (fn_80006474(&info, bmp)) {
                size = ((info.width + 15) & ~15) * ((info.height + 1) & ~1) * 2;
                void* image = OSAllocFromArenaHi(size, 32);
                if (fn_80006548(&info, bmp, image)) {
                    memcpy(lbl_8029752C[lbl_80297534], image, size);
                    VISetNextFrameBuffer(lbl_8029752C[lbl_80297534]);
                    VISetBlack(FALSE);
                    VIFlush();
                    lbl_80297534 ^= 1;
                    memcpy(lbl_8029752C[lbl_80297534], image, size);

                    OSTime start = OSGetTime();
                    // 40500 ticks per millisecond (162 MHz bus / 4)
                    while ((OSGetTime() - start) / 40500 < 1000) {
                    }
                }
            }
        }
    }
}

#pragma dont_inline reset

int main(int argc, char** argv) {
    DVDFileInfo file;

    fn_80194BD0(0x113000, 0x800000, 0x800000);
    fn_8019502C(0);
    OSInit();
    void* arenaHi = OSGetArenaHi();
    DVDInit();
    VIInit();
    fn_80005980();
    fn_800060D0();

    if (!DVDOpen("main.rel", &file)) {
        OSPanic("main.cpp", 0x274, "Failed to load OVERLAY module");
        return 1;
    }
    u32 size = OSRoundUp32B(file.length);
    OverlayHeader* module = (OverlayHeader*)OSAllocFromArenaLo(size, 32);
    if (!DVDReadAsyncPrio(&file, module, size, 0, NULL, 2)) {
        OSPanic("main.cpp", 0x286, "Failed to read OVERLAY module");
        return 1;
    }
    fn_80005CCC(&file.cb);

    // Give back the high arena used for the splash.
    OSSetArenaHi(arenaHi);
    lbl_80297520 = (void*)0x7E000000;
    lbl_80297524 = 0x800000;

    void* bss = OSAllocFromArenaHi(module->header.bssSize, 32);
    memset(bss, 0, module->header.bssSize);
    OSLinkFixed(&module->header.info, bss);
    OSSetArenaLo((void*)OSRoundUp32B(module->fixSize));
    OSReport("Relocatable : Fix-up tables cost (%d) RAM\n", (u32)module + size - module->fixSize);
    GXFlush();
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();

    ((void (*)(void))module->header.prolog)();
    ((void (*)(void))module->header.epilog)();

    OSFreeToHeap(__OSCurrHeap, bss);
    OSFreeToHeap(__OSCurrHeap, module);
    fn_80195560();
    fn_80194C6C();
    return 0;
}
