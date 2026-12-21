#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_packet_event */
typedef struct { s32 capacity; s32 available; u8 *readCursor; u8 *writeCursor; u8 storage[1]; } InputRing_120060;
typedef struct {
    s32 channelId;
    volatile s32 sendRemaining;
    volatile u32 received;
    volatile s32 busy;
    u8 *sendCursor;
    u8 *receiveBuffer;
    InputRing_120060 *ring;
} TerminalChannel_1200E0;

extern char mp_console_packet_overflow[];
extern char mp_console_read_error[];
extern char mp_console_send_error[];
extern char mp_console_short_send[];
extern void console_commit_byte_00127570();
extern void serial_printf(const char *, ...);

/* console_packet_event: Handle a DECI2 event for channel. Accumulate incoming bytes until
 * packet completion, or advance the outstanding write and release it on completion. */
void console_packet_event(s32 event, s32 bytes, TerminalChannel_1200E0 *channel) {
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
        transferred = deci2_send_interrupt(channel->channelId, (s32)channel->sendCursor, channel->sendRemaining & 0xFFFF);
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
typedef struct {
    s32 channelId;
    volatile s32 packetSize;
    s32 pad8;
    volatile s32 busy;
    s8 *packet;
} TerminalOutput_120278;

extern volatile TerminalOutput_120278 mp_console_channel;
extern u8 mp_console_output_packet[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 deci2_request_send(s32, s8);
extern s32 deci2_poll(s32);

/* console_send: Send up to length bytes from buffer in one terminal packet. Expand newlines
 * to CRLF. Return the number of source bytes consumed or -1 if busy or submission fails. */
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
    mp_console_channel.packetSize = payloadSize + 0xC;
    *(u16 *)packet = mp_console_channel.packetSize;
    if (deci2_request_send(mp_console_channel.channelId, packet[7]) < 0) {
        mp_console_channel.busy = 0;
        if (restoreInterrupts != 0) {
            func_0012CDB0();
        }
        return -1;
    }
    while (mp_console_channel.busy != 0) {
        ((void (*)(s32))deci2_poll)(mp_console_channel.channelId);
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
} PendingInput_1203F0;
typedef struct {
    u8 pad0[0x18];
    PendingInput_1203F0 *ring;
} TerminalInput_1203F0;
extern TerminalInput_1203F0 mp_console_channel_00127880;
extern void console_consume_byte();

/* console_receive: Wait for input and copy at most limit bytes to buffer. Return the count
 * including any terminating carriage return or newline. */
int console_receive(char *buffer, int limit)
{
    int index;

    for (index = 0; index < limit; index++) {
        while (mp_console_channel_00127880.ring->available == 0) {
        }
        buffer[index] = *mp_console_channel_00127880.ring->readCursor;
        console_consume_byte(mp_console_channel_00127880.ring);
        if (buffer[index] == '\n' || buffer[index] == '\r') {
            return index + 1;
        }
    }
    return index;
}
/* localdecomp:end console_receive */
