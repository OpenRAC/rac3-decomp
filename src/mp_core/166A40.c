#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166A40(void *, void *, u32 *, u32, u32 *);
extern s32 func_00166A40();
extern s32 func_00166C90();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00166A40 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 19 diffs: only the registers of buffer and queue, which swap $s5/$s6 (pins on
 * either make it 47-147). The definition's parameter types differ from 164808.c's declaration,
 * which the extern above keeps. Retail's instructions, with symbol names. */
#if 0 /* C version (19 diffs) */

/* A record of the session's own queue: the length at 0xA and the data at 0x14. */
typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0c[8];
    u8 data[1];
} Record_166A40;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);

s32 func_00166A40(DmeEndpointState *ctx, DmeRemote *remote, void *buffer, u32 size, u32 *outSize) {
    DmeWriteCursor *queue;
    DmeBlock *node;
    DmePacketHeader *header;
    Record_166A40 *record;
    u32 length;
    u32 sequence;

    *outSize = 0;
    if (!ctx) {
        return 1;
    }
    if (!buffer) {
        return 1;
    }
    if (!size) {
        return 1;
    }
    if (!remote) {
        queue = &ctx->collection;
        node = func_00162300(queue);
        if (node && node->size) {
            record = (Record_166A40 *)func_00162610((u8 *)node);
            length = record->length;
            if (length >= size) {
                length = size;
            }
            *outSize = length;
            func_0011D380(buffer, record->data, length);
        done:
            func_001621E8(queue, node);
        }
        return 0;
    } else {
        queue = &remote->second;
        if (remote->state != 12) {
            return 4;
        }
        node = func_00162300(queue);
        while (node) {
            if (node->size) {
                header = (DmePacketHeader *)func_00162610((u8 *)node);
                if (header->flags & 4) {
                    if (header->sequence == remote->detail + 1 || remote->detail == 0) {
                        if (header->flags & 0x20) {
                            *outSize = header->length - 5 < size ? header->length - 5 : size;
                            func_0011D380(buffer, func_00162610((u8 *)node) + 0x11, *outSize);
                        } else {
                            *outSize = header->length < size ? header->length : size;
                            func_0011D380(buffer, func_00162610((u8 *)node) + 0xC, *outSize);
                        }
                        func_001621E8(queue, node);
                        sequence = header->sequence;
                        remote->detail = sequence;
                        if (sequence == -1) {
                            remote->detail = 0;
                        }
                        goto done;
                    }
                } else {
                    if (header->flags & 0x20) {
                        *outSize = header->length - 5 < size ? header->length - 5 : size;
                        func_0011D380(buffer, func_00162610((u8 *)node) + 0x11, *outSize);
                    } else {
                        *outSize = header->length < size ? header->length : size;
                        func_0011D380(buffer, func_00162610((u8 *)node) + 0xC, *outSize);
                    }
                    func_001621E8(queue, node);
                    goto done;
                }
            }
            node = node->next;
        }
        return 0;
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00166A40\n"
    ".ent func_00166A40\n"
    "func_00166A40:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x40\n"
    "	addiu $2, $0, 0x1\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $8, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $20, 0x20($sp)\n"
    "	daddu $20, $5, $0\n"
    "	sd $22, 0x30($sp)\n"
    "	daddu $22, $6, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $21, 0x28($sp)\n"
    "	sd $31, 0x38($sp)\n"
    "	beqz $4, .L00166C64\n"
    "	sw $0, 0x0($19)\n"
    "	beql $22, $0, .L00166C68\n"
    "	ld $16, 0x0($sp)\n"
    "	beql $18, $0, .L00166C68\n"
    "	ld $16, 0x0($sp)\n"
    "	bnel $20, $0, .L00166AF8\n"
    "	lw $4, 0x0($20)\n"
    "	addiu $21, $4, 0xC\n"
    "	jal func_00162300\n"
    "	daddu $4, $21, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    "	beql $2, $0, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	jal func_00162610\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $22, $0\n"
    "	lhu $6, 0xA($2)\n"
    "	addiu $5, $2, 0x14\n"
    "	sltu $2, $6, $18\n"
    "	movz $6, $18, $2\n"
    "	jal func_0011D380\n"
    "	sw $6, 0x0($19)\n"
    ".L00166AE0:\n"
    "	daddu $4, $21, $0\n"
    ".L00166AE4:\n"
    "	jal func_001621E8\n"
    "	daddu $5, $16, $0\n"
    "	b .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	nop\n"
    ".L00166AF8:\n"
    "	addiu $3, $0, 0xC\n"
    "	addiu $21, $20, 0x28\n"
    "	bne $4, $3, .L00166C64\n"
    "	addiu $2, $0, 0x4\n"
    "	jal func_00162300\n"
    "	daddu $4, $21, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    ".L00166B20:\n"
    "	beql $2, $0, .L00166C58\n"
    "	lw $16, 0x4($16)\n"
    "	jal func_00162610\n"
    "	daddu $4, $16, $0\n"
    "	daddu $17, $2, $0\n"
    "	lbu $5, 0x0($17)\n"
    "	andi $2, $5, 0x4\n"
    "	beqz $2, .L00166BE8\n"
    "	andi $2, $5, 0x20\n"
    "	lw $4, 0x78($20)\n"
    "	lw $3, 0x8($17)\n"
    "	addiu $2, $4, 0x1\n"
    "	beq $3, $2, .L00166B64\n"
    "	andi $2, $5, 0x20\n"
    "	bnel $4, $0, .L00166C58\n"
    "	lw $16, 0x4($16)\n"
    "	andi $2, $5, 0x20\n"
    ".L00166B64:\n"
    "	beqz $2, .L00166BA0\n"
    "	daddu $4, $16, $0\n"
    "	lhu $2, 0x2($17)\n"
    "	addiu $2, $2, -0x5\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal func_00162610\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0x11\n"
    "	b .L00166BC8\n"
    "	daddu $4, $21, $0\n"
    "	nop\n"
    ".L00166BA0:\n"
    "	lhu $2, 0x2($17)\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal func_00162610\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0xC\n"
    "	daddu $4, $21, $0\n"
    ".L00166BC8:\n"
    "	jal func_001621E8\n"
    "	daddu $5, $16, $0\n"
    "	lw $3, 0x8($17)\n"
    "	addiu $2, $0, -0x1\n"
    "	bne $3, $2, .L00166AE0\n"
    "	sw $3, 0x78($20)\n"
    "	b .L00166AE0\n"
    "	sw $0, 0x78($20)\n"
    ".L00166BE8:\n"
    "	beqz $2, .L00166C20\n"
    "	daddu $4, $16, $0\n"
    "	lhu $2, 0x2($17)\n"
    "	addiu $2, $2, -0x5\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal func_00162610\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0x11\n"
    "	b .L00166C48\n"
    "	daddu $4, $21, $0\n"
    ".L00166C20:\n"
    "	lhu $2, 0x2($17)\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal func_00162610\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0xC\n"
    "	daddu $4, $21, $0\n"
    ".L00166C48:\n"
    "	jal func_001621E8\n"
    "	daddu $5, $16, $0\n"
    "	b .L00166AE4\n"
    "	daddu $4, $21, $0\n"
    ".L00166C58:\n"
    "	bnel $16, $0, .L00166B20\n"
    "	lw $2, 0x0($16)\n"
    "	daddu $2, $0, $0\n"
    ".L00166C64:\n"
    "	ld $16, 0x0($sp)\n"
    ".L00166C68:\n"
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
    ".end func_00166A40\n"
);
#endif
/* localdecomp:end func_00166A40 */
/* localdecomp:start func_00166C90 */

typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0C[8];
} DmeLongHeader;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void *func_0011D380(void *, const void *, u32);

/* Copies the next received message into out (at most max bytes, the length to *outLength):
   from the session's own queue when remote is 0, else the first in-order packet of remote's
   queue. Retail is ee-gcc 2.96 code (@ee296 on 166A40.c's line). */
s32 func_00166C90(DmeEndpointState *ctx, DmeRemote *remote_, u8 *out, u32 max_, u32 *outLength)
{
    register DmeRemote *remote __asm__("$18") = remote_; /* FAKEMATCH: register pin */
    register u32 max __asm__("$17") = max_; /* FAKEMATCH: register pin */
    DmeBlock *block;
    DmePacketHeader *header;
    u8 *packet;
    u8 *data;
    u32 length;
    register u8 *dst __asm__("$4"); /* FAKEMATCH: register pin */

    *outLength = 0;
    if (ctx == 0) {
        return 1;
    }
    if (out == 0) {
        return 1;
    }
    if (max == 0) {
        return 1;
    }
    if (remote == 0) {
        block = func_00162300(&ctx->collection);
        if (block == 0 || block->size == 0) {
            return 0;
        }
        packet = func_00162610((u8 *)block);
        dst = out;
        data = packet + sizeof(DmeLongHeader);
        length = ((DmeLongHeader *)packet)->length;
        goto copy;
    } else {
        if (remote->state != 0xC) {
            return 4;
        }
        for (block = func_00162300(&remote->second); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            header = (DmePacketHeader *)func_00162610((u8 *)block);
            if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                data = (u8 *)(header + 1);
                length = header->length;
                dst = out;
            copy:
                if (length >= max) {
                    length = max;
                }
                *outLength = length;
                func_0011D380(dst, data, length);
                return 0;
            }
        }
        return 0;
    }
}
/* localdecomp:end func_00166C90 */
