#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_packet_event */
typedef struct {
    /* 0x00 */ s32 capacity;
    /* 0x04 */ s32 available;
    /* 0x08 */ u8 *readCursor;
    /* 0x0C */ u8 *writeCursor;
    /* 0x10 */ u8 storage[1];
} ConsoleRing;
typedef struct {
    s32 channelId;
    volatile s32 sendRemaining;
    volatile u32 received;
    volatile s32 busy;
    u8 *sendCursor;
    u8 *receiveBuffer;
    ConsoleRing *ring;
} ConsoleChannel;

extern char mp_console_packet_overflow[];
extern char mp_console_read_error[];
extern char mp_console_send_error[];
extern char mp_console_short_send[];
extern void console_commit_byte_00127570();
extern void serial_printf(const char *, ...);

/*
 * Handle a DECI2 event for channel. Accumulate incoming bytes until packet completion, or advance
 * the outstanding write and release it on completion.
 */
void console_packet_event(s32 event, s32 bytes, ConsoleChannel *channel) {
    s32 transferred;
    u32 offset;
    u16 *header;

    switch (event) {
    case 1:
    case 2:
        if (bytes != 0) {
            if (channel->received + bytes > 0x140) {
                serial_printf(mp_console_packet_overflow);
            }
            offset = channel->received;
            bytes = deci2_receive_interrupt(channel->channelId, (s32)(channel->receiveBuffer + offset), bytes & 0xFFFF);
            if (bytes < 0) {
                serial_printf(mp_console_read_error);
            }
            channel->received += bytes;
        } else {
            header = (u16 *)channel->receiveBuffer;
            /* Skip the 12 byte terminal header. The first halfword includes that header in
             * the length. */
            for (bytes = 0xC; bytes < header[0]; bytes++) {
                *channel->ring->writeCursor = channel->receiveBuffer[bytes];
                console_commit_byte_00127570(channel->ring);
            }
            channel->received = 0;
        }
        break;
    case 3:
        transferred = deci2_send_interrupt(channel->channelId, channel->sendCursor, channel->sendRemaining & 0xFFFF);
        if (transferred < 0) {
            serial_printf(mp_console_send_error, transferred);
            goto end;
        }
        channel->sendCursor += transferred;
        channel->sendRemaining -= transferred;
        break;
    case 4:
        if (channel->sendRemaining != 0) {
            serial_printf(mp_console_short_send, channel->sendRemaining);
        }
    end:
        channel->busy = 0;
        break;
    }
}
/* localdecomp:end console_packet_event */

/* localdecomp:start console_send */

extern volatile struct MpConsoleChannel mp_console_channel;
extern u8 mp_console_output_packet[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 deci2_request_send(s32, s8);
extern s32 deci2_poll(s32);

/*
 * Send up to length bytes from buffer in one terminal packet. Expand newlines to CRLF. Return the
 * number of source bytes consumed or -1 if busy or submission fails.
 */
s32 console_send(s8 *buffer, s32 length)
{
    s32 consumed = 0;
    s32 payloadSize = 0;
    s32 restoreInterrupts;
    s8 *packet;
    s8 *output;

    if (mp_console_channel.busy != 0) {
        return -1;
    }
    restoreInterrupts = func_0012CD60();
    packet = (s8 *)((u32)mp_console_output_packet | 0x20000000);
    mp_console_channel.busy = 1;
    mp_console_channel.packet = packet;
    /* The 256 byte limit applies to the payload after newline expansion. */
    output = packet + 0xC;
    while (--length != -1) {
        if (*buffer == '\n') {
            *output++ = '\r';
            if (++payloadSize >= 0x100) {
                break;
            }
        }
        *output++ = *buffer++;
        consumed++;
        if (++payloadSize >= 0x100) {
            break;
        }
    }
    mp_console_channel.packet_size = payloadSize + 0xC;
    *(u16 *)packet = mp_console_channel.packet_size;
    if (deci2_request_send(mp_console_channel.channel_id, packet[7]) < 0) {
        mp_console_channel.busy = 0;
        if (restoreInterrupts != 0) {
            func_0012CDB0();
        }
        return -1;
    }
    while (mp_console_channel.busy != 0) {
        ((void (*)(s32))deci2_poll)(mp_console_channel.channel_id);
    }
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    return consumed;
}
/* localdecomp:end console_send */

/* localdecomp:start console_receive */
typedef struct {
    int capacity;
    volatile int available;
    u8 *readCursor;
} ConsolePendingInput;
extern struct MpConsoleChannel mp_console_channel_00127880;
extern void console_consume_byte();

/*
 * Wait for input and copy at most limit bytes to buffer. Return the count including any
 * terminating carriage return or newline.
 */
int console_receive(char *buffer, int limit)
{
    int index;

    for (index = 0; index < limit; index++) {
        while (((ConsolePendingInput *)mp_console_channel_00127880.ring)->available == 0) {
        }
        buffer[index] = *((ConsolePendingInput *)mp_console_channel_00127880.ring)->readCursor;
        console_consume_byte(mp_console_channel_00127880.ring);
        if (buffer[index] == '\n' || buffer[index] == '\r') {
            return index + 1;
        }
    }
    return index;
}
/* localdecomp:end console_receive */
