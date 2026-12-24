// Dolphin SDK CARD: directory lookup, open and close, .text 0x8018A5E4..0x8018AA30.
// Equivalent: written from the retail asm. Neighbouring callees keep their
// symbols.txt names (fn_8018A64C = __CARDAccess, fn_8018A714 = __CARDGetFileNo,
// fn_8018A864 = CARDOpen). The CARDOpen body is the same as the retail code.
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <string.h>

#include <dolphin/CARDPriv.h>

// Retail calls the CARD functions of this range as real calls: keep them out-of-line.
#pragma dont_inline on

extern "C" {

s32 __CARDGetControlBlock(s32 chan, CARDControl** pcard);
s32 __CARDPutControlBlock(CARDControl* card, s32 result);

s32 __CARDCompareFileName(CARDDir* ent, const char* fileName) {
    s32 n = CARD_FILENAME_MAX;
    const u8* a = ent->fileName;
    const char* b = fileName;
    s8 e;
    char c;

    // signed char compare: same as the retail extsb pairs
    while (--n >= 0) {
        e = *a++;
        c = *b++;
        if (e != (s8)c) {
            return 0;
        }
        if (c == 0) {
            return 1;
        }
    }
    return *b == 0;
}

s32 fn_8018A64C(CARDControl* card, CARDDir* ent) { // __CARDAccess
    if (ent->gameName[0] == 0xff) {
        return CARD_RESULT_NOFILE;
    }
    if (card->diskID != &__CARDDiskNone) {
        if (memcmp(ent->gameName, card->diskID->gameName, 4) != 0 ||
            memcmp(ent->company, card->diskID->company, 2) != 0) {
            return CARD_RESULT_NOPERM;
        }
    }
    return CARD_RESULT_READY;
}

s32 __CARDIsPublic(CARDDir* ent) {
    if (ent->gameName[0] == 0xff) {
        return CARD_RESULT_NOFILE;
    }
    if (ent->permission & CARD_ATTR_PUBLIC) {
        return CARD_RESULT_READY;
    }
    return CARD_RESULT_NOPERM;
}

s32 fn_8018A714(CARDControl* card, const char* name, s32* fileNo) { // __CARDGetFileNo
    CARDDir* dir;
    s32 i;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    dir = __CARDGetDirBlock(card);
    for (i = 0; i < CARD_MAX_FILE; i++, dir++) {
        if (fn_8018A64C(card, dir) == CARD_RESULT_READY && __CARDCompareFileName(dir, name)) {
            *fileNo = i;
            return CARD_RESULT_READY;
        }
    }
    return CARD_RESULT_NOFILE;
}

s32 fn_8018A864(s32 chan, const char* fileName, CARDFileInfo* fileInfo) { // CARDOpen
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo = 0;
    s32 i;
    s32 result;

    fileInfo->chan = -1;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else {
        dir = __CARDGetDirBlock(card);
        result = CARD_RESULT_NOFILE;
        for (i = 0; i < CARD_MAX_FILE; i++, dir++) {
            if (fn_8018A64C(card, dir) == CARD_RESULT_READY && __CARDCompareFileName(dir, fileName)) {
                fileNo = i;
                result = CARD_RESULT_READY;
                break;
            }
        }
    }
    if (result >= 0) {
        ent = __CARDGetDirBlock(card) + fileNo;
        if (!CARDIsValidBlockNo(card, ent->startBlock)) {
            result = CARD_RESULT_BROKEN;
        } else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDClose(CARDFileInfo* fileInfo) {
    CARDControl* card;
    s32 result;

    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result >= 0) {
        fileInfo->chan = -1;
        result = __CARDPutControlBlock(card, CARD_RESULT_READY);
    }
    return result;
}

} // extern "C"
