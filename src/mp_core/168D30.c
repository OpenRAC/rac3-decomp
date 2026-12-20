#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168D30();
extern s32 func_00168DE8();
extern s32 func_00168F50(DmeEndpointState *ctx, DmePacketHeader *header, DmeRemote *remote);
/* --- end of declarations from other files --- */

/* A reliable-channel request as 00168DE8 sees it: the state word, the pool of
 * records still waiting for an acknowledgement at 0x10 and the timer at 0x40. */
typedef struct {
    s32 state;
    u8 pad04[0xC];
    DmeWriteCursor pending;
    u8 pad28[0x18];
    DmeTime timer;
} ReliableRequest;

/* A waiting record's address, also read as a packet header. */
typedef union {
    PacketAddress address;
    struct {
        u8 flags;
        u8 channel;
        u16 length;
    } header;
    u32 word;
} PendingAddress;

extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_001697D8(ReliableRequest *, u8, u32);
extern s32 func_001532C8(DmeTime *);

/* localdecomp:start func_00168D30 */
typedef struct {
    ReliableRequest base;
    u8 pad[0x68 - sizeof(ReliableRequest)];
    u32 id;
} ReliableRequestId_00168D30;

typedef struct {
    u8 pad00[0x7C];
    u8 channel;
} Channel_00168D30;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_0011D2EC(const void *, const void *, u32);
extern s32 func_001532C8(DmeTime *);

s32 func_00168D30(Channel_00168D30 *channel, DmePacketHeader *header, ReliableRequestId_00168D30 *request) {
    DmePacketHeader expected;
    s32 result = 0;
    s32 different;
    s32 state;
    s32 acked; /* the state of an acknowledged request */

    if (request == 0) {
        return 3;
    }
    func_0011D534(&expected, 0, sizeof(expected));
    expected.channel = channel->channel;
    expected.id = request->id;
    acked = 12;
    different = func_0011D2EC(&expected, header, sizeof(expected));
    state = request->base.state;
    if (different == 0 && state == acked) {
        func_001532C8(&request->base.timer);
    } else if (state == acked) {
        result = 4;
    } else {
        result = 5;
    }
    return result;
}
/* localdecomp:end func_00168D30 */
/* localdecomp:start func_00168DE8 */
s32 func_00168DE8(ReliableRequest *request, u8 *reply)
{
    PendingAddress entry;
    u32 id = 0;
    u8 flags;
    s32 result;
    DmeBlock *block;

    if (request == 0) {
        return 3;
    }
    __builtin_memcpy(&id, reply + 1, 4);
    flags = reply[0];
    result = func_001697D8(request, flags, id);
    block = func_00162300(&request->pending);
    while (block != 0) {
        if (block->size != 0) {
            result = func_00167A40((u8 *)block, &entry.address);
            if (result == 0 && entry.header.flags == flags && entry.address.last == id) {
                if (func_001621E8(&request->pending, block) != 0) {
                    result = 10;
                }
                if (entry.header.length == 0) {
                    if (entry.header.flags & 0x40) {
                        request->state = 11;
                    }
                    if (entry.header.flags & 0x10) {
                        request->state = 4;
                    }
                } else if ((entry.word & 0xFFFF8000) == 0x408000) {
                    request->state = 11;
                }
                func_001532C8(&request->timer);
                return result;
            }
        }
        block = block->next;
    }
    return result;
}
/* localdecomp:end func_00168DE8 */
/* localdecomp:start func_00168F50 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 90 diffs: the endpoint, result and pool pointer get other saved registers
 * ($s5/$s4/$s3 for retail's $s3/$s5/$s4), and retail shares one 'error: return 10, else placed =
 * 1 and break' tail between the two insert arms and reloads the packet flags after a duplicate (a
 * shared tail gives 117). Retail's instructions, with symbol names. */
#if 0 /* C version (90 diffs) */
/* The remote as 00168F50 reads it: the receive pool at 0x28, a timer at 0x40,
 * the ordered sequence at 0x74 and the next expected sequence at 0x78. */
typedef struct {
    u8 pad00[0x28];
    DmeWriteCursor second;
    DmeTime timer;
    u8 pad48[0x2C];
    u32 ordered;
    u32 detail;
} ReliableRemote;

extern s32 func_00169680();
extern s32 func_001694D8();
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern s32 func_00162100(DmeWriteCursor *, void *, u32);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

s32 func_00168F50(DmeEndpointState *endpoint, DmePacketHeader *packet, ReliableRemote *remote)
{
    DmePacketHeader header;
    DmeWriteCursor *pool;
    DmeBlock *block;
    DmeBlock *previous = 0;
    s32 placed = 0;
    s32 duplicate = 0;
    s32 result;
    u32 flags;

    func_001532C8(&remote->timer);
    result = func_00169680(remote, packet, &duplicate);
    if (duplicate == 0) {
    flags = packet->flags;
    if (flags & 4) {
        pool = &remote->second;
        for (block = func_00162300(pool); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            __builtin_memcpy(&header, func_00162610((u8 *)block), sizeof(header));
            if (!(header.flags & 4)) {
                continue;
            }
            if ((s32)(header.sequence - packet->sequence) > 0 &&
                ((header.sequence <= 0x7FFFFFFE && packet->sequence <= 0x7FFFFFFE) ||
                 (header.sequence > 0x7FFFFFFE && packet->sequence > 0x7FFFFFFE))) {
                if (previous != 0) {
                    if (remote->second.size - remote->second.used < 0x5AB) {
                        return result;
                    }
                    if (func_00161F78(pool, previous, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                } else {
                    if (packet->sequence != remote->detail + 1) {
                        if (remote->second.size - remote->second.used < 0x5AB) {
                            return result;
                        }
                    }
                    if (func_00162100(pool, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                }
            }
            previous = block;
        }
        if (!placed) {
            if (remote->second.size - remote->second.used < 0x5AB) {
                return result;
            }
            block = func_00162338(pool);
            if (block == 0) {
                return 10;
            }
            if (func_00161F78(pool, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                return 10;
            }
        }
        result = func_001694D8(endpoint, remote, packet);
        return result;
    }
    if (remote->second.size - remote->second.used < 0x5AB) {
        return result;
    }
    if (flags & 2) {
        remote->ordered = packet->sequence;
    }
    block = func_00162338(&remote->second);
    if (block == 0) {
        return 10;
    }
    if (func_00161F78(&remote->second, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
        return 10;
    }
    return result;
    }
    if (packet->flags & 4) {
        result = func_001694D8(endpoint, remote, packet);
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00168F50\n"
    ".ent func_00168F50\n"
    "func_00168F50:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $6, $0\n"
    "	sd $19, 0x38($sp)\n"
    "	daddu $19, $4, $0\n"
    "	addiu $4, $17, 0x40\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $21, 0x48($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $22, 0x50($sp)\n"
    "	daddu $22, $0, $0\n"
    "	sd $23, 0x58($sp)\n"
    "	daddu $23, $0, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x60($sp)\n"
    "	jal func_001532C8\n"
    "	sw $0, 0x10($sp)\n"
    "	addiu $6, $sp, 0x10\n"
    "	daddu $4, $17, $0\n"
    "	jal func_00169680\n"
    "	daddu $5, $18, $0\n"
    "	daddu $21, $2, $0\n"
    "	lw $2, 0x10($sp)\n"
    "	bnel $2, $0, .L001691D0\n"
    "	lbu $2, 0x0($18)\n"
    "	lbu $4, 0x0($18)\n"
    "	andi $2, $4, 0x4\n"
    "	beqz $2, .L00169160\n"
    "	addiu $20, $17, 0x28\n"
    "	jal func_00162300\n"
    "	daddu $4, $20, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001690F4\n"
    "	nop\n"
    "	lw $2, 0x0($16)\n"
    ".L00168FE0:\n"
    "	beql $2, $0, .L001690EC\n"
    "	lw $16, 0x4($16)\n"
    "	jal func_00162610\n"
    "	daddu $4, $16, $0\n"
    "	ldl $3, 0x7($2)\n"
    "	ldr $3, 0x0($2)\n"
    "	lwl $4, 0xB($2)\n"
    "	lwr $4, 0x8($2)\n"
    "	sdl $3, 0x7($sp)\n"
    "	sdr $3, 0x0($sp)\n"
    "	swl $4, 0xB($sp)\n"
    "	swr $4, 0x8($sp)\n"
    "	lbu $2, 0x0($sp)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L001690E8\n"
    "	lw $5, 0x8($sp)\n"
    "	lw $6, 0x8($18)\n"
    "	subu $2, $5, $6\n"
    "	blezl $2, .L001690E8\n"
    "	daddu $22, $16, $0\n"
    "	lui $4, (0x7FFFFFFE >> 16)\n"
    "	ori $4, $4, (0x7FFFFFFE & 0xFFFF)\n"
    "	sltu $2, $4, $5\n"
    "	bnez $2, .L00169058\n"
    "	sltu $3, $4, $6\n"
    "	beqz $3, .L00169060\n"
    "	nop\n"
    "	b .L001690E8\n"
    "	daddu $22, $16, $0\n"
    "	nop\n"
    ".L00169058:\n"
    "	beql $3, $0, .L001690E8\n"
    "	daddu $22, $16, $0\n"
    ".L00169060:\n"
    "	beql $22, $0, .L001690A0\n"
    "	lw $2, 0x78($17)\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnel $2, $0, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $5, $22, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $4, $20, $0\n"
    "	jal func_00161F78\n"
    "	addiu $7, $7, 0xC\n"
    "	b .L001690D8\n"
    "	nop\n"
    ".L001690A0:\n"
    "	addiu $2, $2, 0x1\n"
    "	beql $6, $2, .L001690C8\n"
    "	lhu $6, 0x2($18)\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnez $2, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	lhu $6, 0x2($18)\n"
    ".L001690C8:\n"
    "	daddu $4, $20, $0\n"
    "	lw $5, 0x48($19)\n"
    "	jal func_00162100\n"
    "	addiu $6, $6, 0xC\n"
    ".L001690D8:\n"
    "	bnez $2, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	b .L001690F4\n"
    "	addiu $23, $0, 0x1\n"
    ".L001690E8:\n"
    "	lw $16, 0x4($16)\n"
    ".L001690EC:\n"
    "	bnel $16, $0, .L00168FE0\n"
    "	lw $2, 0x0($16)\n"
    ".L001690F4:\n"
    "	bnez $23, .L0016914C\n"
    "	daddu $4, $19, $0\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnel $2, $0, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	jal func_00162338\n"
    "	daddu $4, $20, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $4, $20, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00161F78\n"
    "	addiu $7, $7, 0xC\n"
    "	bnez $2, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	daddu $4, $19, $0\n"
    ".L0016914C:\n"
    "	daddu $5, $17, $0\n"
    "	jal func_001694D8\n"
    "	daddu $6, $18, $0\n"
    "	b .L001691EC\n"
    "	daddu $21, $2, $0\n"
    ".L00169160:\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnez $2, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	andi $2, $4, 0x2\n"
    "	beql $2, $0, .L00169190\n"
    "	addiu $17, $17, 0x28\n"
    "	lw $2, 0x8($18)\n"
    "	sw $2, 0x74($17)\n"
    "	addiu $17, $17, 0x28\n"
    ".L00169190:\n"
    "	jal func_00162338\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00161F78\n"
    "	addiu $7, $7, 0xC\n"
    "	beqz $2, .L001691EC\n"
    "	addiu $2, $0, 0xA\n"
    "	b .L001691F4\n"
    "	ld $16, 0x20($sp)\n"
    "	nop\n"
    ".L001691D0:\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L001691EC\n"
    "	daddu $4, $19, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal func_001694D8\n"
    "	daddu $6, $18, $0\n"
    "	daddu $21, $2, $0\n"
    ".L001691EC:\n"
    "	daddu $2, $21, $0\n"
    ".L001691F0:\n"
    "	ld $16, 0x20($sp)\n"
    ".L001691F4:\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $31, 0x60($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00168F50\n"
);
#endif
/* localdecomp:end func_00168F50 */
