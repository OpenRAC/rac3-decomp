#include "structs/mp_dme_item.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166530(DmeEndpointState *, DmeRemote *, u8, s32, s32);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern void *func_0011D380(void *dst, const void *src, u32 size);
s32 func_00166778(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size);

/* localdecomp:start func_00166530 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 132 diffs: control flow, checks and calls are retail's; register allocation
 * differs: this C hoists 0x50020 out of the loop and ranks it above data, where retail gives $s6
 * to data, $s7 to the 0xFFFF00FF mask and $fp to flags & 2. Retail's instructions, with symbol
 * names. */
#if 0 /* C version (132 diffs) */

typedef struct {
    u8 data[12];
} AddressBytes_166530;

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_166530;

typedef struct {
    u8 pad00[0x58];
    u32 waitSequence;
    u8 pad5c[0x7C - 0x5C];
    u32 orderedCount;
} RemoteView_166530;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167978(); /* AddressBytes_166530 * here; unprototyped so 167978.c keeps its own types */
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167738(DmeEndpointState *, DmeRemote *, u8, DmeBlock *, s32, s32);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

s32 func_00166530(DmeEndpointState *ctx, DmeRemote *remote, u8 flags, s32 data, s32 length)
{
    Entry_166530 entry;
    AddressBytes_166530 address;
    DmeBlock *node;
    DmeBlock *found = 0;
    s32 result;

    if (!ctx) {
        return 2;
    }
    if (!remote) {
        return 3;
    }
    if (remote->state != 12) {
        return 3;
    }
    if (!data || !length || ctx->capacity < (u32)length) {
        return 1;
    }
    node = func_00162300(&remote->first);
    if (!node) {
        return 10;
    }
    for (; node; node = node ? node->next : 0) {
        if (func_00167978(node, &address)) {
            continue;
        }
        if (func_00167A40((u8 *)node, &entry.address)) {
            continue;
        }
        if (address.data[0]) {
            continue;
        }
        if (entry.word & 0x81) {
            continue;
        }
        if (found && (flags & 2) && (entry.header.flags & 2)) {
            found = 0;
        }
        if (((flags ^ entry.header.flags) & 7) == 0 && !found) {
            if (entry.header.length + length <= ctx->capacity) {
                found = node;
            }
        } else if ((entry.word & 0xFFFF00FF) == 0x50020) {
            found = node;
            break;
        }
    }
    if (found) {
        result = func_00167738(ctx, remote, flags, found, data, length);
        if (result) {
            return result;
        }
    } else {
        func_00167530(ctx, remote, flags, &entry.header);
        entry.header.flags |= 0x40;
        entry.header.length = length;
        result = func_00167608(ctx, remote, &entry.header, data, length);
        if (result) {
            return result;
        }
        if (((RemoteView_166530 *)remote)->waitSequence == 0 && (flags & 4)) {
            ((RemoteView_166530 *)remote)->waitSequence = entry.header.sequence;
        }
    }
    if (flags & 1) {
        ((RemoteView_166530 *)remote)->orderedCount++;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00166530\n"
    ".ent func_00166530\n"
    "func_00166530:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $19, 0x38($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $20, 0x40($sp)\n"
    "	daddu $20, $8, $0\n"
    "	sd $21, 0x48($sp)\n"
    "	andi $21, $6, 0xFF\n"
    "	sd $22, 0x50($sp)\n"
    "	daddu $22, $7, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $23, 0x58($sp)\n"
    "	sd $fp, 0x60($sp)\n"
    "	beqz $18, .L00166744\n"
    "	sd $31, 0x68($sp)\n"
    "	beqz $17, .L00166744\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $4, 0x0($17)\n"
    "	addiu $3, $0, 0xC\n"
    "	bnel $4, $3, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	beqz $22, .L00166744\n"
    "	addiu $2, $0, 0x1\n"
    "	beql $20, $0, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $2, 0x58($18)\n"
    "	sltu $2, $2, $20\n"
    "	bnez $2, .L00166744\n"
    "	addiu $2, $0, 0x1\n"
    "	lui $23, (0xFFFF00FF >> 16)\n"
    "	jal func_00162300\n"
    "	addiu $4, $17, 0x10\n"
    "	andi $fp, $21, 0x2\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L001665D8\n"
    "	ori $23, $23, (0xFFFF00FF & 0xFFFF)\n"
    "	b .L00166744\n"
    "	addiu $2, $0, 0xA\n"
    ".L001665D8:\n"
    "	addiu $2, $sp, 0x10\n"
    ".L001665DC:\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00167978\n"
    "	daddu $5, $2, $0\n"
    "	bnel $2, $0, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal func_00167A40\n"
    "	daddu $5, $sp, $0\n"
    "	bnez $2, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	lbu $2, 0x10($sp)\n"
    "	bnez $2, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	andi $2, $3, 0x81\n"
    "	bnel $2, $0, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	beqz $19, .L00166634\n"
    "	lbu $4, 0x0($sp)\n"
    "	beqz $fp, .L00166634\n"
    "	andi $2, $4, 0x2\n"
    "	movn $19, $0, $2\n"
    ".L00166634:\n"
    "	xor $2, $21, $4\n"
    "	andi $2, $2, 0x7\n"
    "	bnez $2, .L00166670\n"
    "	lui $2, (0x50020 >> 16)\n"
    "	bnez $19, .L00166674\n"
    "	and $3, $3, $23\n"
    "	lhu $2, 0x2($sp)\n"
    "	lw $3, 0x58($18)\n"
    "	addu $2, $2, $20\n"
    "	sltu $3, $3, $2\n"
    "	beql $3, $0, .L00166680\n"
    "	daddu $19, $16, $0\n"
    "	b .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	nop\n"
    ".L00166670:\n"
    "	and $3, $3, $23\n"
    ".L00166674:\n"
    "	ori $2, $2, (0x50020 & 0xFFFF)\n"
    "	beql $3, $2, .L00166698\n"
    "	daddu $19, $16, $0\n"
    ".L00166680:\n"
    "	daddu $2, $0, $0\n"
    ".L00166684:\n"
    "	bnel $16, $0, .L0016668C\n"
    "	lw $2, 0x4($16)\n"
    ".L0016668C:\n"
    "	daddu $16, $2, $0\n"
    "	bnel $16, $0, .L001665DC\n"
    "	addiu $2, $sp, 0x10\n"
    ".L00166698:\n"
    "	beqz $19, .L001666C8\n"
    "	daddu $4, $18, $0\n"
    "	daddu $7, $19, $0\n"
    "	daddu $8, $22, $0\n"
    "	daddu $9, $20, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal func_00167738\n"
    "	daddu $6, $21, $0\n"
    "	beqz $2, .L00166724\n"
    "	ld $16, 0x20($sp)\n"
    "	b .L0016674C\n"
    "	ld $17, 0x28($sp)\n"
    ".L001666C8:\n"
    "	daddu $5, $17, $0\n"
    "	daddu $6, $21, $0\n"
    "	jal func_00167530\n"
    "	daddu $7, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	lbu $2, 0x0($sp)\n"
    "	daddu $7, $22, $0\n"
    "	daddu $8, $20, $0\n"
    "	daddu $5, $17, $0\n"
    "	ori $2, $2, 0x40\n"
    "	daddu $6, $sp, $0\n"
    "	sb $2, 0x0($sp)\n"
    "	jal func_00167608\n"
    "	sh $20, 0x2($sp)\n"
    "	bnez $2, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $2, 0x58($17)\n"
    "	bnez $2, .L00166728\n"
    "	andi $2, $21, 0x1\n"
    "	andi $2, $21, 0x4\n"
    "	beqz $2, .L00166724\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x58($17)\n"
    ".L00166724:\n"
    "	andi $2, $21, 0x1\n"
    ".L00166728:\n"
    "	andi $2, $2, 0xFF\n"
    "	beqz $2, .L00166744\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x7C($17)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0x7C($17)\n"
    "	daddu $2, $0, $0\n"
    ".L00166744:\n"
    "	ld $16, 0x20($sp)\n"
    ".L00166748:\n"
    "	ld $17, 0x28($sp)\n"
    ".L0016674C:\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $fp, 0x60($sp)\n"
    "	ld $31, 0x68($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00166530\n"
);
#endif
/* localdecomp:end func_00166530 */
/* localdecomp:start func_00166778 */
s32 func_00166778(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size)
{
    DmePacketHeader *header;
    u32 sent = 0;
    s32 result;

    if (endpoint == 0) {
        return 2;
    }
    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    if (data == 0) {
        return 1;
    }
    if (size == 0 || endpoint->capacity < size) {
        return 1;
    }
    header = (DmePacketHeader *)endpoint->buffer;
    header->flags = 0;
    header->length = size;
    header->channel = endpoint->slot.playerId;
    header->id = 0;
    header->sequence = 0;
    func_0011D380(endpoint->buffer + sizeof(DmePacketHeader), data, size);
    result = D_001A1B6C->sendTo((DmeItem *)endpoint->handle, address, port, endpoint->buffer,
                                size + sizeof(DmePacketHeader), &sent);
    if (result != 0 || sent != size + sizeof(DmePacketHeader)) {
        return 0x10;
    }
    return 0;
}
/* localdecomp:end func_00166778 */
