#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001698A8();
extern s32 func_001694D8(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 func_00169680(DmeRemote *, DmePeerInfo *, s32 *);
typedef struct {
    s32 state;
    u8 pad04[0xC];
    DmeWriteCursor pending;
    u8 pad28[0x18];
    DmeTime timer;
} ReliableRequest;
extern s32 func_001697D8(ReliableRequest *, u8, u32);
extern s32 func_00169680();
extern s32 func_001694D8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001694D8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the order of the first header loads and stores (retail loads
 * peer->type, remote->value, then the player id, and stores the id before the length; all 120
 * orders of the five assignments and temporaries for the loaded values give 4 to 7). Retail's
 * instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
extern void *func_0011D380(void *dst, const void *src, u32 size);

/* The five-byte connect reply: the peer's type and its value, unaligned. */
typedef struct {
    u8 type;
    u8 value[4];
} Reply_1694D8;

/* DmeHandshakeApi (structs/mp_dme_item.h) with the cipher entry at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    u32 (*encrypt)(s32, s32, u8 *, u32);
} CipherApi_1694D8;

extern CipherApi_1694D8 *D_001A1DE0;
extern SocketApi *D_001A1B6C;
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 func_001658B8(void);

s32 func_001694D8(DmeEndpointState *ctx, DmeRemote *remote, DmePeerInfo *peer) {
    DmePacketHeader header;
    Reply_1694D8 reply;
    u32 key = 0;
    u32 sent = 0;
    s32 result;
    s32 length;
    s32 error;

    header.flags = 0x20;
    header.channel = ctx->slot.playerId;
    header.id = remote->value;
    header.length = 5;
    reply.type = peer->type;
    header.sequence = 0;
    __builtin_memcpy(reply.value, &peer->value, 4);
    result = func_00167608(ctx, remote, &header, (s32)&reply, 5);
    if (result != 0) {
        __builtin_memcpy(ctx->buffer, &header, sizeof(header));
        if (func_001658B8() == 1) {
            length = 0x15;
            key = D_001A1DE0->encrypt(-1, remote->handle, (u8 *)&reply, 5);
            __builtin_memcpy(ctx->buffer + 0xC, &reply, 5);
            __builtin_memcpy(ctx->buffer + 0x11, &key, 4);
        } else {
            length = 0x11;
            __builtin_memcpy(ctx->buffer + 0xC, &reply, 5);
        }
        error = D_001A1B6C->sendTo(ctx->handle, remote->destination, remote->channel, ctx->buffer,
                                   length, &sent);
        if (sent != length) {
            result = 12;
        }
        if (error) {
            result = 16;
        }
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_001694D8\n"
    ".ent func_001694D8\n"
    "func_001694D8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	daddu $12, $6, $0\n"
    "	sd $16, 0x30($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x38($sp)\n"
    "	addiu $2, $0, 0x20\n"
    "	sd $18, 0x40($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $20, 0x50($sp)\n"
    "	addiu $20, $sp, 0x10\n"
    "	sd $19, 0x48($sp)\n"
    "	addiu $3, $0, 0x5\n"
    "	sd $31, 0x58($sp)\n"
    "	daddu $6, $sp, $0\n"
    "	daddu $7, $20, $0\n"
    "	lbu $11, 0x0($12)\n"
    "	lw $10, 0x68($18)\n"
    "	lbu $9, 0x7C($16)\n"
    "	sw $10, 0x4($sp)\n"
    "	sb $2, 0x0($sp)\n"
    "	sb $9, 0x1($sp)\n"
    "	sh $3, 0x2($sp)\n"
    "	sb $11, 0x10($sp)\n"
    "	sw $0, 0x20($sp)\n"
    "	sw $0, 0x24($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	lwl $2, 0xB($12)\n"
    "	lwr $2, 0x8($12)\n"
    "	swl $2, 0x14($sp)\n"
    "	swr $2, 0x11($sp)\n"
    "	jal func_00167608\n"
    "	addiu $8, $0, 0x5\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L0016965C\n"
    "	daddu $2, $17, $0\n"
    "	lw $2, 0x44($16)\n"
    "	ldl $3, 0x7($sp)\n"
    "	ldr $3, 0x0($sp)\n"
    "	lwl $4, 0xB($sp)\n"
    "	lwr $4, 0x8($sp)\n"
    "	sdl $3, 0x7($2)\n"
    "	sdr $3, 0x0($2)\n"
    "	swl $4, 0xB($2)\n"
    "	jal func_001658B8\n"
    "	swr $4, 0x8($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	addiu $3, $0, 0x1\n"
    "	daddu $6, $20, $0\n"
    "	bne $2, $3, .L001695F8\n"
    "	addiu $7, $0, 0x5\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    "	lw $5, 0x80($18)\n"
    "	lw $3, %lo(D_1A1DE0)($2)\n"
    "	lw $2, 0x3C($3)\n"
    "	jalr $2\n"
    "	addiu $19, $0, 0x15\n"
    "	lw $3, 0x44($16)\n"
    "	sw $2, 0x20($sp)\n"
    "	lwl $9, 0x3($20)\n"
    "	lwr $9, 0x0($20)\n"
    "	lb $10, 0x4($20)\n"
    "	swl $9, 0xF($3)\n"
    "	swr $9, 0xC($3)\n"
    "	sb $10, 0x10($3)\n"
    "	lw $2, 0x44($16)\n"
    "	lwl $5, 0x23($sp)\n"
    "	lwr $5, 0x20($sp)\n"
    "	swl $5, 0x14($2)\n"
    "	swr $5, 0x11($2)\n"
    "	b .L0016961C\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    "	nop\n"
    ".L001695F8:\n"
    "	lw $2, 0x44($16)\n"
    "	addiu $19, $0, 0x11\n"
    "	lwl $3, 0x3($20)\n"
    "	lwr $3, 0x0($20)\n"
    "	lb $4, 0x4($20)\n"
    "	swl $3, 0xF($2)\n"
    "	swr $3, 0xC($2)\n"
    "	sb $4, 0x10($2)\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    ".L0016961C:\n"
    "	lw $4, 0x0($16)\n"
    "	lw $3, %lo(D_1A1B6C)($2)\n"
    "	daddu $8, $19, $0\n"
    "	lw $5, 0x8($18)\n"
    "	addiu $9, $sp, 0x24\n"
    "	lw $2, 0x20($3)\n"
    "	lw $6, 0xC($18)\n"
    "	jalr $2\n"
    "	lw $7, 0x44($16)\n"
    "	addiu $5, $0, 0xC\n"
    "	lw $3, 0x24($sp)\n"
    "	addiu $4, $0, 0x10\n"
    "	xor $3, $3, $19\n"
    "	movn $17, $5, $3\n"
    "	movn $17, $4, $2\n"
    "	daddu $2, $17, $0\n"
    ".L0016965C:\n"
    "	ld $16, 0x30($sp)\n"
    "	ld $17, 0x38($sp)\n"
    "	ld $18, 0x40($sp)\n"
    "	ld $19, 0x48($sp)\n"
    "	ld $20, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_001694D8\n"
);
#endif
/* localdecomp:end func_001694D8 */
/* localdecomp:start func_00169680 */
/* A peer record's first word, also read as its flags byte (bit 1 reliable, bit 2 ack). */
typedef struct {
    union {
        u32 word;
        u8 flags;
    } head;
    u32 id;
    s32 sequence;
} PeerView_169680;

/* The remote's sequence numbers: last reliable packet and last acknowledgement. */
typedef struct {
    s32 state;
    u8 pad04[0x24];
    DmeWriteCursor second;
    u8 pad40[0x34];
    s32 reliableSequence;
    s32 ackSequence;
} RemoteSeq_169680;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

/* Tells whether a packet from a peer is a duplicate: *duplicate is set to 1 when an
   acknowledgement is already covered or still queued, or a reliable packet is old. */
s32 func_00169680(DmeRemote *remote, DmePeerInfo *info, s32 *duplicate) {
    RemoteSeq_169680 *conn = (RemoteSeq_169680 *)remote;
    PeerView_169680 *peer = (PeerView_169680 *)info;
    DmeBlock *node;
    DmePacketHeader *header;

    *duplicate = 0;
    if (conn == 0) {
        return 1;
    }
    if (conn->state != 0) {
        if ((peer->head.word & 6) == 6 || (peer->head.flags & 4)) {
            if (conn->ackSequence - peer->sequence >= 0 && conn->ackSequence != 0) {
                *duplicate = 1;
            } else {
                for (node = func_00162300(&conn->second); node != 0; node = node->next) {
                    if (node->size != 0) {
                        header = (DmePacketHeader *)func_00162610((u8 *)node);
                        if ((header->flags & 4) && header->sequence == peer->sequence) {
                            *duplicate = 1;
                            break;
                        }
                    }
                }
            }
        } else if (peer->head.flags & 2) {
            if (conn->reliableSequence - peer->sequence >= 0) {
                *duplicate = 1;
                if ((u32)conn->reliableSequence <= 0x7FFFFFFE && peer->sequence < 0) {
                    conn->reliableSequence = peer->sequence;
                    *duplicate = 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00169680 */
/* localdecomp:start func_001697D8 */
typedef struct {
    u8 pad00[0x50];
    DmeTime timer;
    u32 pending;
    u32 deviation;
    u32 average;
    u32 timeout;
} Rtt_001697D8;
extern s32 func_001532E0(DmeTime *, u32 *);

s32 func_001697D8(ReliableRequest *request, u8 flags, u32 sequence) {
    Rtt_001697D8 *rtt = (Rtt_001697D8 *)request;
    u32 sample;
    u32 average;
    u32 deviation;
    u32 margin;
    u32 timeout;
    s32 diff;

    if (rtt == 0) {
        return 1;
    }
    if ((flags & 4) && rtt->pending != 0 && sequence == rtt->pending) {
        func_001532E0(&rtt->timer, &sample);
        average = rtt->average;
        deviation = rtt->deviation;
        if (average == 0) {
            average = sample;
            deviation = sample >> 1;
        } else {
            diff = average - sample;
            diff = diff < 0 ? -diff : diff;
            deviation = (deviation * 3 + diff) >> 2;
            average = (average * 7 + sample) >> 3;
        }
        margin = deviation;
        if (margin == 0) {
            margin = 1;
        }
        timeout = average + margin;
        rtt->average = average;
        rtt->deviation = deviation;
        if (timeout > 500) {
            timeout = 500;
        }
        rtt->pending = 0;
        rtt->timeout = timeout;
    }
    return 0;
}
/* localdecomp:end func_001697D8 */
/* localdecomp:start func_001698A8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: in the own-socket arm the address of D_001A1B6C and the constant 1
 * for options.flags are computed in the other order (two words swapped). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (2 diffs) */
/* The socket methods at D_001A1B6C used to open an endpoint. */
typedef struct {
    u8 pad00[8];
    s32 (*restart)(void);
    u8 pad0c[8];
    s32 (*connect)(DmeItem **socket, u32 address, s32 port, SocketOptions *options);
    u8 pad18[0x3C - 0x18];
    s32 (*getAddress)(u32 *address);
    u8 pad40[0x54 - 0x40];
    s32 (*getPort)(DmeItem *socket, u32 *port);
} SocketOpenApi;

extern SocketOpenApi *D_001A1B6C;
extern DmeItem *D_001A2A70;
extern u32 D_001A2A74;
extern u8 *D_001A2A78;
extern u8 *D_001A2A7C;
extern DmeEndpointState *D_001D7DC8[8];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152150(void *, unsigned long);

s32 func_001698A8(DmeEndpointState *state) {
    SocketOptions options;
    DmeEndpointState **slot;
    s32 result;

    if (state->slot.index < 8) {
        if (state->capacity >= 0x59F) {
            return 1;
        }
        if (D_001A2A70 == 0) {
            D_001A2A74 = state->port;
            func_00152150(&D_001A2A78, 0x5AA);
            if (D_001A2A78 == 0) {
                return 9;
            }
            func_00152150(&D_001A2A7C, 0x5AA);
            if (D_001A2A7C == 0) {
                return 9;
            }
            func_0011D534(D_001D7DC8, 0, sizeof(D_001D7DC8));
            func_0011D534(&options, 0, sizeof(options));
            options.capacity = 0x5AA;
            options.flags = 1;
            result = D_001A1B6C->connect(&D_001A2A70, 0, D_001A2A74, &options);
            if (result == 5) {
                if (D_001A1B6C->restart() != 0) {
                    return 0x10;
                }
                if (D_001A1B6C->connect(&D_001A2A70, 0, D_001A2A74, &options) != 0) {
                    return 0x10;
                }
            } else if (result != 0) {
                return 0x10;
            }
            if (D_001A1B6C->getPort(D_001A2A70, &D_001A2A74) != 0) {
                return 0x10;
            }
            state->port = D_001A2A74;
        }
        /* FAKEMATCH: do { } while (0) groups the slot and port tests (retail's branch forms) */
        do {
            if (D_001D7DC8[state->slot.index] != 0) {
                return 0x11;
            }
            if (state->port != D_001A2A74) {
                return 0x10;
            }
        } while (0);
        D_001D7DC8[state->slot.index] = state;
        state->handle = D_001A2A70;
        state->buffer = D_001A2A78;
        state->receiveBuffer = D_001A2A7C;
    } else {
        if (state->capacity >= 0x59F) {
            return 1;
        }
        func_00152150(&state->buffer, state->capacity + 0xC);
        if (state->buffer == 0) {
            return 9;
        }
        func_00152150(&state->receiveBuffer, state->capacity + 0xC);
        if (state->receiveBuffer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.capacity = state->capacity + 0xC;
        options.flags = 1;
        result = D_001A1B6C->connect(&state->handle, 0, state->port, &options);
        if (result == 5) {
            if (D_001A1B6C->restart() != 0) {
                return 0x10;
            }
            if (D_001A1B6C->connect(&state->handle, 0, state->port, &options) != 0) {
                return 0x10;
            }
        } else if (result != 0) {
            return 0x10;
        }
        if (D_001A1B6C->getPort(state->handle, &state->port) != 0) {
            return 0x10;
        }
    }
    return D_001A1B6C->getAddress(&state->address) != 0 ? 0x10 : 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_001698A8\n"
    ".ent func_001698A8\n"
    "func_001698A8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $31, 0x50($sp)\n"
    "	lw $5, 0x7C($17)\n"
    "	sltiu $2, $5, 0x8\n"
    "	beql $2, $0, .L00169A98\n"
    "	lw $5, 0x58($17)\n"
    "	lw $3, 0x58($17)\n"
    "	sltiu $3, $3, 0x59F\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x1\n"
    "	lui $20, %hi(D_1A2A70)\n"
    "	addiu $19, $20, %lo(D_1A2A70)\n"
    "	lw $2, 0x0($19)\n"
    "	bnel $2, $0, .L00169A3C\n"
    "	lui $22, %hi(D_1D7DC8)\n"
    "	lw $2, 0x78($17)\n"
    "	lui $23, %hi(D_1A2A74)\n"
    "	lui $16, %hi(D_1A2A78)\n"
    "	addiu $18, $23, %lo(D_1A2A74)\n"
    "	addiu $16, $16, %lo(D_1A2A78)\n"
    "	sw $2, 0x0($18)\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00152150\n"
    "	addiu $5, $0, 0x5AA\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lui $16, %hi(D_1A2A7C)\n"
    "	addiu $5, $0, 0x5AA\n"
    "	addiu $16, $16, %lo(D_1A2A7C)\n"
    "	jal func_00152150\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lui $22, %hi(D_1D7DC8)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x20\n"
    "	jal func_0011D534\n"
    "	addiu $4, $22, %lo(D_1D7DC8)\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $sp, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	jal func_0011D534\n"
    "	lui $21, %hi(D_1A1B6C)\n"
    "	addiu $16, $21, %lo(D_1A1B6C)\n"
    "	addiu $3, $0, 0x5AA\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $6, 0x0($16)\n"
    "	sw $3, 0x4($sp)\n"
    "	daddu $4, $19, $0\n"
    "	sw $2, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($6)\n"
    "	daddu $7, $sp, $0\n"
    "	jalr $2\n"
    "	lw $6, 0x0($18)\n"
    "	daddu $3, $2, $0\n"
    "	addiu $2, $0, 0x5\n"
    "	bne $3, $2, .L00169A08\n"
    "	nop\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, 0x0($16)\n"
    "	daddu $4, $19, $0\n"
    "	lw $6, 0x0($18)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L00169A14\n"
    "	lw $3, %lo(D_1A1B6C)($21)\n"
    "	b .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	nop\n"
    ".L00169A08:\n"
    "	bnez $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, %lo(D_1A1B6C)($21)\n"
    ".L00169A14:\n"
    "	addiu $16, $23, %lo(D_1A2A74)\n"
    "	lw $4, %lo(D_1A2A70)($20)\n"
    "	lw $2, 0x54($3)\n"
    "	jalr $2\n"
    "	daddu $5, $16, $0\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $2, 0x0($16)\n"
    "	lw $5, 0x7C($17)\n"
    "	sw $2, 0x78($17)\n"
    ".L00169A3C:\n"
    "	addiu $2, $22, %lo(D_1D7DC8)\n"
    "	sll $3, $5, 2\n"
    "	addu $5, $3, $2\n"
    "	lw $4, 0x0($5)\n"
    "	bnel $4, $0, .L00169BD0\n"
    "	addiu $2, $0, 0x11\n"
    "	lui $2, %hi(D_1A2A74)\n"
    "	lw $4, 0x78($17)\n"
    "	lw $3, %lo(D_1A2A74)($2)\n"
    "	bne $4, $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $2, %lo(D_1A2A70)($20)\n"
    "	lui $3, %hi(D_1A2A78)\n"
    "	sw $17, 0x0($5)\n"
    "	lui $4, %hi(D_1A2A7C)\n"
    "	sw $2, 0x0($17)\n"
    "	lui $21, %hi(D_1A1B6C)\n"
    "	lw $2, %lo(D_1A2A78)($3)\n"
    "	sw $2, 0x44($17)\n"
    "	lw $3, %lo(D_1A2A7C)($4)\n"
    "	b .L00169BB4\n"
    "	sw $3, 0x48($17)\n"
    "	nop\n"
    ".L00169A98:\n"
    "	sltiu $3, $5, 0x59F\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $5, $5, 0xC\n"
    "	addiu $16, $17, 0x44\n"
    "	dsll32 $5, $5, 0\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00152150\n"
    "	dsrl32 $5, $5, 0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $5, 0x58($17)\n"
    "	addiu $16, $17, 0x48\n"
    "	daddu $4, $16, $0\n"
    "	addiu $5, $5, 0xC\n"
    "	dsll32 $5, $5, 0\n"
    "	jal func_00152150\n"
    "	dsrl32 $5, $5, 0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	jal func_0011D534\n"
    "	lui $21, %hi(D_1A1B6C)\n"
    "	lw $3, 0x58($17)\n"
    "	addiu $16, $21, %lo(D_1A1B6C)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $3, $3, 0xC\n"
    "	lw $6, 0x0($16)\n"
    "	sw $3, 0x4($sp)\n"
    "	daddu $4, $17, $0\n"
    "	sw $2, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($6)\n"
    "	daddu $7, $sp, $0\n"
    "	lw $6, 0x78($17)\n"
    "	jalr $2\n"
    "	daddu $18, $21, $0\n"
    "	daddu $3, $2, $0\n"
    "	addiu $2, $0, 0x5\n"
    "	bne $3, $2, .L00169B90\n"
    "	nop\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, 0x0($16)\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x78($17)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L00169B98\n"
    "	addiu $2, $0, 0x10\n"
    "	b .L00169BD4\n"
    "	ld $16, 0x10($sp)\n"
    ".L00169B90:\n"
    "	bnez $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    ".L00169B98:\n"
    "	lw $3, %lo(D_1A1B6C)($18)\n"
    "	addiu $5, $17, 0x78\n"
    "	lw $2, 0x54($3)\n"
    "	jalr $2\n"
    "	lw $4, 0x0($17)\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    ".L00169BB4:\n"
    "	lw $3, %lo(D_1A1B6C)($21)\n"
    "	lw $2, 0x3C($3)\n"
    "	jalr $2\n"
    "	addiu $4, $17, 0x74\n"
    "	addiu $3, $0, 0x10\n"
    "	movz $3, $0, $2\n"
    "	daddu $2, $3, $0\n"
    ".L00169BD0:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00169BD4:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $31, 0x50($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_001698A8\n"
);
#endif
/* localdecomp:end func_001698A8 */
