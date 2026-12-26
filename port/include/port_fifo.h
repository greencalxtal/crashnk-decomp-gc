/* port/include/port_fifo.h - the GX write FIFO of the host: every store the
 * game makes to 0xCC008000 is appended here, big endian, as the hardware sees
 * it. port/src/gx_host.cpp owns the buffer and feeds it to the renderer. */
#ifndef PORT_FIFO_H
#define PORT_FIFO_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif
extern uint8_t *port_fifo_ptr, *port_fifo_end;
void port_fifo_more(void); /* leaves room for at least one store */

static inline uint8_t *port_fifo_take(unsigned n)
{
    if ((uintptr_t)port_fifo_end - (uintptr_t)port_fifo_ptr < n)
        port_fifo_more();
    port_fifo_ptr += n;
    return port_fifo_ptr - n;
}
static inline void port_fifo_u8(uint32_t v) { *port_fifo_take(1) = (uint8_t)v; }
static inline void port_fifo_u16(uint32_t v) { port_store_be16(port_fifo_take(2), (uint16_t)v); }
static inline void port_fifo_u32(uint32_t v) { port_store_be32(port_fifo_take(4), v); }
static inline void port_fifo_f32(float v) { port_store_bef32(port_fifo_take(4), v); }
#ifdef __cplusplus
}

/* What GXWGFifo is on the host (gen_port.py puts it in the SDK's GXVert.h). */
struct PortFifo {
    struct U8 { void operator=(uint32_t v) { port_fifo_u8(v); } } u8;
    struct U16 { void operator=(uint32_t v) { port_fifo_u16(v); } } u16;
    struct U32 { void operator=(uint32_t v) { port_fifo_u32(v); } } u32;
    struct S8 { void operator=(int32_t v) { port_fifo_u8(v); } } s8;
    struct S16 { void operator=(int32_t v) { port_fifo_u16(v); } } s16;
    struct S32 { void operator=(int32_t v) { port_fifo_u32(v); } } s32;
    struct F32 { void operator=(float v) { port_fifo_f32(v); } } f32;
};
#endif

#endif /* PORT_FIFO_H */
