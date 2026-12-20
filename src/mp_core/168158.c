#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168158(DmeEndpointState *, u32, s32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00168158 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 222 diffs: mostly register allocation (address, port and keyed in $s7/$fp/$s6
 * for retail's $s6/$s7/$fp, flags and target swapped), and the 'target == 0' return 5 jumps
 * straight to the return where retail keeps 'b return; li 5' inline (one word, shifting the
 * rest); a few beql/bnel where retail has plain branches. The file's flags row is @ee296 @newas
 * -O2 -G0 (ee-gcc 2.96 code, as its neighbours). Retail's instructions, with symbol names. */
#if 0 /* C version (222 diffs) */
/* The 4 bytes an encrypted packet carries after its payload. */
typedef struct {
    u8 bytes[4];
} Key_168158;

/* The decrypt entry of the client API at 0x40 (the encrypt one at 0x3C, as in 00167C58). */
typedef struct {
    u8 pad00[0x40];
    s32 (*decrypt)(s32 handle, s32 client, u32 key, u8 *data, u32 length);
} ClientApi_168158;

extern ClientApi_168158 *D_001A1DE0;
extern DmeEndpointState *D_001D7DC8[8];
extern s32 func_001658B8(void);
extern DmeRemote *func_001692E0(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB);
extern s32 func_00168A10(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel);
extern s32 func_00169430(DmeEndpointState *connection, s32 destination, s32 channel, u32 value);
extern s32 func_00168560(DmeEndpointState *session, DmeRemote *conn, DmePeerInfo *peer, const DmeHandshake *data, s32 size);
extern s32 func_001688B8(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn);
extern s32 func_00168C08(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj);
extern s32 func_00168CE0();
extern s32 func_00168D30();
extern s32 func_00168DE8();
extern s32 func_00168F50(DmeEndpointState *ctx, DmePacketHeader *header, DmeRemote *remote);
extern s32 func_00169220(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size);

s32 func_00168158(DmeEndpointState *ctx, u32 address, s32 port, u32 received) {
    DmePacketHeader *header;
    u8 *payload;
    u8 flags;
    s32 keyed;
    Key_168158 key;
    DmeEndpointState *target;
    DmeRemote *remote;
    s32 index;
    s32 result;

    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    received -= 12;
    payload = ctx->receiveBuffer;
    header = (DmePacketHeader *)payload;
    payload += 12;
    flags = header->flags;
    if (header->length != 0 && (flags & 0x80)) {
        key = *(Key_168158 *)(payload + received - 4);
        received -= 4;
        keyed = 1;
    } else {
        keyed = 0;
    }
    if (keyed && func_001658B8() != 1) {
        return 0x13;
    }
    if (received != header->length) {
        return 5;
    }
    index = header->channel & 0x7F;
    target = ctx;
    if (index < 8) {
        if (index >= 0) {
            target = D_001D7DC8[index];
            if (target == 0) {
                return 5;
            }
        }
    }
    remote = func_001692E0(target, (DmePeerInfo *)header, address, port);
    if (remote != 0) {
        if (!keyed && header->length != 0 && func_001658B8() == 1) {
            return 0x14;
        }
    } else {
        if (keyed) {
            if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
                result = func_00168A10(target, (DmePeerInfo *)header, address, port);
                if (result != 0) {
                    return result;
                }
            }
            return 0;
        }
        if (received == 0) {
            if (flags & 0x40) {
                if (func_001658B8() != 1) {
                    result = func_00168A10(target, (DmePeerInfo *)header, address, port);
                    if (result != 0) {
                        return result;
                    }
                }
            } else {
                if (!(flags & 0x10)) {
                    if (flags & 8) {
                        return 3;
                    }
                }
                result = func_00169430(target, address, port, header->id);
                if (result != 0) {
                    return result;
                }
            }
            goto out;
        }
        if (flags & 0x20) {
            return 3;
        }
        if (flags & 0x40) {
            return 0;
        }
        goto plain;
    }
    if (keyed && D_001A1DE0->decrypt(-1, remote->handle, *(u32 *)&key, payload, received) != 0) {
        return 0;
    }
    if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
        result = func_00168560(target, remote, (DmePeerInfo *)header, (DmeHandshake *)payload, received);
        if (result != 0) {
            return result;
        }
    } else if (header->length == 0) {
        if (flags & 0x40) {
            if (func_001658B8() == 1) {
                remote->state = 6;
                return 0;
            }
            result = func_001688B8(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 0x10) {
            result = func_00168C08(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 8) {
            result = func_00168CE0(remote);
            if (result != 0) {
                return result;
            }
        } else {
            result = func_00168D30(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    } else {
        if (flags & 0x20) {
            result = func_00168DE8(remote, payload, received);
            if (result != 0) {
                return result;
            }
        }
        if (flags & 0x40) {
            result = func_00168F50(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    plain:
        if (flags != 0) {
            return 0;
        }
        result = func_00169220(target, header, address, port, payload, received);
        if (result != 0) {
            return result;
        }
    }
out:
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00168158\n"
    ".ent func_00168158\n"
    "func_00168158:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x1\n"
    "	sd $22, 0x40($sp)\n"
    "	daddu $22, $5, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $20, 0x30($sp)\n"
    "	daddu $20, $7, $0\n"
    "	sd $23, 0x48($sp)\n"
    "	daddu $23, $6, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	beqz $22, .L0016852C\n"
    "	sd $31, 0x58($sp)\n"
    "	beqz $23, .L0016852C\n"
    "	addiu $20, $20, -0xC\n"
    "	lw $21, 0x48($17)\n"
    "	daddu $16, $21, $0\n"
    "	addiu $21, $21, 0xC\n"
    "	lhu $2, 0x2($16)\n"
    "	beqz $2, .L001681E8\n"
    "	lbu $19, 0x0($16)\n"
    "	andi $2, $19, 0x80\n"
    "	beqz $2, .L001681E8\n"
    "	addu $2, $21, $20\n"
    "	addiu $20, $20, -0x4\n"
    "	lwl $3, -0x1($2)\n"
    "	lwr $3, -0x4($2)\n"
    "	swl $3, 0x3($sp)\n"
    "	swr $3, 0x0($sp)\n"
    "	b .L001681EC\n"
    "	addiu $fp, $0, 0x1\n"
    "	nop\n"
    ".L001681E8:\n"
    "	daddu $fp, $0, $0\n"
    ".L001681EC:\n"
    "	beql $fp, $0, .L0016820C\n"
    "	lhu $3, 0x2($16)\n"
    "	jal func_001658B8\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L0016852C\n"
    "	addiu $2, $0, 0x13\n"
    "	lhu $3, 0x2($16)\n"
    ".L0016820C:\n"
    "	bne $20, $3, .L0016852C\n"
    "	addiu $2, $0, 0x5\n"
    "	lbu $2, 0x1($16)\n"
    "	andi $2, $2, 0x7F\n"
    "	slti $3, $2, 0x8\n"
    "	beqz $3, .L00168250\n"
    "	daddu $18, $17, $0\n"
    "	bltz $2, .L00168250\n"
    "	sll $2, $2, 2\n"
    "	lui $18, %hi(D_1D7DC8)\n"
    "	addu $18, $18, $2\n"
    "	lw $18, %lo(D_1D7DC8)($18)\n"
    "	bnez $18, .L00168254\n"
    "	daddu $4, $18, $0\n"
    "	b .L0016852C\n"
    "	addiu $2, $0, 0x5\n"
    "	nop\n"
    ".L00168250:\n"
    "	daddu $4, $18, $0\n"
    ".L00168254:\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal func_001692E0\n"
    "	daddu $7, $23, $0\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L001682A0\n"
    "	nop\n"
    "	bnez $fp, .L00168388\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    "	lhu $2, 0x2($16)\n"
    "	beqz $2, .L00168380\n"
    "	nop\n"
    "	jal func_001658B8\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L00168380\n"
    "	addiu $2, $0, 0x14\n"
    "	b .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001682A0:\n"
    "	beqz $fp, .L001682E0\n"
    "	addiu $4, $0, -0x8000\n"
    "	lw $2, 0x0($16)\n"
    "	lui $3, (0x408000 >> 16)\n"
    "	and $2, $2, $4\n"
    "	ori $3, $3, (0x408000 & 0xFFFF)\n"
    "	bnel $2, $3, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal func_00168A10\n"
    "	daddu $7, $23, $0\n"
    "	b .L00168520\n"
    "	nop\n"
    "	nop\n"
    ".L001682E0:\n"
    "	bnez $20, .L00168360\n"
    "	andi $3, $19, 0x20\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L00168328\n"
    "	andi $2, $19, 0x10\n"
    "	jal func_001658B8\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	beq $2, $3, .L00168528\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal func_00168A10\n"
    "	daddu $7, $23, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168328:\n"
    "	bnel $2, $0, .L00168340\n"
    "	lw $7, 0x4($16)\n"
    "	andi $3, $19, 0x8\n"
    "	bnez $3, .L0016852C\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $7, 0x4($16)\n"
    ".L00168340:\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $22, $0\n"
    "	jal func_00169430\n"
    "	daddu $6, $23, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168360:\n"
    "	beqz $3, .L00168370\n"
    "	andi $3, $19, 0x40\n"
    "	b .L0016852C\n"
    "	addiu $2, $0, 0x3\n"
    ".L00168370:\n"
    "	bnel $3, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L001684FC\n"
    "	nop\n"
    ".L00168380:\n"
    "	beqz $fp, .L001683B0\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    ".L00168388:\n"
    "	lw $5, 0x80($17)\n"
    "	lw $3, %lo(D_1A1DE0)($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	lw $6, 0x0($sp)\n"
    "	daddu $7, $21, $0\n"
    "	lw $2, 0x40($3)\n"
    "	jalr $2\n"
    "	daddu $8, $20, $0\n"
    "	bnez $2, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    ".L001683B0:\n"
    "	lw $2, 0x0($16)\n"
    "	addiu $4, $0, -0x8000\n"
    "	lui $3, (0x408000 >> 16)\n"
    "	and $2, $2, $4\n"
    "	ori $3, $3, (0x408000 & 0xFFFF)\n"
    "	bnel $2, $3, .L001683F8\n"
    "	lhu $2, 0x2($16)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $17, $0\n"
    "	daddu $6, $16, $0\n"
    "	daddu $7, $21, $0\n"
    "	jal func_00168560\n"
    "	daddu $8, $20, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001683F8:\n"
    "	bnez $2, .L001684C0\n"
    "	andi $2, $19, 0x20\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L00168450\n"
    "	andi $2, $19, 0x10\n"
    "	jal func_001658B8\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L00168430\n"
    "	daddu $4, $18, $0\n"
    "	addiu $3, $0, 0x6\n"
    "	daddu $2, $0, $0\n"
    "	b .L0016852C\n"
    "	sw $3, 0x0($17)\n"
    ".L00168430:\n"
    "	daddu $5, $16, $0\n"
    "	jal func_001688B8\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L00168450:\n"
    "	beqz $2, .L00168478\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00168C08\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L00168478:\n"
    "	andi $2, $19, 0x8\n"
    "	beql $2, $0, .L001684A0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_00168CE0\n"
    "	daddu $4, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001684A0:\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00168D30\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001684C0:\n"
    "	beqz $2, .L001684DC\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $21, $0\n"
    "	jal func_00168DE8\n"
    "	daddu $6, $20, $0\n"
    "	bnel $2, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001684DC:\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L001684FC\n"
    "	daddu $6, $17, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_00168F50\n"
    "	daddu $5, $16, $0\n"
    "	bnel $2, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001684FC:\n"
    "	bnel $19, $0, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	daddu $7, $23, $0\n"
    "	daddu $8, $21, $0\n"
    "	jal func_00169220\n"
    "	daddu $9, $20, $0\n"
    ".L00168520:\n"
    "	bnez $2, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L00168528:\n"
    "	daddu $2, $0, $0\n"
    ".L0016852C:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00168530:\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168534:\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00168158\n"
);
#endif
/* localdecomp:end func_00168158 */
