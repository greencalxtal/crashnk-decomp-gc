// Engine unit .text 0x8006F3B8..0x8006F6DC: debug dump of the page-tag table
// (2 functions). fn_8006F3B8 walks all 64 pages of the 64 MB page table and
// prints 64 tags per line with the byte address; fn_8006F574 does the same for
// one [start, start+count) window. Both print through fn_8005E220/fn_8005E4F8
// and use fn_8006F790 to read a tag. Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
#include "ig/ig_types.h"

extern "C" {
extern igU32* lbl_80233B7C[64];
extern igU32 lbl_801FCD60[];  // strings follow the word
int sprintf(char* buf, const char* fmt, ...);
char* strcpy(char* dst, const char* src);
void fn_8005E220(const char* fmt, ...);
void fn_8005E4F8();
igU32 fn_8006F790(igU32* table, igU32 index);
}

typedef void (*DumpFn)(void* self, void* out);

// Dump every non-null page of the 2-bit tag table, then the six counters
// the sink object fills in.
extern "C" void fn_8006F3B8(void* sink) {
    char buf[0x100];
    for (igU32 page = 0; page < 64; page++) {
        igU32* table = lbl_80233B7C[page];
        if (table != 0) {
            igU32 len = 0;
            igU32 addr = 0;
            for (igU32 i = 0; i < 0x4000; i++) {
                if ((i & 0x3F) == 0) {
                    sprintf(buf, (char*)lbl_801FCD60 + 8, (page << 26) + addr);
                    len = 11;
                }
                buf[len++] = fn_8006F790(table, i) + 0x30;
                if ((i & 0x3F) == 0x3F) {
                    strcpy(buf + len, (char*)lbl_801FCD60 + 0x10);
                    fn_8005E220(buf);
                    fn_8005E4F8();
                    len = 0;
                }
                addr += 0x1000;
            }
        } else {
            fn_8005E220((char*)lbl_801FCD60 + 0x14, page << 26);
            fn_8005E4F8();
        }
    }
    igU32 vals[6];
    void** vt = *(void***)sink;
    ((DumpFn)vt[0x48 / 4])(sink, vals);
    fn_8005E220((char*)lbl_801FCD60 + 0x24);
    fn_8005E4F8();
    for (igU32 i = 0; i < 6; i++) {
        fn_8005E220((char*)lbl_801FCD60 + 0x40 + i * 0x28, vals[i], vals[i]);
        fn_8005E4F8();
    }
}

// Dump the [start, start+count) window, printing only pages whose table exists.
extern "C" void fn_8006F574(void* self, igU32 start, igU32 count) {
    if (count == 0)
        return;
    igU32 end = start + count;
    igU32 firstPage = start >> 26;
    igU32 lastPage = end >> 26;
    igU32 firstOff = (start >> 12) & 0x3FFF;
    igU32 lastOff = (end >> 12) & 0x3FFF;
    char buf[0x100];
    igU32 total = 0;
    igU32 len = 0;
    for (igU32 page = firstPage; page <= lastPage; page++) {
        igU32* table = lbl_80233B7C[page];
        if (table != 0) {
            igU32 off = (page == firstPage) ? firstOff : 0;
            igU32 limit = (page == lastPage) ? lastOff : 0x4000;
            while (off < limit) {
                fn_8006F790(table, off);
                if ((total & 0x3F) == 0) {
                    sprintf(buf, (char*)lbl_801FCD60 + 8, start);
                    len = 11;
                }
                buf[len++] = fn_8006F790(table, total) + 0x30;
                if ((total & 0x3F) == 0x3F) {
                    strcpy(buf + len, (char*)lbl_801FCD60 + 0x10);
                    fn_8005E220(buf);
                    fn_8005E4F8();
                    len = 0;
                }
                total++;
                off++;
                start += 0x1000;
            }
        }
    }
    // Retail quirk, kept: the tail flush runs only when total is a multiple of 64
    // (a partial last line is dropped, a full one is followed by a blank line).
    if ((total & 0x3F) == 0) {
        strcpy(buf + len, (char*)lbl_801FCD60 + 0x10);
        fn_8005E220(buf);
        fn_8005E4F8();
    }
}
