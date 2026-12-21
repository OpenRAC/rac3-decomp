#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x10];
    s32 id;
} SocketRecord;
typedef struct {
    s32 kind;
    s32 id;
    s32 value;
} SocketOpenRequest;
typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} OpenSegments;
extern s32 net_queue_record(void *, u32, void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start net_queue_socket_open */
/* net_queue_socket_open: Queue command 2 with the socket ID from result. Return the enqueue
 * status without waiting for a reply. */
s32 net_queue_socket_open(s32 unusedClient, s32 unusedPacket, SocketRecord *result, s32 unusedTimeout) {
    SocketOpenRequest request;
    OpenSegments reply;

    reply.status = 0;
    reply.count = 0;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 2;
    request.id = result->id;
    return net_queue_record(&request, sizeof(request), &reply);
}
/* localdecomp:end net_queue_socket_open */

typedef struct SocketNode {
    u32 command;
    s32 requestId;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    u8 pad18[0x18];
    struct SocketNode *next;
} SocketNode;

typedef struct {
    s32 kind;
    s32 id;
    s32 value;
} CloseSocketRequest;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} CloseSegments;

extern SocketNode *net_socket_list;
extern SocketNode *net_socket_tail;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);
extern s32 net_ring_free(void *);

/* localdecomp:start net_queue_socket_close */
/* net_queue_socket_close: Queue command 4 for node, unlink the socket and free it. Return the
 * enqueue status. */
s32 net_queue_socket_close(s32 unusedClient, s32 unusedPacket, SocketNode *node) {
    CloseSocketRequest request;
    CloseSegments reply;
    SocketNode *cur;
    SocketNode *next;
    s32 status;

    reply.status = 0;
    reply.count = 0;
    cur = net_socket_list;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 4;
    request.id = node->id;
    status = net_queue_record(&request, sizeof(request), &reply);
    if (cur->id == node->id) {
        net_socket_list = cur->next;
        if (cur->next == 0)
            net_socket_tail = 0;
    } else {
        while (cur != 0 && (next = cur->next) != 0) {
            if (next->id == node->id) {
                cur->next = next->next;
                if (net_socket_tail == next)
                    net_socket_tail = cur;
                break;
            }
            cur = next;
        }
    }
    net_ring_free(&node);
    return status;
}
/* localdecomp:end net_queue_socket_close */
/* localdecomp:start net_read_stream */
typedef struct StreamPacket {
    u8 pad00[0x14];
    u32 flags;
    u8 *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    s32 offset;
    struct StreamPacket *next;
} StreamPacket;

typedef struct {
    u8 pad00[4];
    u32 flags;
    u8 pad08[0x24];
    StreamPacket *head;
} StreamSocket;

extern void *net_receive_ring;
extern void *func_0011D380(void *, const void *, u32);
extern s32 net_ring_release(void *, void *, s32);

/* net_read_stream: Copy up to len bytes from sock into buf across ring boundaries. Set flags
 * from the last packet. Return bytes copied or zero for flag 4. */
s32 net_read_stream(s32 unusedClient, s32 unusedPacket, StreamSocket *sock, u8 *buf, s32 len, u32 *flags, s32 unusedMode) {
    StreamPacket *pkt;
    u8 *src1;
    u8 *src2;
    s32 n1;
    s32 n2;
    s32 total;
    s32 skip;
    s32 copyBytes;

    n2 = 0;
    n1 = 0;
    total = 0;
    src1 = 0;
    src2 = 0;
    pkt = sock->head;
    while (pkt != 0 && len > 0) {
        /* Stream data follows the 48-byte transport header. */
        if (pkt->offset + 0x30 < pkt->len1) {
            n1 = pkt->len1 - pkt->offset - 0x30;
            src2 = pkt->data2;
            src1 = pkt->data1 + pkt->offset + 0x30;
            n2 = pkt->len2;
        } else if (pkt->len2 > 0) {
            skip = pkt->offset - pkt->len1;
            src2 = 0;
            n1 = pkt->len2 - skip - 0x30;
            src1 = pkt->data2 + skip + 0x30;
            n2 = 0;
        }
        if (src1 != 0 && n1 > 0) {
            copyBytes = n1 < len ? n1 : len;
            func_0011D380(buf, src1, copyBytes);
            total += copyBytes;
            pkt->offset += copyBytes;
            buf += copyBytes;
            len -= copyBytes;
            if (src2 != 0 && n2 > 0 && len > 0) {
                copyBytes = n2 < len ? n2 : len;
                func_0011D380(buf, src2, copyBytes);
                buf += copyBytes;
                len -= copyBytes;
                total += copyBytes;
                pkt->offset += copyBytes;
            }
        }
        sock->flags = pkt->flags;
        *flags = pkt->flags;
        if (pkt->len1 + pkt->len2 <= pkt->offset + 0x30) {
            net_ring_release(net_receive_ring, pkt->data1, (s32)pkt->data2);
            sock->head = sock->head->next;
        }
        pkt = sock->head;
    }
    if (sock->flags & 4) {
        /* FAKEMATCH: both arms are the same; the test on pkt gives retail's register choice for
           total ($s7) and src1 ($fp). */
        if (pkt != 0) {
            total = 0;
            *flags = sock->flags;
        } else {
            total = 0;
            *flags = sock->flags;
        }
    }
    return total;
}
/* localdecomp:end net_read_stream */
/* localdecomp:start net_read_datagram */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 80 diffs: with this file's flags; 4 diffs if compiled alone with
 * -fno-strict-aliasing -fno-gcse added (a file cut at 0x00149590; those flags give func_00149270
 * 46 diffs). What stays: the second min, where retail copies len2 into n (move $s0, $a2) and
 * then does slt/movn on n, and this C compares the len2 register first (slt, move, movz).
 * Every if, ternary and order form of the min, and a barrier, give the same 4.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (80 diffs) */
typedef struct { u8 bytes[4]; } SourceAddress;
typedef struct { s8 firstByte; s8 secondByte; } SourcePort;
typedef struct { u8 pad[0x30]; SourceAddress value; SourcePort port; u8 payload[1]; } DatagramHeader;
typedef struct QueuedDatagram {
    u8 pad00[0x18];
    DatagramHeader *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    u8 pad28[4];
    struct QueuedDatagram *next;
} QueuedDatagram;
typedef struct {
    u8 pad00[0x2C];
    QueuedDatagram *head;
} DatagramSocket;
typedef struct { u8 pad0[4]; SourceAddress value; u8 pad1[8]; } SourceInfo;

extern void *net_receive_ring;
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 net_ring_release(void *, void *, s32);

/* net_read_datagram: Pop one datagram from sock into buf up to len. Clear flags, fill source
 * and sourcePort, and return bytes copied. */
s32 net_read_datagram(s32 unusedClient, s32 unusedPacket, DatagramSocket *sock, u8 *buf, s32 len, s32 *flags, SourceInfo *source, s32 *sourcePort, s32 unusedMode) {
    QueuedDatagram *pkt;
    s32 total;
    s32 copyBytes;

    *flags = 0;
    *sourcePort = 0;
    func_0011D534(source, 0, sizeof(SourceInfo));
    total = 0;
    pkt = sock->head;
    if (pkt != 0 && len > 0) {
        func_0011D534(source, 0, sizeof(SourceInfo));
        source->value = pkt->data1->value;
        *(SourcePort *)sourcePort = pkt->data1->port;
        /* Datagram data follows the transport header, IPv4 address and port. */
        copyBytes = pkt->len1 - 0x36;
        if (len < copyBytes)
            copyBytes = len;
        func_0011D380(buf, pkt->data1->payload, copyBytes);
        len -= copyBytes;
        buf += copyBytes;
        total += copyBytes;
        if (pkt->data2 != 0 && pkt->len2 > 0 && len > 0) {
            copyBytes = pkt->len2;
            if (len < copyBytes)
                copyBytes = len;
            func_0011D380(buf, pkt->data2, copyBytes);
            total += copyBytes;
        }
        net_ring_release(net_receive_ring, pkt->data1, (s32)pkt->data2);
        sock->head = sock->head->next;
    }
    return total;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl net_read_datagram\n"
    ".ent net_read_datagram\n"
    "net_read_datagram:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x40\n"
    "	sw $0, 0x0($9)\n"
    "	sd $22, 0x30($sp)\n"
    "	daddu $22, $11, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	daddu $16, $10, $0\n"
    "	sw $0, 0x0($22)\n"
    "	daddu $4, $16, $0\n"
    "	sd $21, 0x28($sp)\n"
    "	daddu $21, $6, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x10\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $8, $0\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $7, $0\n"
    "	sd $20, 0x20($sp)\n"
    "	sd $31, 0x38($sp)\n"
    "	jal func_0011D534\n"
    "	daddu $20, $0, $0\n"
    "	lw $17, 0x2C($21)\n"
    "	beqz $17, .L001496BC\n"
    "	daddu $2, $20, $0\n"
    "	blezl $18, .L001496C0\n"
    "	ld $16, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x10\n"
    "	jal func_0011D534\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	lw $2, 0x18($17)\n"
    "	lwl $3, 0x33($2)\n"
    "	lwr $3, 0x30($2)\n"
    "	swl $3, 0x7($16)\n"
    "	swr $3, 0x4($16)\n"
    "	lw $3, 0x18($17)\n"
    "	lb $2, 0x34($3)\n"
    "	lb $5, 0x35($3)\n"
    "	sb $2, 0x0($22)\n"
    "	sb $5, 0x1($22)\n"
    "	lw $2, 0x20($17)\n"
    "	lw $5, 0x18($17)\n"
    "	addiu $16, $2, -0x36\n"
    "	slt $3, $18, $16\n"
    "	addiu $5, $5, 0x36\n"
    "	movn $16, $18, $3\n"
    "	daddu $6, $16, $0\n"
    "	jal func_0011D380\n"
    "	daddu $20, $16, $0\n"
    "	lw $5, 0x1C($17)\n"
    "	subu $18, $18, $16\n"
    "	beqz $5, .L00149698\n"
    "	addu $19, $19, $16\n"
    "	lw $6, 0x24($17)\n"
    "	blez $6, .L0014969C\n"
    "	lui $2, %hi(net_receive_ring_short)\n"
    "	blezl $18, .L001496A0\n"
    "	lw $6, 0x1C($17)\n"
    "	daddu $16, $6, $0\n"
    "	daddu $4, $19, $0\n"
    "	slt $2, $18, $16\n"
    "	movn $16, $18, $2\n"
    "	daddu $6, $16, $0\n"
    "	jal func_0011D380\n"
    "	addu $20, $20, $16\n"
    ".L00149698:\n"
    "	lui $2, %hi(net_receive_ring_short)\n"
    ".L0014969C:\n"
    "	lw $6, 0x1C($17)\n"
    ".L001496A0:\n"
    "	lw $5, 0x18($17)\n"
    "	jal net_ring_release\n"
    "	lw $4, %lo(net_receive_ring_short)($2)\n"
    "	lw $3, 0x2C($21)\n"
    "	lw $2, 0x2C($3)\n"
    "	sw $2, 0x2C($21)\n"
    "	daddu $2, $20, $0\n"
    ".L001496BC:\n"
    "	ld $16, 0x0($sp)\n"
    ".L001496C0:\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $31, 0x38($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x40\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end net_read_datagram\n"
);
#endif
/* localdecomp:end net_read_datagram */
