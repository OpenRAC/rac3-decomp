#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);
extern s32 rt_send_udp_hello();
/* --- end of declarations from other files --- */

/* Built without gcse and without cse following jumps (its text_parts.txt line):
 * with them, cursor would be folded into D_1D7DE8 + n, while retail advances it
 * step by step from a copy of the buffer address. */
/* localdecomp:start rt_send_udp_hello */
typedef struct {
    s32 id;
    u8 pad04[0xC];
    u32 address;
    u16 port;
    u8 pad16[2];
    u16 worldId;
    u8 pad1a[0x3A];
    u16 clientIndex;
    u8 pad56[0x12];
    DmeTime helloTimer;
} UdpHelloSource;

typedef struct {
    u8 pad00[8];
    s32 id;
} UdpHelloChannel;

extern u8 D_1D7DE8[];
extern s32 rt_udp_hello_size(void);
extern void rt_write_version(u8 *major, u8 *minor, u8 *revision);
extern s32 dme_write_le16(u8 *dst, u16 value);
extern s32 dme_write_le32(u8 *dst, u32 value);
extern void dme_print_ipv4(char *dst, u32 address);
extern s32 dme_application_id(void);
extern s32 dme_timer_start(DmeTime *timer);

/* rt_send_udp_hello: Check that the UDP channel belongs to this connection, queue its type 22
 * hello and restart the retry timer. Return zero or a validation or queue error. */
s32 rt_send_udp_hello(UdpHelloSource *connection, UdpHelloChannel *channel) {
    u8 version[3];
    u8 *cursor;
    u8 *packet;
    s32 result;

    packet = D_1D7DE8;
    cursor = packet;
    if (connection->id != channel->id) {
        return 2;
    }
    if (rt_udp_hello_size() != 0x1D) {
        return 1;
    }
    rt_write_version(&version[0], &version[1], &version[2]);
    cursor[0] = version[0];
    cursor[1] = version[1];
    cursor[2] = version[2];
    cursor += 3;
    dme_write_le16(cursor, connection->worldId);
    cursor += 2;
    dme_write_le32(cursor, dme_application_id());
    cursor += 4;
    dme_print_ipv4((char *)cursor, connection->address);
    cursor += 16;
    dme_write_le16(cursor, connection->port);
    dme_write_le16(cursor + 2, connection->clientIndex);
    result = rt_queue_frame(channel, 0x16, 0xFFFF, packet, 0x1D, 1);
    if (result != 0) {
        return result;
    }
    dme_timer_start(&connection->helloTimer);
    return 0;
}
/* localdecomp:end rt_send_udp_hello */
