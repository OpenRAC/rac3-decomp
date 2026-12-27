#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_tty_init.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 tty_send_packet[];

/* localdecomp:start func_001204C0 */
typedef struct {
    volatile s32 unk_00;
    volatile s32 unk_04;
    volatile s32 unk_08;
    volatile s32 unk_0C;
    s32 send_packet;
    s32 receive_packet;
    void *unk_18;
} S_1204C0;
typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u32 unk_08;
} Deci2PacketHeader;
extern S_1204C0 tty_state;
extern u8 tty_receive_packet[];

/* Sets up the debug console: opens its debug-link socket with the event handler, resets the
   write state, fills in the outgoing packet header and creates a 256-byte input ring. Returns 1,
   or 0 if the socket cannot be opened. */
s32 sceTtyInit(void)
{
    extern void flush_cache_syscall(s32);
    extern s32 sceDeci2Open(u16, s32, s32);
    extern void sceTtyHandler();
    extern void *tty_queue_init(s32);
    S_1204C0 *state = &tty_state;
    Deci2PacketHeader *send_packet;
    Deci2PacketHeader *receive_packet;

    flush_cache_syscall(0);
    state->unk_00 = sceDeci2Open(0x210, (s32)state, (s32)sceTtyHandler);
    if (state->unk_00 < 0) {
        return 0;
    }
    state->unk_0C = 0;
    state->unk_04 = 0;
    state->unk_08 = 0;
    receive_packet = (Deci2PacketHeader *)((u32)tty_receive_packet | 0x20000000);
    send_packet = (Deci2PacketHeader *)((u32)tty_send_packet | 0x20000000);
    state->receive_packet = (s32)receive_packet;
    state->send_packet = (s32)send_packet;
    send_packet->unk_04 = 0x210;
    send_packet->unk_06 = 0x45;
    send_packet->unk_07 = 0x48;
    send_packet->unk_02 = 0;
    send_packet->unk_08 = 0;
    state->unk_18 = tty_queue_init(0x100);
    return 1;
}
/* localdecomp:end func_001204C0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012057C);

/* localdecomp:start func_00120580 */
/* Sends one character out of the serial port, waiting while the transmit FIFO is full. Returns
   the character. */
s32 kputchar(s32 ch) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = ch;
    return ch;
}
/* localdecomp:end func_00120580 */
