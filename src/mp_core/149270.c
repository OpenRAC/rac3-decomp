#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct DiscoveryNode_149270 {
    u32 field00;
    s32 field04;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    u8 pad18[0x18];
    struct DiscoveryNode_149270 *next;
} DiscoveryNode_149270;

typedef struct {
    s32 kind;
    s32 id;
    s32 value;
} DiscoveryRequest_149270;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} DiscoveryReply_149270;

extern DiscoveryNode_149270 *D_001A1B30;
extern DiscoveryNode_149270 *D_001A1B34;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);
extern s32 func_0014A3C8(void *);

/* localdecomp:start func_00149270 */
s32 func_00149270(s32 arg0, s32 arg1, DiscoveryNode_149270 *node) {
    DiscoveryRequest_149270 request;
    DiscoveryReply_149270 reply;
    DiscoveryNode_149270 *cur;
    DiscoveryNode_149270 *next;
    s32 ret;

    reply.status = 0;
    reply.count = 0;
    cur = D_001A1B30;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 4;
    request.id = node->id;
    ret = func_0014A070(&request, sizeof(request), &reply);
    if (cur->id == node->id) {
        D_001A1B30 = cur->next;
        if (cur->next == 0)
            D_001A1B34 = 0;
    } else {
        while (cur != 0 && (next = cur->next) != 0) {
            if (next->id == node->id) {
                cur->next = next->next;
                if (D_001A1B34 == next)
                    D_001A1B34 = cur;
                break;
            }
            cur = next;
        }
    }
    func_0014A3C8(&node);
    return ret;
}
/* localdecomp:end func_00149270 */
/* localdecomp:start func_00149388 */
typedef struct Packet_149388 {
    u8 pad00[0x14];
    u32 flags;
    u8 *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    s32 offset;
    struct Packet_149388 *next;
} Packet_149388;

typedef struct {
    u8 pad00[4];
    u32 flags;
    u8 pad08[0x24];
    Packet_149388 *head;
} Socket_149388;

extern void *D_001A1B28;
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00148460(void *, void *, s32);

s32 func_00149388(s32 arg0, s32 arg1, Socket_149388 *sock, u8 *buf, s32 len, u32 *flags, s32 arg6) {
    Packet_149388 *pkt;
    u8 *src1;
    u8 *src2;
    s32 n1;
    s32 n2;
    s32 total;
    s32 skip;
    s32 n;

    n2 = 0;
    n1 = 0;
    total = 0;
    src1 = 0;
    src2 = 0;
    pkt = sock->head;
    while (pkt != 0 && len > 0) {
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
            n = n1 < len ? n1 : len;
            func_0011D380(buf, src1, n);
            total += n;
            pkt->offset += n;
            buf += n;
            len -= n;
            if (src2 != 0 && n2 > 0 && len > 0) {
                n = n2 < len ? n2 : len;
                func_0011D380(buf, src2, n);
                buf += n;
                len -= n;
                total += n;
                pkt->offset += n;
            }
        }
        sock->flags = pkt->flags;
        *flags = pkt->flags;
        if (pkt->len1 + pkt->len2 <= pkt->offset + 0x30) {
            func_00148460(D_001A1B28, pkt->data1, (s32)pkt->data2);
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
/* localdecomp:end func_00149388 */
/* localdecomp:start func_00149590 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 80 diffs: with this file's flags; 4 diffs if compiled alone with
 * -fno-strict-aliasing -fno-gcse added (a file cut at 0x00149590; those flags give func_00149270
 * 46 diffs). What stays: the second min, where retail copies len2 into n (move $s0, $a2) and
 * then does slt/movn on n, and this C compares the len2 register first (slt, move, movz).
 * Every if, ternary and order form of the min, and a barrier, give the same 4.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (80 diffs) */
typedef struct { u8 bytes[4]; } Value_149590;
typedef struct { s8 x; s8 y; } Pair_149590;
typedef struct { u8 pad[0x30]; Value_149590 value; Pair_149590 pair; u8 payload[1]; } Data_149590;
typedef struct Packet_149590 {
    u8 pad00[0x18];
    Data_149590 *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    u8 pad28[4];
    struct Packet_149590 *next;
} Packet_149590;
typedef struct {
    u8 pad00[0x2C];
    Packet_149590 *head;
} Socket_149590;
typedef struct { u8 pad0[4]; Value_149590 value; u8 pad1[8]; } Output_149590;

extern void *D_001A1B28;
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00148460(void *, void *, s32);

s32 func_00149590(s32 arg0, s32 arg1, Socket_149590 *sock, u8 *buf, s32 len, s32 *out, Output_149590 *info, s32 *pair, s32 arg8) {
    Packet_149590 *pkt;
    s32 total;
    s32 n;

    *out = 0;
    *pair = 0;
    func_0011D534(info, 0, sizeof(Output_149590));
    total = 0;
    pkt = sock->head;
    if (pkt != 0 && len > 0) {
        func_0011D534(info, 0, sizeof(Output_149590));
        info->value = pkt->data1->value;
        *(Pair_149590 *)pair = pkt->data1->pair;
        n = pkt->len1 - 0x36;
        if (len < n)
            n = len;
        func_0011D380(buf, pkt->data1->payload, n);
        len -= n;
        buf += n;
        total += n;
        if (pkt->data2 != 0 && pkt->len2 > 0 && len > 0) {
            n = pkt->len2;
            if (len < n)
                n = len;
            func_0011D380(buf, pkt->data2, n);
            total += n;
        }
        func_00148460(D_001A1B28, pkt->data1, (s32)pkt->data2);
        sock->head = sock->head->next;
    }
    return total;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00149590\n"
    ".ent func_00149590\n"
    "func_00149590:\n"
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
    "	lui $2, %hi(D_1A1B28)\n"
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
    "	lui $2, %hi(D_1A1B28)\n"
    ".L0014969C:\n"
    "	lw $6, 0x1C($17)\n"
    ".L001496A0:\n"
    "	lw $5, 0x18($17)\n"
    "	jal func_00148460\n"
    "	lw $4, %lo(D_1A1B28)($2)\n"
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
    ".end func_00149590\n"
);
#endif
/* localdecomp:end func_00149590 */
