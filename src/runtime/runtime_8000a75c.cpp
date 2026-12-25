// runtime unit .text 0x8000A75C-0x8000AB20
// MetroTRK serial polling: framed packets ('~' flag, '}' escape).

#include "PowerPC_EABI_Support/MetroTRK/trk_buf.h"

extern "C" {
void fn_8000D3D4(void*, int, unsigned long);
int fn_8000A618(int*, TrkBuf**);
int fn_80010168(u8*);
int TRKInitializeSerialHandler();
void fn_8000A780(int);
void TRKGetInput();
int fn_8000A868();
}

extern "C" int TRKInitializeSerialHandler() {
    lbl_802300B4.bufferID = -1;
    lbl_802300B4.state = 0;
    lbl_802300B4.isEscape = 0;
    return 0;
}

extern "C" void fn_8000A780(int bufferID) {
    TrkEvent event;
    fn_80009614(&event, 2);
    lbl_802300B4.bufferID = -1;
    event.bufferID = bufferID;
    fn_8000962C(&event);
}

extern "C" void TRKGetInput() {
    TrkBuf* buf;
    int id = fn_8000A868();
    if (id != -1) {
        buf = (TrkBuf*)TRKGetBuffer(id);
        u8 cmd;
        fn_8000A518(buf, 0);
        fn_80009F68(buf, &cmd);
        if (cmd < 0x80) {
            fn_8000A780(id);
        } else {
            fn_8000A588(id);
        }
    }
}

static inline void ReleaseCurrent() {
    if (lbl_802300B4.bufferID != -1) {
        fn_8000A588(lbl_802300B4.bufferID);
        lbl_802300B4.bufferID = -1;
    }
    lbl_802300B4.buffer = 0;
    lbl_802300B4.state = 0;
}

static inline int AppendByte(TrkBuf* buf, u8 c) {
    u32 pos = buf->position;
    if (pos >= 0x880) {
        return 0x301;
    }
    buf->position = pos + 1;
    buf->data[pos] = c;
    buf->length++;
    return 0;
}

// Returns the id of a completed packet, -1 otherwise.
extern "C" int fn_8000A868() {
    u8 c;
    int result = 0;
    int err = fn_80010168(&c);

    while (err == 0 && result == 0) {
        if (lbl_802300B4.state != 2) {
            lbl_802300B4.isEscape = 0;
        }
        switch (lbl_802300B4.state) {
        case 0:
            if (c == 0x7e) {
                result = fn_8000A618(&lbl_802300B4.bufferID, &lbl_802300B4.buffer);
                lbl_802300B4.fcs = 0;
                lbl_802300B4.state = 1;
            }
            break;
        case 1:
            if (c == 0x7e) {
                break;
            }
            lbl_802300B4.state = 2;
            // fallthrough
        case 2:
            if ((s8)c == 0x7e) {
                if (lbl_802300B4.isEscape) {
                    fn_8000D3D4(lbl_802300B4.buffer, 0xff, 4);
                    ReleaseCurrent();
                } else {
                    TrkBuf* packet = lbl_802300B4.buffer;
                    int ok;
                    if (packet->length < 2) {
                        fn_8000D3D4(packet, 0xff, 2);
                        ReleaseCurrent();
                        ok = 0;
                    } else {
                        packet->position = 0;
                        packet->length--;
                        ok = 1;
                    }
                    if (ok) {
                        int id = lbl_802300B4.bufferID;
                        lbl_802300B4.buffer = 0;
                        lbl_802300B4.bufferID = -1;
                        lbl_802300B4.state = 0;
                        return id;
                    }
                    lbl_802300B4.state = 0;
                }
            } else {
                if (lbl_802300B4.isEscape) {
                    c ^= 0x20;
                    lbl_802300B4.isEscape = 0;
                } else if ((s8)c == 0x7d) {
                    lbl_802300B4.isEscape = 1;
                    break;
                }
                result = AppendByte(lbl_802300B4.buffer, c);
                lbl_802300B4.fcs += c;
            }
            break;
        case 3:
            if (c == 0x7e) {
                ReleaseCurrent();
            }
            break;
        }
        err = fn_80010168(&c);
    }
    return -1;
}
