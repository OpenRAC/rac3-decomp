#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166FD8(DmeEndpointState *, u32);
extern s32 func_00167150(void *);
extern s32 func_00166FD8();
extern s32 func_00167150();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00166FD8 */
/* SocketApi (structs/mp_socket.h) as far as the slot at 0x5C, which 0015F840 fills with
   0015FAA8. Adding that slot to SocketApi changes the code gcc 2.96 gives 0014E418. */
typedef struct {
    u8 pad00[0x20];
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
    u8 pad24[0x5C - 0x24];
    s32 (*update)(void);
} SocketApi_166FD8;

extern SocketApi_166FD8 *D_001A1B6C;
extern s32 func_00167C58(DmeEndpointState *, DmeRemote *);
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_001532C8(DmeTime *timer);
extern s32 func_001532B0(DmeTime *timer);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00167FF8(DmeEndpointState *);
extern s32 func_001680B8(DmeEndpointState *);

/* Service pass of an endpoint: per remote, its own update, then a 12-byte keep-alive header
   every 5 s in state 12; the send queue at its interval; the socket layer; then receive. */
s32 func_00166FD8(DmeEndpointState *ctx, u32 time) {
    DmePacketHeader header;
    u32 elapsed;
    u32 sent = 0;
    DmeRemote *remote;
    u32 i = 0;
    s32 result;

    if (ctx == 0)
        return 2;
    remote = ctx->entries;
    for (i = 0; i < ctx->count; i++, remote++) {
        if (remote->state != 0) {
            result = func_00167C58(ctx, remote);
            if (result != 0)
                return result;
        }
        if (remote->state == 12) {
            func_001532E0(&remote->timer, &elapsed);
            if (elapsed > 5000) {
                func_0011D534(&header, 0, sizeof(header));
                header.id = remote->value;
                header.channel = ctx->slot.playerId;
                D_001A1B6C->sendTo(ctx->handle, remote->destination, remote->channel, &header,
                                   sizeof(header), &sent);
                func_001532C8(&remote->timer);
            }
        }
    }
    if (ctx->queue.data != 0) {
        func_001532E0(&ctx->timer, &elapsed);
        if (elapsed >= ctx->interval) {
            result = func_00167FF8(ctx);
            if (result != 0)
                return result;
            func_001532B0(&ctx->timer);
        }
    }
    D_001A1B6C->update();
    return func_001680B8(ctx);
}
/* localdecomp:end func_00166FD8 */
/* localdecomp:start func_00167150 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 86 diffs: cases 8 and 9 test the timeout the other way round (`beqz` to the
 * shared store where retail has `bnel` to the loop end) and case 12's shared store lacks retail's
 * reload of ctx->count, so everything after it is one word off. Retail's instructions, with symbol
 * names. */
#if 0 /* C version (86 diffs) */

extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern void *func_0011D534(void *, s32, u32);

/* What 00167150 calls of D_001A1DE0: the slot at 0x50, which lets a remote's handle go. */
typedef struct {
    u8 pad00[0x50];
    void (*release)(s32 handle, s32 client);
} ClientApi_167150;

extern s32 D_001A2A84;
extern ClientApi_167150 *D_001A1DE0;
extern s32 func_00157000(DmeRequest *session);
extern void func_00161F20(DmeWriteCursor *);
extern void func_00161EB0(DmeWriteCursor *);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

s32 func_00167150(void *context) {
    DmeEndpointState *ctx = context;
    DmeRemote *remote;
    DmeBlock *node;
    DmePacketHeader *header;
    u32 elapsed;
    u32 i;
    u32 j;
    s32 found;
    s32 result;
    s32 event;

    if (ctx == 0) {
        return 2;
    }
    if (ctx->request != 0) {
        func_00157000(ctx->request);
    }
    if (ctx->slot.index < 8) {
        if (D_001A2A84 != 0) {
            return 0;
        }
    } else if (ctx->active != 0) {
        return 0;
    }
    result = ((s32 (*)(DmeEndpointState *))func_00166FD8)(ctx);
    if (result != 0) {
        return result;
    }
    remote = ctx->entries;
    for (i = 0; i < ctx->count; i++, remote++) {
        switch (remote->state) {
        case 0:
            break;
        case 1:
            event = 7;
            goto notify;
        case 2:
            func_00161F20(&remote->first);
            event = 6;
            goto notify;
        case 3:
            event = 8;
            goto notify;
        case 4:
            func_001532E0(&remote->timeout, &elapsed);
            found = 0;
            if (elapsed != 0) {
                for (j = 0; j < ctx->count; j++) {
                    if (remote == &ctx->entries[j] && remote->state != 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found && D_001A1DE0 != 0) {
                    D_001A1DE0->release(-1, remote->handle);
                }
                func_00161EB0(&remote->first);
                func_00161EB0(&remote->second);
                func_0011D534(remote, 0, sizeof(DmeRemote));
            }
            break;
        case 5:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
                goto timeout;
            }
            break;
        case 6:
            ctx->callback(ctx, (s32)remote, 9, remote->tag, ctx->context);
            remote->state = 4;
            break;
        case 7:
            event = 2;
        notify:
            ctx->callback(ctx, (s32)remote, event, remote->tag, ctx->context);
            break;
        case 8:
        case 9:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed <= 30000) {
                break;
            }
            goto timeout;
        case 10:
            break;
        case 11:
            remote->state = 12;
            event = 4;
            goto notify;
        case 12:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
            timeout:
                remote->state = 2;
                break;
            }
            if (ctx->capacity + 32 < remote->first.size - remote->first.used) {
                ctx->callback(ctx, (s32)remote, 1, remote->tag, ctx->context);
            }
            for (node = func_00162300(&remote->second); node != 0; node = node->next) {
                if (node->size != 0) {
                    header = (DmePacketHeader *)func_00162610((u8 *)node);
                    event = 0;
                    if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                        goto notify;
                    }
                }
            }
            break;
        }
    }
    node = func_00162300(&ctx->collection);
    if (node != 0 && node->size != 0) {
        ctx->callback(ctx, 0, 0, 0, ctx->context);
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00167150\n"
    ".ent func_00167150\n"
    "func_00167150:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x40\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	beqz $18, .L001674A8\n"
    "	sd $31, 0x30($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	beql $4, $0, .L0016718C\n"
    "	lw $2, 0x7C($18)\n"
    "	jal func_00157000\n"
    "	nop\n"
    "	lw $2, 0x7C($18)\n"
    ".L0016718C:\n"
    "	sltiu $2, $2, 0x8\n"
    "	beql $2, $0, .L001671B0\n"
    "	lw $3, 0x70($18)\n"
    "	lui $2, %hi(D_1A2A84)\n"
    "	lw $3, %lo(D_1A2A84)($2)\n"
    "	beqz $3, .L001671B8\n"
    "	daddu $2, $0, $0\n"
    "	b .L001674AC\n"
    "	ld $16, 0x10($sp)\n"
    ".L001671B0:\n"
    "	bnez $3, .L001674A8\n"
    "	daddu $2, $0, $0\n"
    ".L001671B8:\n"
    "	jal func_00166FD8\n"
    "	daddu $4, $18, $0\n"
    "	bnez $2, .L001674AC\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $4, 0x4C($18)\n"
    "	daddu $19, $0, $0\n"
    "	beqz $4, .L0016746C\n"
    "	lw $17, 0x4($18)\n"
    ".L001671D8:\n"
    "	lw $3, 0x0($17)\n"
    "	sltiu $2, $3, 0xD\n"
    "	beql $2, $0, .L00167460\n"
    "	addiu $19, $19, 0x1\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001BBD90)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001BBD90)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x7\n"
    "	jal func_00161F20\n"
    "	addiu $4, $17, 0x10\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x6\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x8\n"
    "	addiu $4, $17, 0x40\n"
    "	jal func_001532E0\n"
    "	daddu $5, $sp, $0\n"
    "	lw $2, 0x0($sp)\n"
    "	beqz $2, .L00167458\n"
    "	daddu $6, $0, $0\n"
    "	lw $4, 0x4C($18)\n"
    "	daddu $3, $0, $0\n"
    "	beqz $4, .L0016728C\n"
    "	daddu $5, $4, $0\n"
    "	lw $4, 0x4($18)\n"
    "	beql $17, $4, .L00167280\n"
    "	lw $2, 0x0($17)\n"
    "	addiu $3, $3, 0x1\n"
    ".L00167258:\n"
    "	sltu $2, $3, $5\n"
    "	beqz $2, .L0016728C\n"
    "	sll $2, $3, 5\n"
    "	addu $2, $2, $3\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $4, $2\n"
    "	nop\n"
    "	.word 0x5622FFF8\n" /* bnel $17, $2, .L00167258 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	lw $2, 0x0($17)\n"
    ".L00167280:\n"
    "	.word 0x5040FFF5\n" /* beql $2, $0, .L00167258 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	addiu $6, $0, 0x1\n"
    ".L0016728C:\n"
    "	bnez $6, .L001672B0\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    "	lw $2, %lo(D_1A1DE0)($2)\n"
    "	beqz $2, .L001672B0\n"
    "	nop\n"
    "	lw $2, 0x50($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	jalr $2\n"
    "	lw $5, 0x80($17)\n"
    ".L001672B0:\n"
    "	jal func_00161EB0\n"
    "	addiu $4, $17, 0x10\n"
    "	jal func_00161EB0\n"
    "	addiu $4, $17, 0x28\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x84\n"
    "	b .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	addiu $4, $17, 0x40\n"
    "	jal func_001532E0\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L001673A8\n"
    "	addiu $2, $0, 0x2\n"
    "	nop\n"
    "	lw $3, 0x80($18)\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	daddu $5, $17, $0\n"
    "	lw $8, 0x84($18)\n"
    "	jalr $3\n"
    "	addiu $6, $0, 0x9\n"
    "	addiu $2, $0, 0x4\n"
    "	b .L00167458\n"
    "	sw $2, 0x0($17)\n"
    "	addiu $6, $0, 0x2\n"
    ".L0016732C:\n"
    "	lw $2, 0x80($18)\n"
    ".L00167330:\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	daddu $5, $17, $0\n"
    "	jalr $2\n"
    "	lw $8, 0x84($18)\n"
    "	b .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	nop\n"
    "	addiu $4, $17, 0x40\n"
    "	jal func_001532E0\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L001673A8\n"
    "	addiu $2, $0, 0x2\n"
    "	nop\n"
    "	addiu $2, $0, 0xC\n"
    "	addiu $6, $0, 0x4\n"
    "	b .L0016732C\n"
    "	sw $2, 0x0($17)\n"
    "	addiu $4, $17, 0x40\n"
    "	jal func_001532E0\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L001673B8\n"
    "	lw $2, 0x58($18)\n"
    "	addiu $2, $0, 0x2\n"
    ".L001673A8:\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L0016745C\n"
    "	sw $2, 0x0($17)\n"
    "	nop\n"
    ".L001673B8:\n"
    "	lw $3, 0x18($17)\n"
    "	lw $4, 0x1C($17)\n"
    "	addiu $2, $2, 0x20\n"
    "	subu $3, $3, $4\n"
    "	sltu $2, $2, $3\n"
    "	beqz $2, .L001673EC\n"
    "	daddu $5, $17, $0\n"
    "	lw $2, 0x80($18)\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	lw $8, 0x84($18)\n"
    "	jalr $2\n"
    "	addiu $6, $0, 0x1\n"
    ".L001673EC:\n"
    "	jal func_00162300\n"
    "	addiu $4, $17, 0x28\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	lw $2, 0x0($16)\n"
    "	nop\n"
    ".L00167408:\n"
    "	beql $2, $0, .L00167450\n"
    "	lw $16, 0x4($16)\n"
    "	jal func_00162610\n"
    "	daddu $4, $16, $0\n"
    "	daddu $3, $2, $0\n"
    "	lbu $2, 0x0($3)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L0016732C\n"
    "	daddu $6, $0, $0\n"
    "	lw $4, 0x78($17)\n"
    "	lw $3, 0x8($3)\n"
    "	addiu $2, $4, 0x1\n"
    "	beql $3, $2, .L00167330\n"
    "	lw $2, 0x80($18)\n"
    "	bnel $4, $0, .L00167450\n"
    "	lw $16, 0x4($16)\n"
    "	b .L00167330\n"
    "	lw $2, 0x80($18)\n"
    ".L00167450:\n"
    "	bnel $16, $0, .L00167408\n"
    "	lw $2, 0x0($16)\n"
    ".L00167458:\n"
    "	lw $4, 0x4C($18)\n"
    ".L0016745C:\n"
    "	addiu $19, $19, 0x1\n"
    ".L00167460:\n"
    "	sltu $2, $19, $4\n"
    "	bnez $2, .L001671D8\n"
    "	addiu $17, $17, 0x84\n"
    ".L0016746C:\n"
    "	jal func_00162300\n"
    "	addiu $4, $18, 0xC\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001674A8\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    "	beqz $2, .L001674A4\n"
    "	daddu $4, $18, $0\n"
    "	lw $2, 0x80($18)\n"
    "	lw $8, 0x84($4)\n"
    "	daddu $5, $0, $0\n"
    "	daddu $6, $0, $0\n"
    "	jalr $2\n"
    "	daddu $7, $0, $0\n"
    ".L001674A4:\n"
    "	daddu $2, $0, $0\n"
    ".L001674A8:\n"
    "	ld $16, 0x10($sp)\n"
    ".L001674AC:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $31, 0x30($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x40\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00167150\n"
);
#endif
/* localdecomp:end func_00167150 */
