// Dolphin SDK CARD: write/delete/status/attribute API, .text 0x8018B3D8..0x8018C064.
// Equivalent: written from the retail asm, using the public doldecomp CARD
// sources (CARDWrite.c, CARDDelete.c, CARDStat.c, CARDNet.c) as a guide. The
// retail CARD SDK is a 2003 build, so the reference text differs in places.
// Callees in the neighbouring units keep their symbols.txt names (fn_8018A64C
// = __CARDAccess, fn_8018A714 = __CARDGetFileNo, fn_8018AA30 = __CARDIsOpened,
// fn_8018B328 = the erase callback of CARDWriteAsync).
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <string.h>

#include <dolphin/CARDPriv.h>
#include <dolphin/gx.h>
#include <dolphin/gx/__gx.h>

// Retail calls the CARD and GX functions of this range as real calls: keep them out-of-line.
#pragma dont_inline on

extern "C" {

#define CARD_BANNER_SIZE_C8 (96 * 32)
#define CARD_ICON_SIZE_C8 (32 * 32)
#define CARD_TLUT_SIZE (2 * 256)

// Neighbouring CARD code (symbols.txt names).
s32 fn_8018A64C(CARDControl* card, CARDDir* ent);        // __CARDAccess
s32 fn_8018A714(CARDControl* card, const char* name, s32* fileNo);
s32 fn_8018AA30(CARDControl* card, s32 fileNo);          // nonzero if open
void fn_8018B328(s32 chan, s32 result);                  // erase callback of CARDWriteAsync
s32 __CARDIsPublic(CARDDir* ent);
s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard);
s32 __CARDEraseSector(s32 chan, u32 addr, CARDCallback callback);
s32 __CARDFreeBlock(s32 chan, u16 block, CARDCallback callback);
s32 __CARDUpdateDir(s32 chan, CARDCallback callback);
s32 __CARDGetControlBlock(s32 chan, CARDControl** pcard);
s32 __CARDPutControlBlock(CARDControl* card, s32 result);
s32 __CARDSync(s32 chan);

static void DeleteCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback = card->apiCallback;

    card->apiCallback = NULL;
    if (result >= 0) {
        result = __CARDFreeBlock(chan, card->startBlock, callback);
    }
    if (result < 0) {
        __CARDPutControlBlock(card, result);
        if (callback) {
            callback(chan, result);
        }
    }
}

s32 CARDDeleteAsync(s32 chan, const char* fileName, CARDCallback callback) {
    CARDControl* card;
    s32 fileNo;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    result = fn_8018A714(card, fileName, &fileNo);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    if (fn_8018AA30(card, fileNo)) {
        return __CARDPutControlBlock(card, CARD_RESULT_BUSY);
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    card->startBlock = ent->startBlock;
    memset(ent, 0xff, sizeof(CARDDir));

    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    result = __CARDUpdateDir(chan, DeleteCallback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

static void UpdateIconOffsets(CARDDir* ent, CARDStat* stat) {
    u32 offset = ent->iconAddr;
    BOOL iconTlut = FALSE;
    s32 i;

    if (offset == 0xffffffff) {
        stat->bannerFormat = 0;
        stat->iconFormat = 0;
        stat->iconSpeed = 0;
        offset = 0;
    }

    switch (ent->bannerFormat & 3) {
    case 1: // C8
        stat->offsetBanner = offset;
        offset += CARD_BANNER_SIZE_C8;
        stat->offsetBannerTlut = offset;
        offset += CARD_TLUT_SIZE;
        break;
    case 2: // RGB5A3
        stat->offsetBanner = offset;
        offset += 2 * CARD_BANNER_SIZE_C8;
        stat->offsetBannerTlut = 0xffffffff;
        break;
    default:
        stat->offsetBanner = 0xffffffff;
        stat->offsetBannerTlut = 0xffffffff;
        break;
    }

    for (i = 0; i < CARD_ICON_MAX; i++) {
        switch ((ent->iconFormat >> (2 * i)) & 3) {
        case 1: // C8
            stat->offsetIcon[i] = offset;
            offset += CARD_ICON_SIZE_C8;
            iconTlut = TRUE;
            break;
        case 2: // RGB5A3
            stat->offsetIcon[i] = offset;
            offset += 2 * CARD_ICON_SIZE_C8;
            break;
        default:
            stat->offsetIcon[i] = 0xffffffff;
            break;
        }
    }

    if (iconTlut) {
        stat->offsetIconTlut = offset;
        offset += CARD_TLUT_SIZE;
    } else {
        stat->offsetIconTlut = 0xffffffff;
    }
    stat->offsetData = offset;
}

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = fn_8018A64C(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        result = __CARDIsPublic(ent);
    }

    if (result >= 0) {
        memcpy(stat->gameName, ent->gameName, sizeof(stat->gameName));
        memcpy(stat->company, ent->company, sizeof(stat->company));
        stat->length = (u32)ent->length * card->sectorSize;
        memcpy(stat->fileName, ent->fileName, CARD_FILENAME_MAX);
        stat->time = ent->time;
        stat->bannerFormat = ent->bannerFormat;
        stat->iconAddr = ent->iconAddr;
        stat->iconFormat = ent->iconFormat;
        stat->iconSpeed = ent->iconSpeed;
        stat->commentAddr = ent->commentAddr;
        UpdateIconOffsets(ent, stat);
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo ||
        (stat->iconAddr != 0xffffffff && 0x200 <= stat->iconAddr) ||
        (stat->commentAddr != 0xffffffff && (stat->commentAddr & 0x1fff) > 0x1fc0)) {
        return CARD_RESULT_FATAL_ERROR;
    }

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = fn_8018A64C(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }

    ent->bannerFormat = stat->bannerFormat;
    ent->iconAddr = stat->iconAddr;
    ent->iconFormat = stat->iconFormat;
    ent->iconSpeed = stat->iconSpeed;
    ent->commentAddr = stat->commentAddr;
    UpdateIconOffsets(ent, stat);

    if (ent->iconAddr == 0xffffffff) {
        ent->iconSpeed = (ent->iconSpeed & ~3) | 1; // CARD_STAT_SPEED_FAST
    }

    // Seconds since 2000: OSGetTime() / (bus clock / 4), signed 64-bit divide as in retail.
    ent->time = (u32)((s64)OSGetTime() / (s64)(OS_BUS_CLOCK / 4));
    result = __CARDUpdateDir(chan, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

s32 CARDWriteAsync(CARDFileInfo* fileInfo, const void* buf, s32 length, s32 offset,
                   CARDCallback callback) {
    CARDControl* card;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0) {
        return result;
    }
    if (OFFSET(offset, card->sectorSize) != 0 || OFFSET(length, card->sectorSize) != 0) {
        return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileInfo->fileNo];
    result = fn_8018A64C(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }

    DCStoreRange((void*)buf, (u32)length);
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    card->buffer = (void*)buf;
    result = __CARDEraseSector(fileInfo->chan, (u32)card->sectorSize * fileInfo->iBlock,
                               fn_8018B328);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

// Copies the directory entry of fileNo into *dirent (0x40 bytes).
s32 __CARDGetStatusEx(s32 chan, s32 fileNo, CARDDir* dirent) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = fn_8018A64C(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        result = __CARDIsPublic(ent);
    }
    if (result >= 0) {
        memcpy(dirent, ent, sizeof(CARDDir));
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDGetAttributes(s32 chan, s32 fileNo, u8* attr) {
    CARDDir dirent;
    s32 result;

    result = __CARDGetStatusEx(chan, fileNo, &dirent);
    if (result == CARD_RESULT_READY) {
        *attr = dirent.permission;
    }
    return result;
}

// Writes *src (a directory entry; its name is NUL-padded in place) into fileNo.
s32 __CARDSetStatusExAsync(s32 chan, s32 fileNo, CARDDir* src, CARDCallback callback) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    u8* p;
    s32 i;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo || src->fileName[0] == 0xff ||
        src->fileName[0] == 0) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = fn_8018A64C(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }

    // Zero the name after its first NUL.
    for (p = src->fileName; p < src->fileName + CARD_FILENAME_MAX; p++) {
        if (*p == 0) {
            for (; p < src->fileName + CARD_FILENAME_MAX; p++) {
                *p = 0;
            }
            break;
        }
    }

    if (memcmp(ent->fileName, src->fileName, CARD_FILENAME_MAX) != 0 ||
        memcmp(ent->gameName, src->gameName, 4) != 0 ||
        memcmp(ent->company, src->company, 2) != 0) {
        // Another file with the same name must not exist.
        for (i = 0; i < CARD_MAX_FILE; i++) {
            CARDDir* other = &dir[i];
            if (i == fileNo || other->gameName[0] == 0xff) {
                continue;
            }
            if (memcmp(other->gameName, src->gameName, 4) == 0 &&
                memcmp(other->company, src->company, 2) == 0 &&
                memcmp(other->fileName, src->fileName, CARD_FILENAME_MAX) == 0) {
                return __CARDPutControlBlock(card, CARD_RESULT_EXIST);
            }
        }
        memcpy(ent->fileName, src->fileName, CARD_FILENAME_MAX);
        memcpy(ent->gameName, src->gameName, 4);
        memcpy(ent->company, src->company, 2);
    }

    ent->time = src->time;
    ent->bannerFormat = src->bannerFormat;
    ent->iconAddr = src->iconAddr;
    ent->iconFormat = src->iconFormat;
    ent->iconSpeed = src->iconSpeed;
    ent->commentAddr = src->commentAddr;
    ent->permission = src->permission;
    ent->copyTimes = src->copyTimes;

    result = __CARDUpdateDir(chan, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback) {
    CARDDir dirent;
    s32 result;

    result = __CARDGetStatusEx(chan, fileNo, &dirent);
    if (result < 0) {
        return result;
    }
    dirent.permission = attr;
    return __CARDSetStatusExAsync(chan, fileNo, &dirent, callback);
}

s32 CARDGetSerialNo(s32 chan, u64* serialNo) {
    CARDControl* card;
    s32 result;
    CARDID* id;
    u64 code;
    s32 i;

    if (chan < 0 || chan >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    id = (CARDID*)card->workArea;
    code = 0;
    for (i = 0; i < 4; i++) {
        code ^= *(u64*)&id->serial[8 * i];
    }
    *serialNo = code;
    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

// GX default texture/TLUT region callbacks (.text 0x8018BFC4..0x8018C064).
GXTexRegion* __GXDefaultTexRegionCallback(GXTexObj* obj, GXTexMapID id) {
    u32 n;
    GXTexFmt fmt = GXGetTexObjFmt(obj);

    (void)id;
    if (fmt != GX_TF_C4 && fmt != GX_TF_C8 && fmt != GX_TF_C14X2) {
        n = gx->nextTexRgn;
        gx->nextTexRgn = n + 1;
        return &gx->TexRegions[n & 7];
    }
    n = gx->nextTexRgnCI;
    gx->nextTexRgnCI = n + 1;
    return &gx->TexRegionsCI[n & 3];
}

GXTlutRegion* __GXDefaultTlutRegionCallback(u32 id) {
    return (id < 20) ? &gx->TlutRegions[id] : NULL;
}

#pragma dont_inline reset

} // extern "C"
