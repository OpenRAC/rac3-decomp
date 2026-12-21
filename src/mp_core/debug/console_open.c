#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_open */
extern u8 mp_console_output_packet[];
typedef struct {
    volatile s32 channelId;
    volatile s32 sendRemaining;
    volatile s32 received;
    volatile s32 busy;
    s32 output;
    s32 input;
    void *ring;
} TerminalState_1204C0;
typedef struct {
    u16 length;
    u16 reserved;
    u16 protocol;
    u8 source;
    u8 destination;
    u32 options;
} TerminalHeader_1204C0;
extern TerminalState_1204C0 mp_console_channel_00127950;
extern u8 mp_console_receive_packet[];

/* console_open: Open DECI2 protocol 0x210, initialize both packet buffers and create the
 * input ring. Return one on success or zero if the open fails. */
s32 console_open(void)
{
    extern void func_001264E0(s32);
    extern s32 deci2_open(u16, s32, s32);
    extern void console_packet_event();
    extern void *console_ring_init(s32);
    TerminalState_1204C0 *state = &mp_console_channel_00127950;
    TerminalHeader_1204C0 *output;
    TerminalHeader_1204C0 *input;

    func_001264E0(0);
    state->channelId = deci2_open(0x210, (s32)state, (s32)console_packet_event);
    if (state->channelId < 0) {
        return 0;
    }
    state->busy = 0;
    state->sendRemaining = 0;
    state->received = 0;
    input = (TerminalHeader_1204C0 *)((u32)mp_console_receive_packet | 0x20000000);
    output = (TerminalHeader_1204C0 *)((u32)mp_console_output_packet | 0x20000000);
    state->input = (s32)input;
    state->output = (s32)output;
    output->protocol = 0x210;
    /* Route terminal output from E (EE) to H (host). */
    output->source = 0x45;
    output->destination = 0x48;
    output->reserved = 0;
    output->options = 0;
    state->ring = console_ring_init(0x100);
    return 1;
}
/* localdecomp:end console_open */
TEXT_FILL(1);
