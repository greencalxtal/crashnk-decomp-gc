/* port/include/port_stub.h - runtime side of the generated stubs
 * (build/port/stubs.c, written by port/tools/gen_stubs.py). */
#ifndef PORT_STUB_H
#define PORT_STUB_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Trap policy (env PORT_TRAP, or port_trap_set_mode):
 *   abort     print the symbol and abort(): the default, loud.
 *   stage     print the symbol and unwind to the active port_guard() call.
 *   continue  print each distinct symbol once, return 0 and keep running
 *             (survey mode: lists the stubs a code path needs, in order). */
typedef enum { PORT_TRAP_ABORT = 0, PORT_TRAP_STAGE = 1, PORT_TRAP_CONTINUE = 2 } port_trap_mode;

void port_trap_set_mode(port_trap_mode mode);
port_trap_mode port_trap_get_mode(void);

/* Called by every function stub. `caller` is the stub's return address, i.e.
 * the engine code that needed the missing function. Never returns in abort and
 * stage modes. */
void port_trap(const char *symbol, void *caller);

/* Data stubs live on PROT_NONE pages: any access reports the symbol. Called
 * once from a constructor; PORT_NO_DATA_GUARD=1 turns it off. */
void port_data_guard_install(void);

/* Run fn(arg); returns 0 when it finished, or 1 when a trap or a data-stub
 * access unwound it (the symbol is in port_last_blocker()). */
int port_guard(void (*fn)(void *), void *arg);
/* Ends the running port_guard() call as a normal return (--frames). */
void port_stage_done(void);
/* Frames left before VIWaitForRetrace ends the stage; 0 = no limit. */
extern unsigned long port_frames_left;
const char *port_last_blocker(void);

/* Distinct stubs hit so far, in first-hit order. */
size_t port_trap_count(void);
const char *port_trap_name(size_t index);
/* Every stub call, including repeated calls of the same stub (survey mode). */
size_t port_trap_calls(void);

/* Generated tables (build/port/stubs.c). */
typedef struct port_data_stub {
    const char *name;
    void *addr;
    size_t size;      /* declared size (symbols file) or the 4-byte default */
    size_t span;      /* bytes of PROT_NONE address space (page multiple) */
} port_data_stub;
extern const port_data_stub port_data_stubs[];
extern const size_t port_data_stub_count;
extern const char *const port_fn_stub_names[];
extern const size_t port_fn_stub_count;

#ifdef __cplusplus
}
#endif
#endif
