#include "structs/mp_dme_item.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016E910(void *, u8 *, u32, u32 *);
/* --- end of declarations from other files --- */

/* A transport socket: the type (0 stream, 1 datagram), the peer address and
 * port, and the socket. */
typedef struct {
    s32 type;
    u8 pad04[0xC];
    u32 address;
    s32 port;
    DmeItem *socket;
} TransportSocket;

/* The first byte and the decoded length of a record header. */
typedef struct {
    u8 flags;
    u8 pad01;
    u16 length;
} RecordHeader;

/* The message a transport peer is about to send: the type in the low seven
 * bits of the first word, a value sent with types 3 and 0x1B, the length of the
 * data and whether it is still waiting. */
typedef struct {
    u32 type;
    u16 value;
    u8 pad06[2];
    u32 length;
    s32 pending;
    u8 data[1];
} TransportMessage;

/* A transport peer (TransportPeer) seen from its send path, with the message
 * that follows it. */
typedef struct {
    u8 pad00[8];
    u32 id;
    s32 mode;
    u8 pad10[0xC];
    u8 first[0x68 - 0x1C];
    DmeRing outgoing;
    TransportMessage message;
} TransportSender;

s32 func_0016E618(TransportSender *sender);

/* The cipher entry of the client API at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    u32 (*encrypt)(u32 handle, u32 client, u8 *data, u32 length);
} ClientCipherApi;

extern ClientCipherApi *D_001A1DE0;
extern SocketApi *D_001A1B6C;
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D534(void *dst, s32 value, u32 size);
extern s32 func_00151750(DmeRing *ring, u32 length);
extern s32 func_00151C70(DmeRing *ring, u8 **out);
extern s32 func_00152418(u8 *dst, u16 value);
extern s32 func_00152478(u8 *dst, u32 value);
extern s32 func_0016CBA8(TransportPeer *ctx, u32 required);
extern s32 func_0016E9E0(u32 address);
extern s32 func_00152440(u8 *src, u16 *value);
extern s32 func_0016E578(s32 status);

/* localdecomp:start func_0016E618 */
s32 func_0016E618(TransportSender *sender)
{
    u8 *buf = 0;
    DmeRing *ring = &sender->outgoing;
    TransportMessage *message;
    u32 length;
    u32 type;
    u32 address;
    s32 cipher;
    u8 *cursor;
    u32 total;
    u8 *timer;
    u8 *head;

    if (ring == 0) {
        return 9;
    }
    message = &sender->message;
    if (message == 0) {
        return 9;
    }
    type = message->type & 0x7F;
    length = message->length;
    timer = sender->first;
    if (timer == 0) {
        return 9;
    }
    if (message->pending == 0) {
        return 0;
    }
    if (length + 0x48 > 0x248) {
        return 2;
    }
    if (func_0016CBA8((TransportPeer *)sender, length + 0x48) != 0) {
        return 8;
    }
    address = func_0016E9E0(sender->id);
    cipher = address != 0;
    if (cipher && sender->mode != 1) {
        return 0x1C;
    }
    if (func_00151C70(ring, &buf) != 0) {
        return 0x15;
    }
    cursor = buf;
    total = 0;
    if (cipher && length != 0) {
        cursor += 7;
    } else {
        cursor += 3;
    }
    if (type == 3 || type == 0x1B) {
        func_00152418(cursor, message->value);
        total = 2;
        cursor += 2;
    }
    if (length != 0) {
        func_0011D380(cursor, message->data, length);
        if (cipher) {
            if ((address & 0xE0000000) == 0xE0000000) {
                u32 padded = length + 0x3F;

                padded -= padded & 0x3F;

                if (length < padded) {
                    func_0011D534(cursor + length, 0, padded - length);
                    length = padded;
                }
            }
            address = D_001A1DE0->encrypt(sender->id & 0x7FFFFFFF, 0xFFFF, cursor, length);
        }
        cursor += length;
        total += length;
    }
    head = buf;
    *head = type;
    if (cipher) {
        *head = type | 0x80;
    }
    func_00152418(buf + 1, total);
    if (cipher && length != 0) {
        func_00152478(buf + 3, address);
    }
    if (func_00151750(ring, cursor - buf) != 0) {
        return 0x15;
    }
    if ((u32)(cursor - buf) > 0x248) {
        return 2;
    }
    message->length = 0;
    message->pending = 0;
    return 0;
}
/* localdecomp:end func_0016E618 */
/* localdecomp:start func_0016E860 */
u32 func_0016E860(u8 *data, u32 size, u32 limit)
{
    RecordHeader header;
    u8 *end = data + size;
    u32 total = 0;
    u32 step;
    u32 next;

    if (size <= limit) {
        total = size;
    } else {
    loop:
        if (data < end) {
            header.flags = data[0];
            func_00152440(data + 1, &header.length);
            step = header.length + 3;
            if (header.length != 0 && (header.flags & 0x80)) {
                step = header.length + 7;
            }
            next = total + step;
            if (limit >= next) {
                total = next;
                data += step;
                goto loop;
            }
        }
    }
    return total;
}
/* localdecomp:end func_0016E860 */
/* localdecomp:start func_0016E910 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 22 diffs: retail keeps the length of both arms in $t2, saves and copies the
 * parameters in order, loads the socket type into $v1, and schedules the socket and API loads
 * before the clamp (the clamp's movn sits in the jalr's delay slot); a switch, a type local and
 * the clamp as an if give 22 to 52. Retail's instructions, with symbol names. */
#if 0 /* C version (22 diffs) */
s32 func_0016E910(void *state, u8 *data, u32 size, u32 *sent)
{
    TransportSocket *sock = state;
    s32 status;
    u32 length;

    *sent = 0;
    if (sock->type == 0) {
        length = size > 0x1000 ? 0x1000 : size;
        status = D_001A1B6C->send(sock->socket, data, length, sent);
    } else if (sock->type == 1) {
        length = func_0016E860(data, size, 0x248);
        if (length == 0) {
            goto done;
        }
        status = D_001A1B6C->sendTo(sock->socket, sock->address, sock->port, data, length, sent);
    } else {
        return 3;
    }
    status = func_0016E578(status);
    if (status != 0) {
        return status;
    }
done:
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0016E910\n"
    ".ent func_0016E910\n"
    "func_0016E910:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x20\n"
    "	daddu $10, $6, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x8($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $31, 0x18($sp)\n"
    "	sw $0, 0x0($18)\n"
    "	lw $3, 0x0($16)\n"
    "	bnez $3, .L0016E968\n"
    "	sltiu $8, $10, 0x1001\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    "	lw $4, 0x18($16)\n"
    "	lw $3, %lo(D_1A1B6C)($2)\n"
    "	addiu $6, $0, 0x1000\n"
    "	lw $2, 0x1C($3)\n"
    "	jalr $2\n"
    "	movn $6, $10, $8\n"
    "	b .L0016E9B4\n"
    "	nop\n"
    ".L0016E968:\n"
    "	addiu $2, $0, 0x1\n"
    "	bne $3, $2, .L0016E9C8\n"
    "	addiu $2, $0, 0x3\n"
    "	daddu $5, $6, $0\n"
    "	addiu $6, $0, 0x248\n"
    "	jal func_0016E860\n"
    "	daddu $4, $17, $0\n"
    "	daddu $9, $18, $0\n"
    "	daddu $10, $2, $0\n"
    "	daddu $7, $17, $0\n"
    "	beqz $10, .L0016E9C4\n"
    "	daddu $8, $10, $0\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    "	lw $4, 0x18($16)\n"
    "	lw $3, %lo(D_1A1B6C)($2)\n"
    "	lw $6, 0x14($16)\n"
    "	lw $2, 0x20($3)\n"
    "	jalr $2\n"
    "	lw $5, 0x10($16)\n"
    ".L0016E9B4:\n"
    "	jal func_0016E578\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L0016E9CC\n"
    "	ld $16, 0x0($sp)\n"
    ".L0016E9C4:\n"
    "	daddu $2, $0, $0\n"
    ".L0016E9C8:\n"
    "	ld $16, 0x0($sp)\n"
    ".L0016E9CC:\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $31, 0x18($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x20\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0016E910\n"
);
#endif
/* localdecomp:end func_0016E910 */
